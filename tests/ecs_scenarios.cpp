#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "ecs_test_game.h"
#include "component.h"
#include "component_managers.hpp"
#include "component_helpers.hpp"

SCENARIO("creating an entity allocates an id and announces it", "[ecs][lifespan]"){
    GIVEN("a fresh ecs world"){
        testing::ecs_test_game game;

        THEN("it starts with no components and empty layers"){
            REQUIRE(game.total_components() == 0);
            REQUIRE(game.layer_size(level_config::draw_layers::dogs) == 0);
        }

        WHEN("an entity is created"){
            auto entity_id = game.create_empty(level_config::draw_layers::dogs);

            THEN("it lands in the layer it was created on"){
                REQUIRE(game.layer_size(level_config::draw_layers::dogs) == 1);
                REQUIRE(game.layer_contains(level_config::draw_layers::dogs, entity_id));
            }
            THEN("no other layer picked it up"){
                REQUIRE(game.layer_size(level_config::draw_layers::stations) == 0);
                REQUIRE(game.layer_size(level_config::draw_layers::hud) == 0);
            }
        }

        WHEN("several entities are created"){
            auto first = game.create_empty(level_config::draw_layers::dogs);
            auto second = game.create_empty(level_config::draw_layers::dogs);
            auto third = game.create_empty(level_config::draw_layers::stations);

            THEN("each gets a distinct id"){
                REQUIRE(first != second);
                REQUIRE(second != third);
                REQUIRE(first != third);
            }
            THEN("they are distributed across the layers they asked for"){
                REQUIRE(game.layer_size(level_config::draw_layers::dogs) == 2);
                REQUIRE(game.layer_size(level_config::draw_layers::stations) == 1);
            }
        }
    }
}

SCENARIO("building an entity registers its components", "[ecs][components]"){
    GIVEN("a fresh ecs world"){
        testing::ecs_test_game game;

        WHEN("a renderable entity is built"){
            auto entity_id = game.create_renderable(level_config::draw_layers::decoration,
                                                    Vector2{64.0f, 128.0f});

            THEN("only the components its builder registered are present"){
                REQUIRE(game.has_position(entity_id));
                REQUIRE(game.has_renderable(entity_id));
                REQUIRE(game.num_components(entity_id) == 2);
            }
            THEN("the position component holds what it was built with"){
                auto* position = component_managers::entity_positional_manager_.get_component(entity_id);
                REQUIRE(position != nullptr);
                REQUIRE(position->get_position().x == 64.0f);
                REQUIRE(position->get_position().y == 128.0f);
            }
        }

        WHEN("an entity is built with no components"){
            auto entity_id = game.create_empty(level_config::draw_layers::dogs);

            THEN("nothing is registered for it"){
                REQUIRE(game.num_components(entity_id) == 0);
                REQUIRE(game.total_components() == 0);
            }
        }

        WHEN("the player is built"){
            auto cursor_id = game.create_empty(level_config::draw_layers::cursor);
            auto player_id = game.create_player(cursor_id);

            THEN("it carries its controls component"){
                REQUIRE(game.has_controls(player_id));
            }
        }
    }
}

SCENARIO("removing an entity clears its components and drops it from the layers", "[ecs][lifespan]"){
    GIVEN("a world with a renderable entity"){
        testing::ecs_test_game game;
        auto entity_id = game.create_renderable(level_config::draw_layers::decoration);

        REQUIRE(game.num_components(entity_id) == 2);
        REQUIRE(game.layer_contains(level_config::draw_layers::decoration, entity_id));

        WHEN("it is removed"){
            game.remove(entity_id);

            THEN("every one of its components is gone"){
                REQUIRE(game.num_components(entity_id) == 0);
                REQUIRE(game.total_components() == 0);
            }
            THEN("it is gone from the render layer"){
                REQUIRE_FALSE(game.layer_contains(level_config::draw_layers::decoration, entity_id));
                REQUIRE(game.layer_size(level_config::draw_layers::decoration) == 0);
            }
        }
    }

    GIVEN("a world with several entities on one layer"){
        testing::ecs_test_game game;
        auto first = game.create_renderable(level_config::draw_layers::dogs);
        auto second = game.create_renderable(level_config::draw_layers::dogs);
        auto third = game.create_renderable(level_config::draw_layers::dogs);

        WHEN("the middle one is removed"){
            game.remove(second);

            THEN("only that one leaves the layer"){
                REQUIRE(game.layer_size(level_config::draw_layers::dogs) == 2);
                REQUIRE(game.layer_contains(level_config::draw_layers::dogs, first));
                REQUIRE_FALSE(game.layer_contains(level_config::draw_layers::dogs, second));
                REQUIRE(game.layer_contains(level_config::draw_layers::dogs, third));
            }
            THEN("the others keep their components"){
                REQUIRE(game.num_components(first) == 2);
                REQUIRE(game.num_components(third) == 2);
            }
        }
    }

    GIVEN("a world where an id has been recycled"){
        testing::ecs_test_game game;
        auto first = game.create_empty(level_config::draw_layers::dogs);
        game.remove(first);

        WHEN("another entity is created"){
            auto second = game.create_renderable(level_config::draw_layers::dogs);

            THEN("the freed id is reused"){
                REQUIRE(second == first);
            }
            THEN("it carries only its own components, not the dead entity's"){
                REQUIRE(game.num_components(second) == 2);
            }
        }
    }
}

SCENARIO("building the cursor registers its components", "[ecs][components][cursor]"){
    GIVEN("a fresh ecs world"){
        testing::ecs_test_game game;

        WHEN("the cursor is built"){
            auto cursor_id = game.create_cursor();

            THEN("it carries exactly the five its builder registers"){
                REQUIRE(game.has_position(cursor_id));
                REQUIRE(game.has_mouse_input(cursor_id));
                REQUIRE(game.has_renderable(cursor_id));
                REQUIRE(game.has_collision(cursor_id));
                REQUIRE(game.num_components(cursor_id) == 5);
            }
            THEN("it takes no movement and no keyboard controls"){
                REQUIRE_FALSE(game.has_movement(cursor_id));
                REQUIRE_FALSE(game.has_controls(cursor_id));
            }
            THEN("it lands on the cursor layer"){
                REQUIRE(game.layer_contains(level_config::draw_layers::cursor, cursor_id));
            }
            THEN("it has one sprite slot and one hitbox variant, both at index 0"){
                auto* renderable = component_managers::entity_renderable_manager_.get_component(cursor_id);
                REQUIRE(renderable != nullptr);
                REQUIRE(renderable->get_layers().size() == 1);
                REQUIRE(renderable->get_layers()[0].get_active_index() == 0);

                auto* collision = component_managers::entity_collision_manager_.get_component(cursor_id);
                REQUIRE(collision != nullptr);
                REQUIRE(collision->get_hitbox_component().get_hitboxes().size() == 1);
                REQUIRE(collision->get_hitbox_component().get_hitbox_index() == 0);
            }
            THEN("its hitbox is the size cursor_attributes asks for"){
                auto* collision = component_managers::entity_collision_manager_.get_component(cursor_id);
                auto box = collision->get_hitbox_component().get_hitbox().get_box();
                REQUIRE(box.width == entity_config::cursor_attributes[entity_config::attributes::frame_width]);
                REQUIRE(box.height == entity_config::cursor_attributes[entity_config::attributes::frame_height]);
            }
            THEN("it binds both mouse buttons"){
                auto* mouse = component_managers::entity_mouse_input_manager_.get_component(cursor_id);
                REQUIRE(mouse != nullptr);
                REQUIRE(mouse->get_inputs().size() == game_config::cursor_controls.size());
            }
        }
    }

    GIVEN("a world where the player built the cursor"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_empty(level_config::draw_layers::cursor);
        auto player_id = game.create_player(cursor_id);

        THEN("the cursor got its components through the player builder"){
            REQUIRE(cursor_id != player_id);
            REQUIRE(game.num_components(cursor_id) == 5);
            REQUIRE(game.has_mouse_input(cursor_id));
        }
        THEN("the keyboard controls went to the player, not the cursor"){
            REQUIRE(game.has_controls(player_id));
            REQUIRE_FALSE(game.has_controls(cursor_id));
        }
    }
}

SCENARIO("removing the cursor unregisters every component it held", "[ecs][lifespan][cursor]"){
    GIVEN("a world with a cursor"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();

        REQUIRE(game.num_components(cursor_id) == 5);
        REQUIRE(game.total_components() == 5);

        WHEN("it is removed"){
            game.remove(cursor_id);

            THEN("all five managers dropped it"){
                REQUIRE_FALSE(game.has_position(cursor_id));
                REQUIRE_FALSE(game.has_mouse_input(cursor_id));
                REQUIRE_FALSE(game.has_renderable(cursor_id));
                REQUIRE_FALSE(game.has_collision(cursor_id));
                REQUIRE(game.num_components(cursor_id) == 0);
                REQUIRE(game.total_components() == 0);
            }
            THEN("it leaves the cursor layer"){
                REQUIRE_FALSE(game.layer_contains(level_config::draw_layers::cursor, cursor_id));
                REQUIRE(game.layer_size(level_config::draw_layers::cursor) == 0);
            }
        }
    }

    GIVEN("a world with a cursor and another entity"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        auto other_id = game.create_renderable(level_config::draw_layers::decoration);

        WHEN("the cursor is removed"){
            game.remove(cursor_id);

            THEN("only the cursor's components go"){
                REQUIRE(game.num_components(cursor_id) == 0);
                REQUIRE(game.num_components(other_id) == 2);
                REQUIRE(game.total_components() == 2);
            }
        }
    }

    GIVEN("a world where the cursor's id has been recycled"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        game.remove(cursor_id);

        WHEN("a bare entity takes the freed id"){
            auto reused_id = game.create_empty(level_config::draw_layers::dogs);

            THEN("it inherits none of the cursor's components"){
                REQUIRE(reused_id == cursor_id);
                REQUIRE(game.num_components(reused_id) == 0);
                REQUIRE(game.total_components() == 0);
            }
        }
    }
}

SCENARIO("the ecs world starts clean for every scenario", "[ecs][harness]"){
    GIVEN("a world that had entities in a previous scenario"){
        testing::ecs_test_game game;

        THEN("no components or layer entries survived"){
            REQUIRE(game.total_components() == 0);
            for(size_t layer = 0; layer < level_config::draw_layers::size; ++layer){
                REQUIRE(game.layer_size(layer) == 0);
            }
        }
    }
}

SCENARIO("a facing with no matching sprite variant is ignored", "[ecs][components][facing]"){
    GIVEN("a player dog, which carries left and right variants only"){
        testing::ecs_test_game game;
        auto khiri_id = game.create_khiri();

        auto* renderable = component_managers::entity_renderable_manager_.get_component(khiri_id);
        auto* collision = component_managers::entity_collision_manager_.get_component(khiri_id);
        REQUIRE(renderable != nullptr);
        REQUIRE(collision != nullptr);
        REQUIRE(renderable->get_layers().front().num_sprites() == 2);
        REQUIRE(collision->get_hitbox_component().num_hitboxes() == 2);

        component_helpers::set_facing_index(khiri_id, level_config::directions::left);
        REQUIRE(renderable->get_layers().front().get_active_index()
            == level_config::directions::left);

        WHEN("it is told to face up, which it has no sprite for"){
            component_helpers::set_facing_index(khiri_id, level_config::directions::up);

            THEN("the sprite index is left where it was"){
                REQUIRE(renderable->get_layers().front().get_active_index()
                    == level_config::directions::left);
            }
            THEN("the hitbox index is left where it was"){
                REQUIRE(collision->get_hitbox_component().get_hitbox_index()
                    == level_config::directions::left);
            }
            THEN("reading the sprite and hitbox stays in range"){
                REQUIRE(renderable->get_layers().front().get_active_index()
                    < renderable->get_layers().front().num_sprites());
                REQUIRE(collision->get_hitbox_component().get_hitbox_index()
                    < collision->get_hitbox_component().num_hitboxes());
            }
        }

        WHEN("it is told to face down, which it has no sprite for"){
            component_helpers::set_facing_index(khiri_id, level_config::directions::down);

            THEN("the facing is unchanged and still in range"){
                REQUIRE(renderable->get_layers().front().get_active_index()
                    == level_config::directions::left);
                REQUIRE(collision->get_hitbox_component().get_hitbox_index()
                    == level_config::directions::left);
            }
        }

        WHEN("it is told to face right, which it does have"){
            component_helpers::set_facing_index(khiri_id, level_config::directions::right);

            THEN("the facing changes"){
                REQUIRE(renderable->get_layers().front().get_active_index()
                    == level_config::directions::right);
                REQUIRE(collision->get_hitbox_component().get_hitbox_index()
                    == level_config::directions::right);
            }
        }
    }
}

SCENARIO("npc dogs build with the same components as a player dog", "[ecs][components][dogs]"){
    GIVEN("a fresh ecs world"){
        testing::ecs_test_game game;
        Vector2 spawn{level_config::edge_weight * 10.0f, level_config::edge_weight * 10.0f};

        WHEN("a customer dog is built"){
            auto customer_id = game.create_customer_dog(spawn);

            THEN("it carries the player dog's seven components"){
                REQUIRE(game.has_position(customer_id));
                REQUIRE(game.has_renderable(customer_id));
                REQUIRE(game.has_collision(customer_id));
                REQUIRE(game.has_movement(customer_id));
                REQUIRE(game.has_selectable(customer_id));
                REQUIRE(game.has_interactor(customer_id));
                REQUIRE(game.has_state_machine(customer_id));
                REQUIRE(game.num_components(customer_id) == 7);
            }
            THEN("its kind separates it from a player dog"){
                REQUIRE(game.selectable_kind_of(customer_id)
                    == entity_config::selectable_kinds::customer_dog_kind);
            }
            THEN("it stands where it was built"){
                auto* position = component_managers::entity_positional_manager_.get_component(customer_id);
                REQUIRE(position->get_position().x == spawn.x);
                REQUIRE(position->get_position().y == spawn.y);
            }
        }

        WHEN("a waiter dog is built"){
            auto waiter_id = game.create_waiter_dog(spawn);

            THEN("it carries eight components"){
                REQUIRE(game.num_components(waiter_id) == 8);
                REQUIRE(game.has_movement(waiter_id));
                REQUIRE(game.has_interactor(waiter_id));
                REQUIRE(game.has_state_machine(waiter_id));
            }
            THEN("its kind separates it from a customer"){
                REQUIRE(game.selectable_kind_of(waiter_id)
                    == entity_config::selectable_kinds::waiter_dog_kind);
            }
        }

        WHEN("a player dog and an npc dog share the world"){
            auto mack_id = game.create_mack();
            auto customer_id = game.create_customer_dog(spawn);

            THEN("they hold the same component set"){
                REQUIRE(game.num_components(mack_id) == game.num_components(customer_id));
            }
            THEN("only the player dog answers to the player dog kind"){
                REQUIRE(game.selectable_kind_of(mack_id)
                    == entity_config::selectable_kinds::player_dog_kind);
                REQUIRE(game.selectable_kind_of(customer_id)
                    != entity_config::selectable_kinds::player_dog_kind);
            }
        }
    }
}

SCENARIO("decorations, stations and food build their component sets", "[ecs][components][decoration][station]"){
    GIVEN("a fresh ecs world"){
        testing::ecs_test_game game;
        Vector2 spot{level_config::edge_weight * 12.0f, level_config::edge_weight * 12.0f};

        WHEN("a decoration is built"){
            auto decoration_id = game.create_test_decoration(spot);

            THEN("it holds a position, a renderable, a collision and a selectable"){
                REQUIRE(game.has_position(decoration_id));
                REQUIRE(game.has_renderable(decoration_id));
                REQUIRE(game.has_collision(decoration_id));
                REQUIRE(game.has_selectable(decoration_id));
                REQUIRE(game.num_components(decoration_id) == 6);
            }
            THEN("it answers to the decoration kind"){
                REQUIRE(game.selectable_kind_of(decoration_id)
                    == entity_config::selectable_kinds::decoration_kind);
            }
            THEN("having a hitbox puts it in the spatial index and the graph"){
                REQUIRE(game.is_tracked(decoration_id));
                REQUIRE(game.graph_marks(decoration_id, game.hitbox_of(decoration_id)));
            }
        }

        WHEN("a table is built"){
            auto table_id = game.create_table(spot);

            THEN("it is a decoration plus an interaction"){
                REQUIRE(game.has_position(table_id));
                REQUIRE(game.has_renderable(table_id));
                REQUIRE(game.has_collision(table_id));
                REQUIRE(game.has_selectable(table_id));
                REQUIRE(game.has_interactable(table_id));
                REQUIRE(game.num_components(table_id) == 6);
            }
            THEN("it answers to the station kind, not the decoration kind"){
                REQUIRE(game.selectable_kind_of(table_id)
                    == entity_config::selectable_kinds::station_kind);
            }
            THEN("it offers left and right interaction slots only"){
                auto* interactable = component_managers::entity_interactable_manager_.get_component(table_id);
                REQUIRE(interactable != nullptr);

                auto left = interactable->get_slot_offset(level_config::directions::left);
                REQUIRE(left.has_value());
                REQUIRE(left->x == level_config::edge_weight * -1.0f);
                REQUIRE(left->y == level_config::edge_weight * 0.75f);

                auto right = interactable->get_slot_offset(level_config::directions::right);
                REQUIRE(right.has_value());
                REQUIRE(right->x == level_config::edge_weight * 2.0f);
                REQUIRE(right->y == level_config::edge_weight * 0.75f);

                REQUIRE_FALSE(interactable->get_slot_offset(level_config::directions::up).has_value());
                REQUIRE_FALSE(interactable->get_slot_offset(level_config::directions::down).has_value());
            }
        }

        WHEN("a food counter is built"){
            auto counter_id = game.create_wooden_food_counter(spot);

            THEN("it carries the station component set"){
                REQUIRE(game.has_selectable(counter_id));
                REQUIRE(game.has_interactable(counter_id));
                REQUIRE(game.has_storage(counter_id));
                REQUIRE(game.num_components(counter_id) == 7);
            }
            THEN("it offers left and right interaction slots only"){
                auto* interactable = component_managers::entity_interactable_manager_.get_component(counter_id);
                REQUIRE(interactable != nullptr);

                auto left = interactable->get_slot_offset(level_config::directions::left);
                REQUIRE(left.has_value());
                REQUIRE(left->x == level_config::edge_weight * -1.0f);
                REQUIRE(left->y == level_config::edge_weight * 0.75f);

                auto right = interactable->get_slot_offset(level_config::directions::right);
                REQUIRE(right.has_value());
                REQUIRE(right->x == level_config::edge_weight * 2.0f);
                REQUIRE(right->y == level_config::edge_weight * 0.75f);

                REQUIRE_FALSE(interactable->get_slot_offset(level_config::directions::up).has_value());
                REQUIRE_FALSE(interactable->get_slot_offset(level_config::directions::down).has_value());
            }
        }

        WHEN("a cooking station is built"){
            auto cooking_station = static_cast<size_t>(GENERATE(range(static_cast<int>(entity_config::stove), static_cast<int>(entity_config::stations_size))));
            auto station_id = game.create_cooking_station(cooking_station, spot);

            THEN("it carries the station component set plus recipes, a state machine and a hud"){
                REQUIRE(game.has_position(station_id));
                REQUIRE(game.has_renderable(station_id));
                REQUIRE(game.has_collision(station_id));
                REQUIRE(game.has_selectable(station_id));
                REQUIRE(game.has_interactable(station_id));
                REQUIRE(game.has_recipes(station_id));
                REQUIRE(game.has_state_machine(station_id));
                REQUIRE(component_managers::hud_manager_.get_component(station_id) != nullptr);
                REQUIRE(game.num_components(station_id) == 9);
            }
            THEN("it answers to the station kind"){
                REQUIRE(game.selectable_kind_of(station_id)
                    == entity_config::selectable_kinds::station_kind);
            }
            THEN("it offers left and right interaction slots only"){
                auto* interactable = component_managers::entity_interactable_manager_.get_component(station_id);
                REQUIRE(interactable != nullptr);

                auto left = interactable->get_slot_offset(level_config::directions::left);
                REQUIRE(left.has_value());
                REQUIRE(left->x == level_config::edge_weight * -1.0f);
                REQUIRE(left->y == level_config::edge_weight * 0.75f);

                auto right = interactable->get_slot_offset(level_config::directions::right);
                REQUIRE(right.has_value());
                REQUIRE(right->x == level_config::edge_weight * 2.0f);
                REQUIRE(right->y == level_config::edge_weight * 0.75f);

                REQUIRE_FALSE(interactable->get_slot_offset(level_config::directions::up).has_value());
                REQUIRE_FALSE(interactable->get_slot_offset(level_config::directions::down).has_value());
            }
        }

        WHEN("a dishwasher is built"){
            auto dishwasher_id = game.create_dishwasher(spot);

            THEN("it carries the station component set"){
                REQUIRE(game.has_selectable(dishwasher_id));
                REQUIRE(game.has_interactable(dishwasher_id));
                REQUIRE(game.num_components(dishwasher_id) == 6);
            }
            THEN("it offers left and right interaction slots only"){
                auto* interactable = component_managers::entity_interactable_manager_.get_component(dishwasher_id);
                REQUIRE(interactable != nullptr);

                auto left = interactable->get_slot_offset(level_config::directions::left);
                REQUIRE(left.has_value());
                REQUIRE(left->x == level_config::edge_weight * -1.0f);
                REQUIRE(left->y == level_config::edge_weight * 0.75f);

                auto right = interactable->get_slot_offset(level_config::directions::right);
                REQUIRE(right.has_value());
                REQUIRE(right->x == level_config::edge_weight * 2.0f);
                REQUIRE(right->y == level_config::edge_weight * 0.75f);

                REQUIRE_FALSE(interactable->get_slot_offset(level_config::directions::up).has_value());
                REQUIRE_FALSE(interactable->get_slot_offset(level_config::directions::down).has_value());
            }
        }

        WHEN("food is built"){
            auto food_id = game.create_food(spot);

            THEN("it is placed, drawn and collidable, but not selectable"){
                REQUIRE(game.has_position(food_id));
                REQUIRE(game.has_renderable(food_id));
                REQUIRE(game.has_collision(food_id));
                REQUIRE_FALSE(game.has_selectable(food_id));
                REQUIRE(game.has_food(food_id));
                REQUIRE(game.num_components(food_id) == 4);
            }
            THEN("it knows which item it is"){
                REQUIRE(game.food_item_of(food_id) == entity_config::lasagna);
            }
            THEN("its hitbox is the shared food size"){
                auto box = game.hitbox_of(food_id);
                REQUIRE(box.width == entity_config::food_width);
                REQUIRE(box.height == entity_config::food_height);
            }
        }

        WHEN("a station is removed"){
            auto table_id = game.create_table(spot);
            auto footprint = game.hitbox_of(table_id);
            game.remove(table_id);

            THEN("every one of its components goes with it"){
                REQUIRE(game.num_components(table_id) == 0);
            }
            THEN("it releases its nodes and leaves the spatial index"){
                REQUIRE(game.graph_occupant_at(Vector2{footprint.x, footprint.y})
                    == graph_config::empty_node);
                REQUIRE_FALSE(game.is_tracked(table_id));
            }
        }
    }
}

SCENARIO("a station's graph footprint and interaction offsets follow it when it moves",
        "[ecs][station][interaction][movement]"){
    GIVEN("a table built at one position"){
        testing::ecs_test_game game;
        Vector2 original_position{level_config::edge_weight * 12.0f, level_config::edge_weight * 12.0f};
        auto table_id = game.create_table(original_position);
        REQUIRE(game.graph_marks(table_id, game.hitbox_of(table_id)));

        WHEN("the table is moved to a new position"){
            Vector2 new_position{level_config::edge_weight * 6.0f, level_config::edge_weight * 6.0f};
            game.move_entity(table_id, new_position);

            THEN("its old nodes are released and its new footprint is marked"){
                REQUIRE(game.graph_occupant_at(original_position) == graph_config::empty_node);
                REQUIRE(game.graph_marks(table_id, game.hitbox_of(table_id)));
            }

            AND_WHEN("a dog is sent to the table by entity id, using its current position"){
                auto* interactable = component_managers::entity_interactable_manager_.get_component(table_id);
                REQUIRE(interactable != nullptr);
                auto left_offset = interactable->get_slot_offset(level_config::directions::left);
                auto right_offset = interactable->get_slot_offset(level_config::directions::right);
                REQUIRE(left_offset.has_value());
                REQUIRE(right_offset.has_value());

                auto dog_id = game.create_mack();
                game.path_to(dog_id, new_position, table_id);
                REQUIRE(game.tick_until([&]{ return not game.has_path(dog_id); }, 4000));

                THEN("it walks to an interaction offset of the new position"){
                    auto final_footprint = game.hitbox_of(dog_id);
                    auto new_left = game.graph_node_position_at(
                        Vector2Add(new_position, left_offset.value()));
                    auto new_right = game.graph_node_position_at(
                        Vector2Add(new_position, right_offset.value()));
                    bool at_new_left = final_footprint.x == new_left.x and final_footprint.y == new_left.y;
                    bool at_new_right = final_footprint.x == new_right.x and final_footprint.y == new_right.y;
                    REQUIRE((at_new_left or at_new_right));
                }
                THEN("it does not walk to an offset of the table's original position"){
                    auto final_footprint = game.hitbox_of(dog_id);
                    auto stale_left = game.graph_node_position_at(
                        Vector2Add(original_position, left_offset.value()));
                    auto stale_right = game.graph_node_position_at(
                        Vector2Add(original_position, right_offset.value()));
                    bool at_stale_left = final_footprint.x == stale_left.x and final_footprint.y == stale_left.y;
                    bool at_stale_right = final_footprint.x == stale_right.x and final_footprint.y == stale_right.y;
                    REQUIRE_FALSE(at_stale_left);
                    REQUIRE_FALSE(at_stale_right);
                }
            }
        }
    }
}

SCENARIO("every food builds a food entity that knows which food it is", "[ecs][components][food]"){
    GIVEN("a fresh ecs world"){
        testing::ecs_test_game game;
        auto& lifespan = systems::entity_lifespan_system::get_instance();
        Vector2 spot{level_config::edge_weight * 12.0f, level_config::edge_weight * 12.0f};

        THEN("each food id builds a food entity carrying that id"){
            for(size_t food = 0; food < entity_config::foods_size; ++food){
                auto food_id = lifespan.create_food(food, spot);
                CAPTURE(food);
                REQUIRE(game.has_food(food_id));
                REQUIRE(game.food_item_of(food_id) == food);
            }
        }
    }
}
