#include <catch2/catch_test_macros.hpp>

#include "ecs_test_game.h"
#include "component.h"
#include "component_managers.hpp"
#include "events.h"
#include "events_interface.h"
#include "menus.h"
#include "system.h"

// -----------------------------------------------------------------------------
// control_input_system - the bindings an entity holds, the actions they reach.
//
// raylib 5.5 exposes no way to inject key or button state, so these enter through
// simulate_input, which is what check_inputs calls once IsKeyPressed and friends
// have said a binding fired. Everything past that point - the {key_, action_}
// lookup and the action itself - is the real path. The device query is the one
// thing not covered here, and cannot be without a window taking real OS input.
// -----------------------------------------------------------------------------

namespace {

    // RAII, because REQUIRE throws - an unsubscribe after the assertion would be
    // skipped on failure and leak the handler into the next scenario
    template<typename E>
    class listener{
        public: // * constructor and op overloads
            listener(std::function<void(const E&)> on_event)
            : handler_(std::move(on_event)){
                event_interface::subscribe<E>(handler_);
            }
            ~listener(){
                event_interface::unsubscribe<E>(handler_);
            }
            listener(const listener&) = delete;
            listener(listener&&) = delete;
            listener& operator=(const listener&) = delete;
            listener& operator=(listener&&) = delete;
        private: // * methods and fields

            // * handlers *
            events::event_handler<E> handler_;
    };

    // the actions queue rather than execute, so nothing is observable until the
    // dispatcher is pumped
    void flush(){
        events::global_dispatcher_.process_events(0.0f);
    }

    systems::control_input_system& controls(){
        return systems::control_input_system::get_instance();
    }

    systems::selection_system& selection(){
        return systems::selection_system::get_instance();
    }

    systems::rendering_system& frame(){
        return systems::rendering_system::get_instance();
    }

    float frame_span_x(){
        return level_config::world_x - level_config::screen_width;
    }
    float frame_span_y(){
        return level_config::world_y - level_config::screen_height;
    }

    game_config::input key_press_of(int key){
        return game_config::input{key, game_config::key_press};
    }
    game_config::input key_hold_of(int key){
        return game_config::input{key, game_config::key_hold};
    }
    game_config::input mouse_press_of(int button){
        return game_config::input{button, game_config::mouse_press};
    }

    void hold_until_clamped(int key, size_t id, float span, float speed){
        int holds = static_cast<int>(span / speed) + 2;
        for(int hold = 0; hold < holds; ++hold){
            controls().simulate_input(key_hold_of(key), id, 1.0f);
        }
    }

    // menus::menu_graph::menu_ids is private, so the ids are mirrored here. if
    // the enum in menus.h gains or reorders a menu, these go stale with it
    enum test_menu_ids{
        blank_menu = 0,
        pause_menu = 1,
        tab_menu = 2,
        inventory_menu = 3,
        map_menu = 4,
        shop_menu = 5,
        quest_menu = 6
    };

    // the whole path a key takes to a menu: control map -> queued key_press ->
    // menu_graph's handler
    void press(int key, size_t id = 0){
        controls().simulate_input(key_press_of(key), id);
        flush();
    }

} // namespace

SCENARIO("the control map covers every binding the config hands out", "[ecs][controls]"){
    GIVEN("a fresh ecs world"){
        testing::ecs_test_game game;

        THEN("every binding in player_controls has an action"){
            for(const auto& binding : game_config::player_controls){
                REQUIRE(controls().is_bound(binding.key_, binding.action_));
            }
        }
        THEN("every binding in cursor_controls has an action"){
            for(const auto& binding : game_config::cursor_controls){
                REQUIRE(controls().is_bound(binding.key_, binding.action_));
            }
        }
        THEN("a binding is matched on the action as well as the key"){
            // KEY_UP is bound as a hold, so the same key as a press is a miss
            REQUIRE(controls().is_bound(game_config::key_hold_actions::move_up, game_config::key_hold));
            REQUIRE_FALSE(controls().is_bound(game_config::key_hold_actions::move_up, game_config::key_press));
        }
        THEN("the edit bindings are deliberately unbound"){
            REQUIRE_FALSE(controls().is_bound(game_config::key_hold_actions::edit_mode, game_config::key_hold));
            REQUIRE_FALSE(controls().is_bound(game_config::key_press_actions::exit_edit, game_config::key_press));
        }
    }
}

SCENARIO("a simulated key press runs its action", "[ecs][controls]"){
    GIVEN("a player entity and a listener on key_press"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        auto player_id = game.create_player(cursor_id);

        std::vector<int> announced;
        listener<events::key_press> keys([&announced](const events::key_press& event) -> void {
            announced.push_back(event.get_key());
        });

        WHEN("each menu key is pressed"){
            const std::vector<int> menu_keys = {
                game_config::key_press_actions::shop_open,
                game_config::key_press_actions::inventory_open,
                game_config::key_press_actions::menu_open,
                game_config::key_press_actions::quests_open,
                game_config::key_press_actions::map_open,
                game_config::key_press_actions::back
            };
            for(const auto& key : menu_keys){
                controls().simulate_input(key_press_of(key), player_id);
            }
            flush();

            THEN("each one announces itself, in order, exactly once"){
                REQUIRE(announced == menu_keys);
            }
        }

        WHEN("a key with no binding is pressed"){
            controls().simulate_input(key_press_of(KEY_Z), player_id);
            flush();

            THEN("nothing is announced"){
                REQUIRE(announced.empty());
            }
        }

        WHEN("a bound key arrives under the wrong action"){
            // move_up is a hold binding - as a press it matches nothing
            controls().simulate_input(key_press_of(game_config::key_hold_actions::move_up), player_id);
            flush();

            THEN("nothing is announced"){
                REQUIRE(announced.empty());
            }
        }
    }
}

SCENARIO("switching dogs flips the selection and announces it", "[ecs][controls]"){
    GIVEN("a player entity and a listener on selected_dog"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        auto player_id = game.create_player(cursor_id);

        std::vector<size_t> selected;
        listener<events::selected_dog> dogs([&selected](const events::selected_dog& event) -> void {
            selected.push_back(event.get_id());
        });

        THEN("the selection starts on mack"){
            REQUIRE(controls().get_selected_dog() == level_config::mack_id);
        }

        WHEN("the switch key is pressed"){
            controls().simulate_input(key_press_of(game_config::key_press_actions::dog_switch), player_id);
            flush();

            THEN("the other dog is selected and announced"){
                REQUIRE(controls().get_selected_dog() == level_config::khiri_id);
                REQUIRE(selected == std::vector<size_t>{level_config::khiri_id});
            }

            WHEN("it is pressed again"){
                controls().simulate_input(key_press_of(game_config::key_press_actions::dog_switch), player_id);
                flush();

                THEN("the selection flips back"){
                    REQUIRE(controls().get_selected_dog() == level_config::mack_id);
                    REQUIRE(selected == std::vector<size_t>{level_config::khiri_id, level_config::mack_id});
                }
            }
        }
    }
}

SCENARIO("a left click selects the entity under the cursor", "[ecs][controls][selection]"){
    // left_click reads the cursor's position, and the cursor is built at
    // whatever the mouse reports, so the dog is placed AT that point rather than
    // the mouse being moved onto the dog. the click is asked for by
    // the cursor, which sits on that same position - the query has to see past
    // itself to find the dog underneath
    GIVEN("a player dog sitting under the cursor"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        auto khiri_id = game.create_khiri();
        game.move_entity(khiri_id, GetMousePosition());

        REQUIRE(selection().selected() == game_config::empty_entity);

        WHEN("the left button is pressed"){
            controls().simulate_input(mouse_press_of(MOUSE_BUTTON_LEFT), cursor_id);

            THEN("the dog becomes the selected entity"){
                REQUIRE(selection().selected() == static_cast<int>(khiri_id));
            }
            THEN("its selectable component agrees"){
                auto* selectable = component_managers::entity_selectable_manager_.get_component(khiri_id);
                REQUIRE(selectable != nullptr);
                REQUIRE(selectable->is_selected());
            }
        }
    }

    GIVEN("a selected dog and empty space under the cursor"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        auto khiri_id = game.create_khiri();
        game.move_entity(khiri_id, GetMousePosition());
        controls().simulate_input(mouse_press_of(MOUSE_BUTTON_LEFT), cursor_id);
        REQUIRE(selection().selected() == static_cast<int>(khiri_id));

        WHEN("the dog moves away and the left button is pressed again"){
            game.move_entity(khiri_id, Vector2{level_config::edge_weight * 12,
                                               level_config::edge_weight * 12});
            controls().simulate_input(mouse_press_of(MOUSE_BUTTON_LEFT), cursor_id);

            THEN("the selection is cleared"){
                REQUIRE(selection().selected() == game_config::empty_entity);
            }
            THEN("the component is no longer selected"){
                auto* selectable = component_managers::entity_selectable_manager_.get_component(khiri_id);
                REQUIRE(selectable != nullptr);
                REQUIRE_FALSE(selectable->is_selected());
            }
        }
    }
}

SCENARIO("a right click paths the selected player dog to the clicked position",
         "[ecs][controls][movement]"){
    GIVEN("a selected player dog and a listener on create_path_to"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        auto khiri_id = game.create_khiri();
        game.move_entity(khiri_id, GetMousePosition());
        controls().simulate_input(mouse_press_of(MOUSE_BUTTON_LEFT), cursor_id);
        REQUIRE(selection().selected() == static_cast<int>(khiri_id));

        std::vector<size_t> path_for;
        std::vector<Vector2> path_to;
        listener<events::create_path_to> paths([&](const events::create_path_to& event) -> void {
            path_for.push_back(event.get_id());
            path_to.push_back(event.get_destination());
        });

        WHEN("the right button is pressed"){
            // * khiri only sat on the click point so the left click above could
            // * select it - moving off it before the right click means the
            // * click hits empty ground, not khiri itself, so this exercises
            // * the bare-position path rather than self-targeting
            game.move_entity(khiri_id, Vector2Add(GetMousePosition(), Vector2{500.0f, 500.0f}));
            controls().simulate_input(mouse_press_of(MOUSE_BUTTON_RIGHT), cursor_id);
            flush();

            THEN("one path is requested, for the selected dog"){
                REQUIRE(path_for.size() == 1);
                REQUIRE(path_for[0] == khiri_id);
            }
            THEN("it is aimed at the clicked position"){
                REQUIRE(path_to.size() == 1);
                REQUIRE(path_to[0].x == GetMousePosition().x);
                REQUIRE(path_to[0].y == GetMousePosition().y);
            }
        }

        WHEN("nothing is selected and the right button is pressed"){
            selection().deselect();
            REQUIRE(selection().selected() == game_config::empty_entity);
            controls().simulate_input(mouse_press_of(MOUSE_BUTTON_RIGHT), cursor_id);
            flush();

            THEN("no path is requested"){
                REQUIRE(path_for.empty());
            }
        }

        WHEN("a mouse button with no binding is pressed"){
            controls().simulate_input(mouse_press_of(MOUSE_BUTTON_MIDDLE), cursor_id);
            flush();

            THEN("no path is requested and the selection is untouched"){
                REQUIRE(path_for.empty());
                REQUIRE(selection().selected() == static_cast<int>(khiri_id));
            }
        }
    }
}

SCENARIO("a right click over a seated customer still targets the table underneath",
         "[ecs][controls][movement][interaction]"){
    GIVEN("a selected waiter, and a customer seated in the left slot of a table under the cursor"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();

        // right_click reads the cursor's position, so the cursor is put where
        // the per-frame mouse sync would leave it and the table is placed around
        // that point. (-8,-60) puts the click inside both the table box and the
        // box of a customer seated in the left slot; at this particular position
        // the unfiltered check resolves to the customer, so the scenario fails
        // without the interactable filter rather than passing by luck
        auto click = Vector2{208.0f, 64.0f};
        game.move_entity(cursor_id, click);
        auto table_position = Vector2{click.x - 8.0f, click.y - 60.0f};
        auto table_id = game.create_table(table_position);

        auto* interactable = component_managers::entity_interactable_manager_.get_component(table_id);
        REQUIRE(interactable != nullptr);
        auto seat_offset = interactable->get_slot_offset(level_config::directions::left);
        REQUIRE(seat_offset.has_value());
        auto customer_id = game.create_customer_dog(Vector2Add(table_position, seat_offset.value()));
        game.claim(customer_id, table_id);

        auto waiter_id = game.create_waiter_dog(Vector2Add(table_position,
            Vector2{level_config::edge_weight * 6.0f, 0.0f}));

        REQUIRE(CheckCollisionPointRec(click, game.hitbox_of(table_id)));
        REQUIRE(CheckCollisionPointRec(click, game.hitbox_of(customer_id)));
        REQUIRE(game.has_interactable(table_id));
        REQUIRE_FALSE(game.has_interactable(customer_id));

        selection().select(waiter_id);
        REQUIRE(selection().selected() == static_cast<int>(waiter_id));

        std::vector<size_t> path_for;
        std::vector<size_t> path_to_entity;
        listener<events::create_path_to_entity> entity_paths(
            [&](const events::create_path_to_entity& event) -> void {
                path_for.push_back(event.get_id());
                path_to_entity.push_back(event.get_destination_entity());
            });
        std::vector<Vector2> bare_paths;
        listener<events::create_path_to> positions([&](const events::create_path_to& event) -> void {
            bare_paths.push_back(event.get_destination());
        });

        WHEN("the right button is pressed"){
            controls().simulate_input(mouse_press_of(MOUSE_BUTTON_RIGHT), cursor_id);
            flush();

            THEN("one entity-targeted path is requested, for the waiter"){
                REQUIRE(path_for.size() == 1);
                REQUIRE(path_for[0] == waiter_id);
            }
            THEN("it names the table, not the customer sitting over it"){
                REQUIRE(path_to_entity.size() == 1);
                REQUIRE(path_to_entity[0] == table_id);
            }
            THEN("the click does not fall through to a bare position"){
                REQUIRE(bare_paths.empty());
            }
            // THEN("the waiter is given a route"){
                // REQUIRE(game.has_path(waiter_id));
            // }
        }
    }
}

SCENARIO("the selection does not leak between scenarios", "[ecs][controls]"){
    GIVEN("a world where the dog was switched"){
        {
            testing::ecs_test_game game;
            auto cursor_id = game.create_cursor();
            controls().simulate_input(key_press_of(game_config::key_press_actions::dog_switch), cursor_id);
            flush();
            REQUIRE(controls().get_selected_dog() == level_config::khiri_id);
        }

        WHEN("a new world is built"){
            testing::ecs_test_game game;

            THEN("the selection is back on mack"){
                REQUIRE(controls().get_selected_dog() == level_config::mack_id);
            }
        }
    }
}

SCENARIO("a held arrow key moves the view frame within the world", "[ecs][controls][view_frame]"){
    GIVEN("a fresh ecs world with a player to hold the bindings"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        auto player_id = game.create_player(cursor_id);

        THEN("the frame starts at the origin, screen-sized"){
            REQUIRE(game.view_frame().x == 0.0f);
            REQUIRE(game.view_frame().y == 0.0f);
            REQUIRE(game.view_frame().width == level_config::screen_width);
            REQUIRE(game.view_frame().height == level_config::screen_height);
        }

        WHEN("right is held for a hold that lands short of the far edge"){
            controls().simulate_input(key_hold_of(game_config::key_hold_actions::move_right), player_id, 1.0f);

            THEN("the frame travels one hold of camera_move_speed, on x only"){
                REQUIRE(game.view_frame().x == camera_config::camera_move_speed);
                REQUIRE(game.view_frame().y == 0.0f);
            }
            THEN("the frame's far edge is still inside the world"){
                REQUIRE(game.view_frame().x + game.view_frame().width <= level_config::world_x);
            }
        }

        WHEN("down is held for a hold that lands short of the far edge"){
            controls().simulate_input(key_hold_of(game_config::key_hold_actions::move_down), player_id, 1.0f);

            THEN("the frame travels on y only"){
                REQUIRE(game.view_frame().y == camera_config::camera_move_speed);
                REQUIRE(game.view_frame().x == 0.0f);
            }
            THEN("the frame's bottom edge is still inside the world"){
                REQUIRE(game.view_frame().y + game.view_frame().height <= level_config::world_y);
            }
        }

        WHEN("down is held over several frames"){
            for(int frame = 0; frame < 2; ++frame){
                controls().simulate_input(key_hold_of(game_config::key_hold_actions::move_down), player_id, 1.0f);
            }

            THEN("the travel accumulates"){
                float step = camera_config::camera_move_speed;
                REQUIRE(game.view_frame().y == step + step);
            }
        }

        WHEN("down then up are held for the same duration"){
            controls().simulate_input(key_hold_of(game_config::key_hold_actions::move_down), player_id, 1.0f);
            controls().simulate_input(key_hold_of(game_config::key_hold_actions::move_up), player_id, 1.0f);

            THEN("the frame is back where it started"){
                REQUIRE(game.view_frame().y == 0.0f);
            }
        }

        WHEN("each direction is held in turn from a mid-world position"){
            controls().simulate_input(key_hold_of(game_config::key_hold_actions::move_down), player_id, 1.0f);
            controls().simulate_input(key_hold_of(game_config::key_hold_actions::move_down), player_id, 1.0f);
            float mid = game.view_frame().y;

            THEN("up subtracts what down added"){
                controls().simulate_input(key_hold_of(game_config::key_hold_actions::move_up), player_id, 1.0f);
                REQUIRE(game.view_frame().y == mid - camera_config::camera_move_speed);
            }
        }
    }
}

SCENARIO("the view frame clamps at the edges of the world", "[ecs][controls][view_frame]"){
    GIVEN("a fresh ecs world with a player to hold the bindings"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        auto player_id = game.create_player(cursor_id);

        WHEN("left is held at the origin"){
            controls().simulate_input(key_hold_of(game_config::key_hold_actions::move_left), player_id, 1.0f);

            THEN("the frame clamps rather than going negative"){
                REQUIRE(game.view_frame().x == 0.0f);
            }
        }

        WHEN("up is held at the origin"){
            controls().simulate_input(key_hold_of(game_config::key_hold_actions::move_up), player_id, 1.0f);

            THEN("the frame clamps rather than going negative"){
                REQUIRE(game.view_frame().y == 0.0f);
            }
        }

        WHEN("right is held long past the far edge"){
            hold_until_clamped(game_config::key_hold_actions::move_right, player_id,
                frame_span_x(), camera_config::camera_move_speed);

            THEN("it clamps to the world's width less the frame's own width"){
                REQUIRE(game.view_frame().x == frame_span_x());
            }
            THEN("the frame's far edge sits exactly on the world's"){
                REQUIRE(game.view_frame().x + game.view_frame().width == level_config::world_x);
            }
            THEN("y was never touched"){
                REQUIRE(game.view_frame().y == 0.0f);
            }
        }

        WHEN("down is held long past the bottom edge"){
            hold_until_clamped(game_config::key_hold_actions::move_down, player_id,
                frame_span_y(), camera_config::camera_move_speed);

            THEN("it clamps to the world's height less the frame's own height"){
                REQUIRE(game.view_frame().y == frame_span_y());
            }
            THEN("the frame's bottom edge sits exactly on the world's"){
                REQUIRE(game.view_frame().y + game.view_frame().height == level_config::world_y);
            }
        }

        WHEN("a single enormous move is asked for"){
            frame().move_camera(Vector2{level_config::world_x * 10.0f, level_config::world_y * 10.0f});

            THEN("both axes clamp to the far edge"){
                REQUIRE(game.view_frame().x == frame_span_x());
                REQUIRE(game.view_frame().y == frame_span_y());
            }
        }

        WHEN("a single enormous negative move is asked for"){
            frame().move_camera(Vector2{-level_config::world_x * 10.0f, -level_config::world_y * 10.0f});

            THEN("both axes clamp to the origin"){
                REQUIRE(game.view_frame().x == 0.0f);
                REQUIRE(game.view_frame().y == 0.0f);
            }
        }

        WHEN("the frame is driven onto the far edge and then back"){
            hold_until_clamped(game_config::key_hold_actions::move_down, player_id,
                frame_span_y(), camera_config::camera_move_speed);
            REQUIRE(game.view_frame().y == frame_span_y());

            controls().simulate_input(key_hold_of(game_config::key_hold_actions::move_up), player_id, 1.0f);

            THEN("it comes off the edge by exactly one second of travel"){
                REQUIRE(game.view_frame().y == frame_span_y() - camera_config::camera_move_speed);
            }
        }
    }
}

SCENARIO("the view frame does not leak between scenarios", "[ecs][controls][view_frame]"){
    GIVEN("a world where the frame was driven off the origin"){
        {
            testing::ecs_test_game game;
            hold_until_clamped(game_config::key_hold_actions::move_down, 0,
                frame_span_y(), camera_config::camera_move_speed);
            REQUIRE(game.view_frame().y == frame_span_y());
        }

        WHEN("a new world is built"){
            testing::ecs_test_game game;

            THEN("the frame is back at the origin"){
                REQUIRE(game.view_frame().x == 0.0f);
                REQUIRE(game.view_frame().y == 0.0f);
            }
        }
    }
}

// -----------------------------------------------------------------------------
// menu keys -> menu_graph navigation.
//
// Driven end to end: simulate_input runs the control map's action, which queues
// a key_press, which menu_graph's own handler picks up on the flush. Nothing
// about the transition is faked.
// -----------------------------------------------------------------------------

// SCENARIO("menu keys navigate the menu graph", "[controls][menus]"){
//     GIVEN("a fresh ecs world and a menu graph listening"){
//         testing::ecs_test_game game;
//         menus::menu_graph menus;
//         listener<events::key_press> navigation([&menus](const events::key_press& event) -> void {
//             menus.navigate(event.get_key());
//         });
// 
//         THEN("it starts on the blank menu"){
//             REQUIRE(menus.current_ == blank_menu);
//         }
// 
//         WHEN("each menu key is pressed from blank"){
//             const std::vector<std::pair<int, size_t>> routes = {
//                 {game_config::key_press_actions::menu_open,      tab_menu},
//                 {game_config::key_press_actions::shop_open,      shop_menu},
//                 {game_config::key_press_actions::quests_open,    quest_menu},
//                 {game_config::key_press_actions::inventory_open, inventory_menu},
//                 {game_config::key_press_actions::map_open,       map_menu},
//                 {game_config::key_press_actions::back,           pause_menu}
//             };
// 
//             THEN("each opens its own menu, and back returns to blank"){
//                 for(const auto& route : routes){
//                     press(route.first);
//                     REQUIRE(menus.current_ == route.second);
// 
//                     press(game_config::key_press_actions::back);
//                     REQUIRE(menus.current_ == blank_menu);
//                 }
//             }
//         }
// 
//         WHEN("a menu is open"){
//             press(game_config::key_press_actions::shop_open);
//             REQUIRE(menus.current_ == shop_menu);
// 
//             THEN("another menu's key does nothing - the only edge out is back"){
//                 press(game_config::key_press_actions::map_open);
//                 REQUIRE(menus.current_ == shop_menu);
// 
//                 press(game_config::key_press_actions::inventory_open);
//                 REQUIRE(menus.current_ == shop_menu);
//             }
//             THEN("its own key does not re-enter it either"){
//                 press(game_config::key_press_actions::shop_open);
//                 REQUIRE(menus.current_ == shop_menu);
//             }
//             THEN("back leaves to blank, and a second back opens pause"){
//                 press(game_config::key_press_actions::back);
//                 REQUIRE(menus.current_ == blank_menu);
// 
//                 press(game_config::key_press_actions::back);
//                 REQUIRE(menus.current_ == pause_menu);
//             }
//         }
// 
//         WHEN("a key with no edge is pressed from blank"){
//             press(game_config::key_press_actions::dog_switch);
// 
//             THEN("the menu does not move"){
//                 REQUIRE(menus.current_ == blank_menu);
//             }
//         }
// 
//         WHEN("menus are opened and closed repeatedly"){
//             press(game_config::key_press_actions::menu_open);
//             press(game_config::key_press_actions::back);
//             press(game_config::key_press_actions::map_open);
//             press(game_config::key_press_actions::back);
// 
//             THEN("the graph ends where it started"){
//                 REQUIRE(menus.current_ == blank_menu);
//             }
//         }
//     }
// }

SCENARIO("a panned view frame maps the mouse onto the world under it", "[ecs][controls][view_frame]"){
    GIVEN("a player dog, and a view frame panned right"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        auto player_id = game.create_player(cursor_id);
        auto khiri_id = game.create_khiri();
        auto& rendering = systems::rendering_system::get_instance();

        controls().simulate_input(key_hold_of(game_config::key_hold_actions::move_right), player_id, 1.0f);
        auto frame = game.view_frame();
        REQUIRE(frame.x > 0.0f);

        WHEN("a point on the screen is mapped into the world"){
            auto screen = Vector2{600.0f, 400.0f};
            auto world = rendering.screen_to_world(screen);

            THEN("it is offset by the frame's origin"){
                REQUIRE(world.x == screen.x + frame.x);
                REQUIRE(world.y == screen.y + frame.y);
            }
        }

        WHEN("a point past the canvas edge is mapped into the world"){
            auto world = rendering.screen_to_world(Vector2{-50.0f, level_config::screen_height + 50.0f});

            THEN("it is clamped to the visible frame"){
                REQUIRE(world.x == frame.x);
                REQUIRE(world.y == frame.y + level_config::screen_height);
            }
        }

        WHEN("the dog is drawn under the mouse and the cursor is synced to it"){
            auto screen = Vector2{600.0f, 400.0f};
            auto world = rendering.screen_to_world(screen);
            game.move_entity(khiri_id, world);
            game.move_entity(cursor_id, world);
            controls().simulate_input(mouse_press_of(MOUSE_BUTTON_LEFT), cursor_id);
            flush();

            THEN("a left click selects the dog, not whatever sits at the unpanned screen point"){
                REQUIRE(selection().selected() == static_cast<int>(khiri_id));
            }
        }
    }
}

SCENARIO("the control input system learns the cursor id from the cursor created event", "[control][cursor]"){
    GIVEN("a fresh ecs world with the control input system listening"){
        testing::ecs_test_game game;
        auto& input = systems::control_input_system::get_instance();
        REQUIRE(input.get_cursor_id() == game_config::empty_entity);

        WHEN("the cursor is built"){
            auto cursor_id = game.create_cursor();

            THEN("the system holds the cursor id"){
                REQUIRE(input.get_cursor_id() == static_cast<int>(cursor_id));
            }
        }
        WHEN("the system is cleared"){
            game.create_cursor();
            input.clear();

            THEN("the cursor id is forgotten"){
                REQUIRE(input.get_cursor_id() == game_config::empty_entity);
            }
        }
    }
}
