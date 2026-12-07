#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include <optional>
#include <vector>

#include "ecs_test_game.h"
#include "component_helpers.hpp"
#include "component_managers.hpp"
#include "config.h"
#include "hud_element_builders.hpp"
#include "hud_systems/hud_systems.hpp"
#include "entity_config.h"
#include "items.h"
#include "sprite.h"
#include "system.h"

namespace {

    const float base_width = 2 * hud_config::nine_sprite_corner_width + hud_config::nine_sprite_centre_width;
    const float base_height = 2 * hud_config::nine_sprite_corner_height + hud_config::nine_sprite_centre_height;

    const std::vector<float> factors = {1.5f, 2.0f, 2.25f};

    Rectangle scaled_frame(float width_factor, float height_factor){
        return Rectangle{0.0f, 0.0f, base_width * width_factor, base_height * height_factor};
    }

    float centre_width(const sprite::nine_sprite& nine){
        return hud_config::nine_sprite_centre_width * nine.get_scale().x;
    }

    float centre_height(const sprite::nine_sprite& nine){
        return hud_config::nine_sprite_centre_height * nine.get_scale().y;
    }

    bool same_colour(Color left, Color right){
        return left.r == right.r and left.g == right.g and left.b == right.b and left.a == right.a;
    }
}

SCENARIO("a nine sprite at its base dimensions is unscaled", "[hud]"){
    GIVEN("a nine sprite whose frame is two corners plus one centre"){
        testing::ecs_test_game game;
        auto nine = sprite::nine_sprite(scaled_frame(1.0f, 1.0f), WHITE);

        THEN("the frame is kept as given"){
            REQUIRE(nine.get_frame().width == base_width);
            REQUIRE(nine.get_frame().height == base_height);
        }
        THEN("the centre is drawn at its own size"){
            REQUIRE(nine.get_scale().x == 1.0f);
            REQUIRE(nine.get_scale().y == 1.0f);
            REQUIRE(centre_width(nine) == hud_config::nine_sprite_centre_width);
            REQUIRE(centre_height(nine) == hud_config::nine_sprite_centre_height);
        }
    }
}

SCENARIO("a nine sprite stretches its centre to fill a larger frame", "[hud]"){
    GIVEN("frames scaled uniformly from the base dimensions"){
        testing::ecs_test_game game;

        THEN("the frame is the base dimensions times the factor"){
            for(auto factor : factors){
                auto nine = sprite::nine_sprite(scaled_frame(factor, factor), WHITE);
                CAPTURE(factor);
                REQUIRE(nine.get_frame().width == base_width * factor);
                REQUIRE(nine.get_frame().height == base_height * factor);
            }
        }
        THEN("the corners keep their size and the centre takes up the rest"){
            for(auto factor : factors){
                auto nine = sprite::nine_sprite(scaled_frame(factor, factor), WHITE);
                CAPTURE(factor);
                REQUIRE(2 * hud_config::nine_sprite_corner_width + centre_width(nine) == base_width * factor);
                REQUIRE(2 * hud_config::nine_sprite_corner_height + centre_height(nine) == base_height * factor);
            }
        }
        THEN("the centre grows by more than the factor, since the corners do not grow"){
            for(auto factor : factors){
                auto nine = sprite::nine_sprite(scaled_frame(factor, factor), WHITE);
                CAPTURE(factor);
                REQUIRE(nine.get_scale().x > factor);
                REQUIRE(nine.get_scale().y > factor);
            }
        }
        THEN("a square frame scales both axes alike"){
            for(auto factor : factors){
                auto nine = sprite::nine_sprite(scaled_frame(factor, factor), WHITE);
                CAPTURE(factor);
                REQUIRE(nine.get_scale().x == nine.get_scale().y);
            }
        }
    }

    GIVEN("a frame scaled differently on each axis"){
        testing::ecs_test_game game;
        auto nine = sprite::nine_sprite(scaled_frame(1.5f, 2.25f), WHITE);

        THEN("each axis is scaled from its own dimension"){
            REQUIRE(2 * hud_config::nine_sprite_corner_width + centre_width(nine) == base_width * 1.5f);
            REQUIRE(2 * hud_config::nine_sprite_corner_height + centre_height(nine) == base_height * 2.25f);
            REQUIRE(nine.get_scale().x < nine.get_scale().y);
        }
    }
}

SCENARIO("a nine sprite keeps the tint it was built with", "[hud]"){
    GIVEN("nine sprites built with different tints"){
        testing::ecs_test_game game;
        const Color translucent = Color{12, 34, 56, 78};

        auto white = sprite::nine_sprite(scaled_frame(1.0f, 1.0f), WHITE);
        auto red = sprite::nine_sprite(scaled_frame(1.0f, 1.0f), RED);
        auto faded = sprite::nine_sprite(scaled_frame(1.0f, 1.0f), translucent);

        THEN("each holds its own tint, alpha included"){
            REQUIRE(same_colour(white.get_tint(), WHITE));
            REQUIRE(same_colour(red.get_tint(), RED));
            REQUIRE(same_colour(faded.get_tint(), translucent));
        }
        THEN("one tint does not leak into another"){
            REQUIRE_FALSE(same_colour(white.get_tint(), red.get_tint()));
            REQUIRE_FALSE(same_colour(red.get_tint(), faded.get_tint()));
        }
    }

    GIVEN("a tinted nine sprite in a scaled frame"){
        testing::ecs_test_game game;

        THEN("scaling leaves the tint alone"){
            for(auto factor : factors){
                auto nine = sprite::nine_sprite(scaled_frame(factor, factor), RED);
                CAPTURE(factor);
                REQUIRE(same_colour(nine.get_tint(), RED));
            }
        }
    }
}

namespace {
    void register_hud_box(size_t hud_id, Vector2 position){
        std::vector<hitbox::hitbox> hitboxes{
            hitbox::hitbox(Rectangle{position.x, position.y, 16.0f, 16.0f})};
        component_helpers::register_hud_collision_component(hud_id,
            component_builders::build_hud_collision_component(
                component_builders::build_hud_hitbox_component(hitboxes, 0)));
    }
}

SCENARIO("the hud spatial system indexes hud boxes apart from the world", "[hud][spatial]"){
    GIVEN("a hud element with a hud collision box"){
        testing::ecs_test_game game;
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        const size_t hud_id = 40;
        const Vector2 position{level_config::graph_x + 32.0f, level_config::graph_y + 32.0f};
        register_hud_box(hud_id, position);

        WHEN("it is tracked"){
            hud_spatial.track(hud_id);

            THEN("the hud tree holds it"){
                REQUIRE(hud_spatial.is_tracked(hud_id));
                REQUIRE(hud_spatial.tracked_count() == 1);
            }
            THEN("a position inside its box still misses, because it has no active owner"){
                REQUIRE(hud_spatial.check_collision_with(Vector2Add(position, Vector2{8.0f, 8.0f}))
                    == game_config::empty_entity);
            }
            THEN("a position outside its box hits nothing"){
                REQUIRE(hud_spatial.check_collision_with(Vector2Subtract(position, Vector2{8.0f, 8.0f}))
                    == game_config::empty_entity);
            }
            THEN("the world spatial index does not see it"){
                REQUIRE_FALSE(game.is_tracked(hud_id));
            }
        }

        WHEN("it is tracked then untracked"){
            hud_spatial.track(hud_id);
            hud_spatial.untrack(hud_id);

            THEN("the hud tree is empty and the box no longer hits"){
                REQUIRE_FALSE(hud_spatial.is_tracked(hud_id));
                REQUIRE(hud_spatial.check_collision_with(Vector2Add(position, Vector2{8.0f, 8.0f}))
                    == game_config::empty_entity);
            }
        }
    }

    GIVEN("an id with only an entity collision box"){
        testing::ecs_test_game game;
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        const size_t entity_id = 41;
        const Vector2 position{level_config::graph_x + 32.0f, level_config::graph_y + 32.0f};
        std::vector<hitbox::hitbox> hitboxes{
            hitbox::hitbox(Rectangle{position.x, position.y, 16.0f, 16.0f})};
        component_helpers::register_entity_collision_component(entity_id,
            component_builders::build_entity_collision_component(
                component_builders::build_entity_hitbox_component(hitboxes, 0)));

        WHEN("tracking it is attempted"){
            hud_spatial.track(entity_id);

            THEN("the hud tree ignores it"){
                REQUIRE_FALSE(hud_spatial.is_tracked(entity_id));
                REQUIRE(hud_spatial.tracked_count() == 0);
            }
        }
    }
}

namespace {
    size_t create_hud_owner(){
        return systems::entity_lifespan_system::get_instance().create([](size_t id){
            auto base = sprite::nine_sprite(scaled_frame(1.0f, 1.0f), WHITE);
            component_helpers::add_hud_component(id, base);
        }, level_config::draw_layers::stations);
    }

    size_t create_boxed_element(size_t owner, Vector2 position){
        return hud_systems::hud_lifespan_system::get_instance().create_element(owner,
            [position](size_t id){ register_hud_box(id, position); });
    }

    const std::vector<size_t>& elements_of(size_t owner){
        return component_managers::hud_manager_.get_component(owner)->get_elements();
    }

    std::vector<size_t> recipe_buttons_of(size_t owner){
        std::vector<size_t> buttons;
        auto* recipes = component_managers::entity_recipes_manager_.get_component(owner);
        for(auto& recipe : recipes->get_selected_recipes()){
            buttons.push_back(recipe.get_button().value());
        }
        return buttons;
    }

    size_t previous_recipe_button_of(size_t owner){
        const auto& elements = elements_of(owner);
        return elements[elements.size() - 2];
    }

    size_t next_recipe_button_of(size_t owner){
        return elements_of(owner).back();
    }

    bool is_hidden(size_t button){
        return component_managers::hud_hidden_manager_.get_component(button)->is_hidden();
    }

    Vector2 centre_of(size_t hud_id){
        auto box = component_managers::hud_collision_manager_.get_component(hud_id)
            ->get_hitbox_component().get_hitbox().get_box();
        return Vector2{box.x + box.width * 0.5f, box.y + box.height * 0.5f};
    }
}

SCENARIO("a hud element is created against an owner with a hud", "[hud][lifespan]"){
    GIVEN("an owner entity with a hud component"){
        testing::ecs_test_game game;
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        auto owner = create_hud_owner();
        const Vector2 position{level_config::graph_x + 32.0f, level_config::graph_y + 32.0f};

        WHEN("an element with a hud box is created for it"){
            auto element = create_boxed_element(owner, position);

            THEN("the element gets its own id"){
                REQUIRE(element != owner);
                REQUIRE(element != static_cast<size_t>(game_config::empty_entity));
            }
            THEN("the owner lists it"){
                REQUIRE(elements_of(owner) == std::vector<size_t>{element});
            }
            THEN("the element points back at the owner"){
                auto* owner_component = component_managers::hud_owner_manager_.get_component(element);
                REQUIRE(owner_component != nullptr);
                REQUIRE(owner_component->get_owner() == owner);
            }
            THEN("the hud tree holds it and the world tree does not"){
                REQUIRE(hud_spatial.is_tracked(element));
                REQUIRE_FALSE(game.is_tracked(element));
            }
        }

        WHEN("an element is created then destroyed"){
            auto element = create_boxed_element(owner, position);
            hud_systems::hud_lifespan_system::get_instance().destroy_element(element);

            THEN("the owner no longer lists it"){
                REQUIRE(elements_of(owner).empty());
            }
            THEN("the hud tree drops it"){
                REQUIRE_FALSE(hud_spatial.is_tracked(element));
                REQUIRE(hud_spatial.tracked_count() == 0);
            }
            THEN("none of its hud components remain"){
                REQUIRE(component_helpers::num_registered_hud_components(element) == 0);
            }
            THEN("the owner is untouched"){
                REQUIRE(component_managers::hud_manager_.get_component(owner) != nullptr);
            }
        }
    }

    GIVEN("an owner entity with no hud component"){
        testing::ecs_test_game game;
        auto owner = game.create_empty(level_config::draw_layers::stations);

        WHEN("an element is created for it"){
            bool built = false;
            auto element = hud_systems::hud_lifespan_system::get_instance().create_element(owner,
                [&built](size_t){ built = true; });

            THEN("nothing is built and the empty sentinel comes back"){
                REQUIRE_FALSE(built);
                REQUIRE(element == static_cast<size_t>(game_config::empty_entity));
                REQUIRE(component_managers::hud_owner_manager_.size() == 0);
            }
        }
    }
}

SCENARIO("destroying an owner destroys its hud elements", "[hud][lifespan]"){
    GIVEN("an owner with two boxed hud elements"){
        testing::ecs_test_game game;
        auto& lifespan = systems::entity_lifespan_system::get_instance();
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        auto owner = create_hud_owner();
        auto first = create_boxed_element(owner,
            Vector2{level_config::graph_x + 32.0f, level_config::graph_y + 32.0f});
        auto second = create_boxed_element(owner,
            Vector2{level_config::graph_x + 96.0f, level_config::graph_y + 32.0f});
        REQUIRE(hud_spatial.tracked_count() == 2);

        WHEN("the owner is destroyed"){
            lifespan.destroy(owner);

            THEN("both elements leave the hud tree"){
                REQUIRE(hud_spatial.tracked_count() == 0);
            }
            THEN("neither element keeps any hud component"){
                REQUIRE(component_helpers::num_registered_hud_components(first) == 0);
                REQUIRE(component_helpers::num_registered_hud_components(second) == 0);
            }
            THEN("the owner's hud component is gone"){
                REQUIRE(component_managers::hud_manager_.get_component(owner) == nullptr);
            }
            THEN("the world is left empty"){
                REQUIRE(game.total_components() == 0);
            }
        }
    }
}

SCENARIO("a cooking station is built with a recipe button per recipe", "[hud][button]"){
    GIVEN("a stove, which has five recipes"){
        testing::ecs_test_game game;
        auto& lifespan = systems::entity_lifespan_system::get_instance();
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        const Vector2 position{level_config::graph_x + 64.0f, level_config::graph_y + 64.0f};
        auto stove = lifespan.create_stove(position);
        const auto buttons = recipe_buttons_of(stove);
        auto* recipes = component_managers::entity_recipes_manager_.get_component(stove);
        const size_t navigation_buttons = 2;
        const size_t total = hud_config::decoration_hud_button_count + buttons.size() + navigation_buttons;

        THEN("it owns a button per recipe and two navigation buttons on top of its three decoration buttons, all in the hud tree"){
            REQUIRE(buttons.size() == recipe_config::stove_recipes.size());
            REQUIRE(elements_of(stove).size() == total);
            REQUIRE(hud_spatial.tracked_count() == total);
        }
        THEN("each recipe button selects its own food"){
            for(size_t index = 0; index < buttons.size(); ++index){
                auto* clickable = component_managers::hud_clickable_manager_.get_component(buttons[index]);
                CAPTURE(index);
                REQUIRE(clickable != nullptr);
                REQUIRE(clickable->get_action() == hud_config::click_actions::select_recipe);
                auto* choice = std::get_if<components::recipe_choice>(&clickable->get_payload());
                REQUIRE(choice != nullptr);
                REQUIRE(choice->get_food_id() == recipes->get_selected_recipes()[index].get_food_id());
            }
        }
        THEN("each button has a position, a renderable, a hud box and a hidden component"){
            for(auto button : elements_of(stove)){
                REQUIRE(component_managers::hud_positional_manager_.get_component(button) != nullptr);
                REQUIRE(component_managers::hud_renderable_manager_.get_component(button) != nullptr);
                REQUIRE(component_managers::hud_collision_manager_.get_component(button) != nullptr);
                REQUIRE(component_managers::hud_hidden_manager_.get_component(button) != nullptr);
            }
        }
        THEN("every recipe button sits at the centre of the hud panel"){
            auto origin = Vector2Add(position, hud_config::cook_station_hud_offset);
            auto panel = hud_config::cook_station_hud_sprite;
            Vector2 expected{origin.x + (panel.width - hud_config::recipe_icon_width) / 2.0f,
                origin.y + (panel.height - hud_config::recipe_icon_height) / 2.0f};
            for(auto button : buttons){
                auto actual = component_managers::hud_positional_manager_.get_component(button)->get_position();
                REQUIRE(Vector2Equals(actual, expected));
            }
        }
        THEN("the navigation buttons sit at the left and right edges of the panel, scaled down"){
            auto origin = Vector2Add(position, hud_config::cook_station_hud_offset);
            auto panel = hud_config::cook_station_hud_sprite;
            auto size = hud_config::recipe_nav_button_size;
            auto previous = component_managers::hud_positional_manager_.get_component(previous_recipe_button_of(stove))->get_position();
            auto next = component_managers::hud_positional_manager_.get_component(next_recipe_button_of(stove))->get_position();
            REQUIRE(previous.x == Catch::Approx(origin.x));
            REQUIRE(next.x == Catch::Approx(origin.x + panel.width - size));
            REQUIRE(previous.y == Catch::Approx(next.y));
            auto box = component_managers::hud_collision_manager_.get_component(previous_recipe_button_of(stove))
                ->get_hitbox_component().get_hitbox().get_box();
            REQUIRE(box.width == Catch::Approx(size));
            REQUIRE(box.height == Catch::Approx(size));
        }
        THEN("only the selected recipe's button is shown"){
            auto selected = recipes->get_selected_recipe().get_button().value();
            for(auto button : buttons){
                CAPTURE(button);
                REQUIRE(is_hidden(button) == (button != selected));
            }
            REQUIRE_FALSE(is_hidden(previous_recipe_button_of(stove)));
            REQUIRE_FALSE(is_hidden(next_recipe_button_of(stove)));
        }
        THEN("each recipe icon is drawn without the world food offset, scaled to the icon size"){
            for(auto button : buttons){
                auto& body = component_managers::hud_renderable_manager_.get_component(button)->get_layers()[0];
                REQUIRE(Vector2Equals(body.get_active_sprite().get_draw_position_offset(), Vector2Zero()));
                auto frame = body.get_active_sprite().get_animation().get_frame();
                REQUIRE(frame.width * body.get_scale().x == Catch::Approx(hud_config::recipe_icon_width));
            }
        }
        THEN("the navigation art is drawn whole, scaled down from its frame"){
            auto& body = component_managers::hud_renderable_manager_.get_component(next_recipe_button_of(stove))->get_layers()[0];
            auto frame = body.get_active_sprite().get_animation().get_frame();
            REQUIRE(frame.width == Catch::Approx(hud_config::page_nav_button_art_size));
            REQUIRE(frame.width * body.get_scale().x == Catch::Approx(hud_config::recipe_nav_button_size));
        }
        THEN("the hud panel is tinted brownish cream"){
            auto tint = component_managers::hud_manager_.get_component(stove)->get_panels().back().get_base().get_tint();
            REQUIRE(tint.r == hud_config::cook_station_hud_tint.r);
            REQUIRE(tint.g == hud_config::cook_station_hud_tint.g);
            REQUIRE(tint.b == hud_config::cook_station_hud_tint.b);
        }
        THEN("the shown button is only hit once its stove is selected"){
            auto shown = recipes->get_selected_recipe().get_button().value();
            auto centre = centre_of(shown);
            REQUIRE(hud_spatial.check_collision_with(centre) == game_config::empty_entity);
            systems::selection_system::get_instance().select(stove);
            REQUIRE(hud_spatial.check_collision_with(centre) == static_cast<int>(shown));
        }

        WHEN("the stove is destroyed"){
            lifespan.destroy_cooking_station(stove);

            THEN("its buttons go with it"){
                REQUIRE(hud_spatial.tracked_count() == 0);
                REQUIRE(component_managers::hud_owner_manager_.size() == 0);
                REQUIRE(component_managers::hud_clickable_manager_.size() == 0);
                REQUIRE(component_managers::hud_hidden_manager_.size() == 0);
            }
        }
    }

    GIVEN("a chopping board"){
        testing::ecs_test_game game;
        auto& lifespan = systems::entity_lifespan_system::get_instance();
        auto board = lifespan.create_chopping_board(
            Vector2{level_config::graph_x + 64.0f, level_config::graph_y + 64.0f});

        THEN("every one of its recipes gets a button"){
            REQUIRE(recipe_buttons_of(board).size() == recipe_config::chopping_board_recipes.size());
        }
    }
}

SCENARIO("every station builds a button for each food in its hud list", "[hud][button]"){
    GIVEN("each cooking station built in turn"){
        testing::ecs_test_game game;
        auto& lifespan = systems::entity_lifespan_system::get_instance();
        const Vector2 position{level_config::graph_x + 64.0f, level_config::graph_y + 64.0f};
        const std::vector<std::pair<size_t, const std::vector<size_t>*>> stations{
            {entity_config::stations::stove, &hud_config::stove_hud_foods},
            {entity_config::stations::oven, &hud_config::oven_hud_foods},
            {entity_config::stations::espresso_station, &hud_config::espresso_station_hud_foods},
            {entity_config::stations::mini_fridge, &hud_config::mini_fridge_hud_foods},
            {entity_config::stations::bush, &hud_config::bush_hud_foods},
            {entity_config::stations::chopping_board, &hud_config::chopping_board_hud_foods}};

        THEN("each food in the list has a recipe holding its button"){
            for(auto& [station, foods] : stations){
                auto id = lifespan.create_station(station, position);
                auto* recipes = component_managers::entity_recipes_manager_.get_component(id);
                CAPTURE(station);
                REQUIRE(recipes != nullptr);
                for(auto food : *foods){
                    CAPTURE(food);
                    auto* recipe = recipes->find_recipe(food);
                    REQUIRE(recipe != nullptr);
                    REQUIRE(recipe->get_button().has_value());
                }
                lifespan.destroy_station(id);
            }
        }
    }

    GIVEN("the new foods"){
        THEN("the tiger pie is cooked in the oven and the sandvich in the mini fridge"){
            auto contains = [](const std::vector<int>& recipes, size_t food){
                return std::find(recipes.begin(), recipes.end(), static_cast<int>(food)) != recipes.end();
            };
            REQUIRE(contains(recipe_config::oven_recipes, entity_config::foods::tiger_pie));
            REQUIRE(contains(recipe_config::fridge_recipes, entity_config::foods::sandvich));
            REQUIRE_FALSE(contains(recipe_config::chopping_board_recipes, entity_config::foods::sandvich));
        }
    }
}

SCENARIO("the recipe navigation buttons walk the recipe carousel", "[hud][recipe]"){
    GIVEN("a selected stove showing its first recipe"){
        testing::ecs_test_game game;
        auto& lifespan = systems::entity_lifespan_system::get_instance();
        auto& hud_click = hud_systems::click_system::get_instance();
        auto stove = lifespan.create_stove(Vector2{level_config::graph_x + 64.0f, level_config::graph_y + 64.0f});
        systems::selection_system::get_instance().select(stove);
        auto* recipes = component_managers::entity_recipes_manager_.get_component(stove);
        const auto buttons = recipe_buttons_of(stove);
        const auto count = buttons.size();
        auto shown_buttons = [&buttons]{
            std::vector<size_t> shown;
            for(auto button : buttons){
                if(not is_hidden(button)){ shown.push_back(button); }
            }
            return shown;
        };

        WHEN("the next button is clicked"){
            REQUIRE(hud_click.click(centre_of(next_recipe_button_of(stove))));

            THEN("the second recipe is selected and only its button is shown"){
                REQUIRE(recipes->get_selected_recipe().get_button().value() == buttons[1]);
                REQUIRE(shown_buttons() == std::vector<size_t>{buttons[1]});
            }
        }

        WHEN("the previous button is clicked on the first recipe"){
            REQUIRE(hud_click.click(centre_of(previous_recipe_button_of(stove))));

            THEN("the carousel wraps to the last recipe"){
                REQUIRE(recipes->get_selected_recipe().get_button().value() == buttons[count - 1]);
                REQUIRE(shown_buttons() == std::vector<size_t>{buttons[count - 1]});
            }
        }

        WHEN("the next button is clicked once per recipe"){
            for(size_t click = 0; click < count; ++click){
                REQUIRE(hud_click.click(centre_of(next_recipe_button_of(stove))));
            }

            THEN("the carousel is back on the first recipe"){
                REQUIRE(recipes->get_selected_recipe().get_button().value() == buttons[0]);
                REQUIRE(shown_buttons() == std::vector<size_t>{buttons[0]});
            }
        }

        WHEN("the carousel has moved on"){
            REQUIRE(hud_click.click(centre_of(next_recipe_button_of(stove))));

            THEN("the hud tree hits the newly shown button and not the hidden first one"){
                auto hit = hud_systems::hud_spatial_system::get_instance()
                    .check_collision_with(centre_of(buttons[1]));
                REQUIRE(hit == static_cast<int>(buttons[1]));
            }
        }
    }
}

SCENARIO("selecting an owner activates its hud", "[hud][selection]"){
    GIVEN("two stoves, neither selected"){
        testing::ecs_test_game game;
        auto& lifespan = systems::entity_lifespan_system::get_instance();
        auto& selection = systems::selection_system::get_instance();
        auto first = lifespan.create_stove(Vector2{level_config::graph_x + 64.0f, level_config::graph_y + 64.0f});
        auto second = lifespan.create_stove(Vector2{level_config::graph_x + 256.0f, level_config::graph_y + 64.0f});
        auto is_active = [](size_t owner){
            return component_managers::hud_manager_.get_component(owner)->is_active();
        };

        THEN("both huds start inactive"){
            REQUIRE_FALSE(is_active(first));
            REQUIRE_FALSE(is_active(second));
        }

        WHEN("the first stove is selected"){
            selection.select(first);

            THEN("only its hud is active"){
                REQUIRE(is_active(first));
                REQUIRE_FALSE(is_active(second));
            }
        }

        WHEN("the first stove is selected then deselected"){
            selection.select(first);
            selection.deselect();

            THEN("its hud is inactive again"){
                REQUIRE_FALSE(is_active(first));
            }
        }

        WHEN("selection moves from the first stove to the second"){
            selection.select(first);
            selection.select(second);

            THEN("the hud follows the selection"){
                REQUIRE_FALSE(is_active(first));
                REQUIRE(is_active(second));
            }
        }
    }
}

SCENARIO("clicking a hud button runs its action and keeps the selection", "[hud][click]"){
    GIVEN("a selected stove and the cursor over its next recipe button"){
        testing::ecs_test_game game;
        auto& lifespan = systems::entity_lifespan_system::get_instance();
        auto& selection = systems::selection_system::get_instance();
        auto& controls = systems::control_input_system::get_instance();
        auto stove = lifespan.create_stove(Vector2{level_config::graph_x + 64.0f, level_config::graph_y + 64.0f});
        auto cursor = game.create_cursor();
        selection.select(stove);
        game.move_entity(cursor, centre_of(next_recipe_button_of(stove)));
        auto* recipes = component_managers::entity_recipes_manager_.get_component(stove);
        auto second_food = recipes->get_selected_recipes()[1].get_food_id();
        REQUIRE(recipes->get_selected_recipe().get_food_id() != second_food);

        WHEN("the left button is pressed"){
            controls.simulate_input(game_config::input{MOUSE_BUTTON_LEFT, game_config::mouse_press}, cursor);

            THEN("the stove's selected recipe becomes the second one"){
                REQUIRE(recipes->get_selected_recipe().get_food_id() == second_food);
            }
            THEN("the stove stays selected and its hud stays open"){
                REQUIRE(selection.selected() == static_cast<int>(stove));
                REQUIRE(component_managers::hud_manager_.get_component(stove)->is_active());
            }
        }

        WHEN("the right button is pressed"){
            controls.simulate_input(game_config::input{MOUSE_BUTTON_RIGHT, game_config::mouse_press}, cursor);

            THEN("the click is consumed by the hud"){
                REQUIRE(recipes->get_selected_recipe().get_food_id() == second_food);
                REQUIRE(selection.selected() == static_cast<int>(stove));
            }
        }
    }

    GIVEN("a stove whose hud is closed"){
        testing::ecs_test_game game;
        auto& lifespan = systems::entity_lifespan_system::get_instance();
        auto stove = lifespan.create_stove(Vector2{level_config::graph_x + 64.0f, level_config::graph_y + 64.0f});
        auto button = recipe_buttons_of(stove)[2];
        auto* recipes = component_managers::entity_recipes_manager_.get_component(stove);
        auto first_food = recipes->get_selected_recipe().get_food_id();

        WHEN("a click lands where a button would be"){
            auto consumed = hud_systems::click_system::get_instance().click(centre_of(button));

            THEN("the hud does not consume it and nothing changes"){
                REQUIRE_FALSE(consumed);
                REQUIRE(recipes->get_selected_recipe().get_food_id() == first_food);
            }
        }
    }
}

SCENARIO("a hud follows its owner when the owner moves", "[hud][move]"){
    GIVEN("a selected stove with its recipe buttons"){
        testing::ecs_test_game game;
        auto& lifespan = systems::entity_lifespan_system::get_instance();
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        const Vector2 start{level_config::graph_x + 64.0f, level_config::graph_y + 64.0f};
        auto stove = lifespan.create_stove(start);
        systems::selection_system::get_instance().select(stove);
        const auto& buttons = elements_of(stove);
        std::vector<Vector2> before;
        for(auto button : buttons){
            before.push_back(component_managers::hud_positional_manager_.get_component(button)->get_position());
        }
        auto old_centre = centre_of(buttons[0]);

        WHEN("the stove is moved"){
            const Vector2 shift{level_config::edge_weight * 4.0f, level_config::edge_weight * 2.0f};
            systems::movement_system::get_instance().update_position(stove, Vector2Add(start, shift));

            THEN("every button moves by the same amount"){
                for(size_t index = 0; index < buttons.size(); ++index){
                    auto after = component_managers::hud_positional_manager_.get_component(buttons[index])->get_position();
                    CAPTURE(index);
                    REQUIRE(Vector2Equals(after, Vector2Add(before[index], shift)));
                }
            }
            THEN("each button's box moves with it"){
                for(auto button : buttons){
                    auto box = component_managers::hud_collision_manager_.get_component(button)
                        ->get_hitbox_component().get_hitbox().get_box();
                    auto position = component_managers::hud_positional_manager_.get_component(button)->get_position();
                    REQUIRE(Vector2Equals(Vector2{box.x, box.y}, position));
                }
            }
            THEN("the hud tree finds the button at its new place and not its old one"){
                REQUIRE(hud_spatial.check_collision_with(centre_of(buttons[0])) == static_cast<int>(buttons[0]));
                REQUIRE(hud_spatial.check_collision_with(old_centre) != static_cast<int>(buttons[0]));
            }
        }
    }
}
 
SCENARIO("every food has its own recipe button builder", "[hud][button]"){
    GIVEN("a recipe button built for each food"){
        testing::ecs_test_game game;
        const Vector2 position{level_config::graph_x + 32.0f, level_config::graph_y + 32.0f};
        const size_t food_count = static_cast<size_t>(entity_config::foods::foods_size);

        THEN("each one is a select-recipe button carrying its food"){
            for(size_t food = 0; food < food_count; ++food){
                auto id = 100 + food;
                button_builders::build_recipe_button(food, id, position);
                auto* clickable = component_managers::hud_clickable_manager_.get_component(id);
                CAPTURE(food);
                REQUIRE(clickable != nullptr);
                REQUIRE(clickable->get_action() == hud_config::click_actions::select_recipe);
                auto* choice = std::get_if<components::recipe_choice>(&clickable->get_payload());
                REQUIRE(choice != nullptr);
                REQUIRE(choice->get_food_id() == food);
                REQUIRE(component_managers::hud_renderable_manager_.get_component(id) != nullptr);
                REQUIRE(component_managers::hud_collision_manager_.get_component(id) != nullptr);
            }
        }
    }

    GIVEN("a food id past the end of the foods"){
        testing::ecs_test_game game;
        const size_t unknown = static_cast<size_t>(entity_config::foods::foods_size);

        WHEN("a recipe button is built for it"){
            button_builders::build_recipe_button(unknown, 200, Vector2Zero());

            THEN("nothing is built"){
                REQUIRE(component_helpers::num_registered_hud_components(200) == 0);
            }
        }
    }
}

namespace {
    size_t create_gargoyle_at(Vector2 position){
        return systems::entity_lifespan_system::get_instance().create([position](size_t id){
            ecs_entities::build_gargoyle(id, position);
        }, level_config::draw_layers::decoration);
    }

    size_t create_poker_table_at(Vector2 position){
        return systems::entity_lifespan_system::get_instance().create([position](size_t id){
            ecs_entities::build_poker_table(id, position);
        }, level_config::draw_layers::decoration);
    }

    Rectangle hitbox_box_of(size_t id){
        return component_managers::entity_collision_manager_.get_component(id)
            ->get_hitbox_component().get_hitbox().get_box();
    }

    Rectangle panel_frame_of(size_t id){
        auto& panel = component_managers::hud_manager_.get_component(id)->get_panels()[0];
        return panel.get_base().get_frame();
    }

    Vector2 panel_origin_of(size_t id){
        auto& panel = component_managers::hud_manager_.get_component(id)->get_panels()[0];
        auto position = component_managers::entity_positional_manager_.get_component(id)->get_position();
        return Vector2Add(position, panel.get_offset());
    }

    Rectangle box_of_button(size_t button){
        return component_managers::hud_collision_manager_.get_component(button)
            ->get_hitbox_component().get_hitbox().get_box();
    }
}

SCENARIO("a decoration is built with a selectable and a hud of three buttons", "[hud][decoration]"){
    GIVEN("a gargoyle"){
        testing::ecs_test_game game;
        auto gargoyle = create_gargoyle_at(Vector2{level_config::graph_x + 256.0f, level_config::graph_y + 256.0f});

        THEN("it is a selectable decoration"){
            REQUIRE(game.selectable_kind_of(gargoyle) == entity_config::selectable_kinds::decoration_kind);
        }
        THEN("it is 1.5 edges tall"){
            REQUIRE(hitbox_box_of(gargoyle).height == Catch::Approx(level_config::edge_weight * 1.5f));
        }
        THEN("it has one panel and three buttons, in the order move, sell, store"){
            REQUIRE(component_managers::hud_manager_.get_component(gargoyle)->get_panels().size() == 1);
            auto& buttons = elements_of(gargoyle);
            REQUIRE(buttons.size() == 3);
            std::vector<size_t> actions{hud_config::click_actions::move_decoration,
                hud_config::click_actions::sell_decoration, hud_config::click_actions::store_item};
            for(size_t index = 0; index < buttons.size(); ++index){
                CAPTURE(index);
                REQUIRE(component_managers::hud_clickable_manager_.get_component(buttons[index])->get_action()
                    == actions[index]);
            }
        }
        THEN("the hud starts closed"){
            REQUIRE_FALSE(component_managers::hud_manager_.get_component(gargoyle)->is_active());
        }
    }
}

SCENARIO("the decoration hud panel sits outside the left edge", "[hud][decoration]"){
    GIVEN("a gargoyle, whose hitbox is shorter than the panel minimum"){
        testing::ecs_test_game game;
        auto gargoyle = create_gargoyle_at(Vector2{level_config::graph_x + 256.0f, level_config::graph_y + 256.0f});
        auto box = hitbox_box_of(gargoyle);
        auto frame = panel_frame_of(gargoyle);
        auto origin = panel_origin_of(gargoyle);

        THEN("the panel is as tall as the minimum fitting three buttons"){
            REQUIRE(frame.height == Catch::Approx(hud_config::decoration_hud_min_height));
            REQUIRE(frame.width == Catch::Approx(hud_config::decoration_hud_width));
        }
        THEN("the panel ends the edge gap before the hitbox"){
            REQUIRE(origin.x + frame.width + hud_config::decoration_hud_edge_gap == Catch::Approx(box.x));
        }
        THEN("the panel is centred on the hitbox vertically"){
            REQUIRE(origin.y + frame.height / 2.0f == Catch::Approx(box.y + box.height / 2.0f));
        }
    }

    GIVEN("a poker table, which is tall enough for the sixty percent rule"){
        testing::ecs_test_game game;
        auto table = create_poker_table_at(Vector2{level_config::graph_x + 512.0f, level_config::graph_y + 256.0f});
        auto box = hitbox_box_of(table);
        auto frame = panel_frame_of(table);

        THEN("the panel is sixty percent of the hitbox height"){
            REQUIRE(box.height * hud_config::decoration_hud_height_ratio > hud_config::decoration_hud_min_height);
            REQUIRE(frame.height == Catch::Approx(box.height * hud_config::decoration_hud_height_ratio));
        }
    }
}

SCENARIO("the decoration buttons are spaced evenly down the panel", "[hud][decoration]"){
    GIVEN("a gargoyle and a poker table"){
        testing::ecs_test_game game;
        auto gargoyle = create_gargoyle_at(Vector2{level_config::graph_x + 256.0f, level_config::graph_y + 256.0f});
        auto table = create_poker_table_at(Vector2{level_config::graph_x + 512.0f, level_config::graph_y + 256.0f});

        THEN("the gaps above, between and below the buttons are all equal"){
            for(auto owner : {gargoyle, table}){
                auto frame = panel_frame_of(owner);
                auto origin = panel_origin_of(owner);
                auto& buttons = elements_of(owner);
                std::vector<float> gaps;
                gaps.push_back(box_of_button(buttons[0]).y - origin.y);
                for(size_t index = 1; index < buttons.size(); ++index){
                    auto previous = box_of_button(buttons[index - 1]);
                    gaps.push_back(box_of_button(buttons[index]).y - (previous.y + previous.height));
                }
                auto last = box_of_button(buttons.back());
                gaps.push_back(origin.y + frame.height - (last.y + last.height));
                CAPTURE(owner);
                REQUIRE(gaps.size() == 4);
                for(auto gap : gaps){
                    REQUIRE(gap == Catch::Approx(gaps[0]));
                }
                REQUIRE(gaps[0] > 0.0f);
            }
        }
        THEN("every button is the configured size and centred horizontally in the panel"){
            for(auto owner : {gargoyle, table}){
                auto frame = panel_frame_of(owner);
                auto origin = panel_origin_of(owner);
                for(auto button : elements_of(owner)){
                    auto box = box_of_button(button);
                    REQUIRE(box.width == Catch::Approx(hud_config::decoration_hud_button_size));
                    REQUIRE(box.height == Catch::Approx(hud_config::decoration_hud_button_size));
                    REQUIRE(box.x + box.width / 2.0f == Catch::Approx(origin.x + frame.width / 2.0f));
                }
            }
        }
    }
}

SCENARIO("a cooking station keeps both its decoration panel and its recipe panel", "[hud][decoration]"){
    GIVEN("a stove"){
        testing::ecs_test_game game;
        auto stove = systems::entity_lifespan_system::get_instance().create_stove(
            Vector2{level_config::graph_x + 256.0f, level_config::graph_y + 256.0f});

        THEN("its hud has two panels"){
            REQUIRE(component_managers::hud_manager_.get_component(stove)->get_panels().size() == 2);
        }
        THEN("the decoration buttons come first, then the recipe buttons, then the two navigation buttons"){
            auto& elements = elements_of(stove);
            const auto decoration_end = static_cast<size_t>(hud_config::decoration_hud_button_count);
            const auto recipe_end = elements.size() - 2;
            for(size_t index = 0; index < elements.size(); ++index){
                auto action = component_managers::hud_clickable_manager_.get_component(elements[index])->get_action();
                CAPTURE(index);
                if(index < decoration_end){
                    REQUIRE(action != hud_config::click_actions::select_recipe);
                    REQUIRE(action != hud_config::click_actions::change_recipe);
                }
                else if(index < recipe_end){
                    REQUIRE(action == hud_config::click_actions::select_recipe);
                }
                else{
                    REQUIRE(action == hud_config::click_actions::change_recipe);
                }
            }
        }
    }
}

SCENARIO("clicking a decoration button is consumed and changes nothing yet", "[hud][decoration][click]"){
    GIVEN("a selected gargoyle and the cursor over each of its buttons"){
        testing::ecs_test_game game;
        auto& selection = systems::selection_system::get_instance();
        auto& controls = systems::control_input_system::get_instance();
        auto gargoyle = create_gargoyle_at(Vector2{level_config::graph_x + 256.0f, level_config::graph_y + 256.0f});
        auto cursor = game.create_cursor();
        selection.select(gargoyle);
        REQUIRE(component_managers::hud_manager_.get_component(gargoyle)->is_active());

        THEN("each click is consumed by the hud and the gargoyle stays selected"){
            for(auto button : elements_of(gargoyle)){
                if(component_managers::hud_clickable_manager_.get_component(button)->get_action() == hud_config::click_actions::store_item){ continue; }
                game.move_entity(cursor, centre_of(button));
                controls.simulate_input(game_config::input{MOUSE_BUTTON_LEFT, game_config::mouse_press}, cursor);
                CAPTURE(button);
                REQUIRE(selection.selected() == static_cast<int>(gargoyle));
                REQUIRE(component_managers::hud_manager_.get_component(gargoyle)->is_active());
            }
        }
        THEN("the hud follows the gargoyle when it moves"){
            auto before = centre_of(elements_of(gargoyle)[0]);
            const Vector2 shift{level_config::edge_weight * 3.0f, level_config::edge_weight * 2.0f};
            auto position = component_managers::entity_positional_manager_.get_component(gargoyle)->get_position();
            game.move_entity(gargoyle, Vector2Add(position, shift));
            REQUIRE(Vector2Equals(centre_of(elements_of(gargoyle)[0]), Vector2Add(before, shift)));
        }
    }
}

SCENARIO("a nine sprite can shrink its corners to fit a narrower frame", "[hud][nine]"){
    GIVEN("a frame as wide as two half-size corners"){
        testing::ecs_test_game game;
        const float half = 0.5f;
        auto frame = Rectangle{0.0f, 0.0f, 32.0f, base_height};
        auto shrunk = sprite::nine_sprite(frame, WHITE, half);
        auto full = sprite::nine_sprite(frame, WHITE);

        THEN("the corner scale is kept"){
            REQUIRE(shrunk.get_corner_scale() == Catch::Approx(half));
            REQUIRE(full.get_corner_scale() == Catch::Approx(1.0f));
        }
        THEN("the shrunk sprite has no negative centre scale"){
            REQUIRE(shrunk.get_scale().x >= 0.0f);
            REQUIRE(shrunk.get_scale().y >= 0.0f);
        }
        THEN("the full-corner sprite goes negative in that frame"){
            REQUIRE(full.get_scale().x < 0.0f);
        }
    }

    GIVEN("a decoration panel"){
        testing::ecs_test_game game;
        auto gargoyle = create_gargoyle_at(Vector2{level_config::graph_x + 256.0f, level_config::graph_y + 256.0f});

        THEN("it is 32 wide with half-size corners"){
            auto& base = component_managers::hud_manager_.get_component(gargoyle)->get_panels()[0].get_base();
            REQUIRE(base.get_frame().width == Catch::Approx(32.0f));
            REQUIRE(base.get_corner_scale() == Catch::Approx(hud_config::decoration_hud_corner_scale));
            REQUIRE(base.get_scale().x >= 0.0f);
        }
    }
}

SCENARIO("a decoration under the scale threshold keeps its size and gains the border", "[hud][inventory][layout]"){
    GIVEN("the test decoration, whose largest side is under the threshold"){
        auto size = items::item_encyclopedia::get_instance().definition_of(items::item_ref{entity_config::decoration_category, entity_config::decorations::test_decoration}).get_size();
        auto layout = items::inventory_layout_of(items::item_ref{entity_config::decoration_category, entity_config::decorations::test_decoration});

        THEN("it is drawn unscaled"){
            REQUIRE(layout.get_scale() == 1.0f);
            REQUIRE(layout.get_size().x == size.x);
            REQUIRE(layout.get_size().y == size.y);
        }
        THEN("its footprint is the size plus the border on each axis"){
            REQUIRE(layout.get_footprint().x == size.x + hud_config::inventory_item_border);
            REQUIRE(layout.get_footprint().y == size.y + hud_config::inventory_item_border);
        }
    }
}

SCENARIO("a decoration over the reference size is shrunk to the minimum scale", "[hud][inventory][layout]"){
    GIVEN("the poker table, whose largest side is at the reference size"){
        auto size = items::item_encyclopedia::get_instance().definition_of(items::item_ref{entity_config::decoration_category, entity_config::decorations::poker_table}).get_size();
        auto layout = items::inventory_layout_of(items::item_ref{entity_config::decoration_category, entity_config::decorations::poker_table});

        THEN("it is drawn at the minimum scale"){
            REQUIRE(layout.get_scale() == Catch::Approx(hud_config::inventory_scale_min));
            REQUIRE(layout.get_size().x == Catch::Approx(size.x * hud_config::inventory_scale_min));
        }
    }
}

SCENARIO("a decoration between the threshold and the reference is shrunk by less than the maximum", "[hud][inventory][layout]"){
    GIVEN("the pavlov, whose largest side sits between the threshold and the reference"){
        auto layout = items::inventory_layout_of(items::item_ref{entity_config::decoration_category, entity_config::decorations::pavlov});

        THEN("its scale is below the start of the curve and above the minimum"){
            REQUIRE(layout.get_scale() < hud_config::inventory_scale_max);
            REQUIRE(layout.get_scale() > hud_config::inventory_scale_min);
        }
    }
}

SCENARIO("inventory items fill the slot grid row by row and reuse freed slots", "[hud][inventory][placement]"){
    GIVEN("an empty inventory storage"){
        testing::ecs_test_game game;
        components::inventory_storage_component storage;
        const items::item_ref gargoyle{entity_config::decoration_category, entity_config::decorations::gargoyle};
        auto slot = hud_config::inventory_item_slot_dimensions;
        auto size = items::item_encyclopedia::get_instance().definition_of(gargoyle).get_size();
        auto scale = hud_config::inventory_item_fit / std::max(size.x, size.y);
        auto centred = Vector2{(slot.width - size.x * scale) * 0.5f, (slot.height - size.y * scale) * 0.5f};
        auto columns = static_cast<int>((hud_config::inventory_slots_column_end - hud_config::inventory_slots_column_start) / slot.width);
        auto rows = static_cast<int>((hud_config::inventory_slots_row_end - hud_config::inventory_slots_row_start) / slot.height);

        THEN("it starts empty with room for every slot"){
            REQUIRE(storage.size() == 0);
            REQUIRE(storage.can_place());
        }
        WHEN("two items are placed"){
            auto first = storage.place_at(gargoyle);
            storage.attach_button(10);
            auto second = storage.place_at(gargoyle);
            storage.attach_button(11);

            THEN("the first is centred in the top left slot and the second in the slot beside it"){
                REQUIRE(first.x == Catch::Approx(hud_config::inventory_slots_column_start + centred.x));
                REQUIRE(first.y == Catch::Approx(hud_config::inventory_slots_row_start + centred.y));
                REQUIRE(second.x == Catch::Approx(first.x + slot.width));
                REQUIRE(second.y == Catch::Approx(first.y));
                REQUIRE(storage.size() == 2);
            }
            AND_WHEN("the first item is taken"){
                REQUIRE(storage.take_item(10));

                THEN("the slot is freed and used again before any new slot"){
                    REQUIRE(storage.size() == 1);
                    auto reused = storage.place_at(gargoyle);
                    storage.attach_button(12);
                    REQUIRE(reused.x == Catch::Approx(first.x));
                    REQUIRE(reused.y == Catch::Approx(first.y));
                    auto next = storage.place_at(gargoyle);
                    REQUIRE(next.x == Catch::Approx(second.x + slot.width));
                }
            }
        }
        WHEN("a button that holds nothing is taken"){
            THEN("nothing is freed"){
                REQUIRE_FALSE(storage.take_item(99));
                REQUIRE_FALSE(storage.take_item(static_cast<size_t>(game_config::empty_entity)));
                auto first = storage.place_at(gargoyle);
                REQUIRE(first.x == Catch::Approx(hud_config::inventory_slots_column_start + centred.x));
            }
        }
        WHEN("a full row of items is placed"){
            Vector2 last_in_row{};
            for(int column = 0; column < columns; ++column){
                last_in_row = storage.place_at(gargoyle);
                storage.attach_button(static_cast<size_t>(column));
            }
            auto wrapped = storage.place_at(gargoyle);
            storage.attach_button(static_cast<size_t>(columns));

            THEN("the next item starts the second row at the first column"){
                REQUIRE(wrapped.x == Catch::Approx(hud_config::inventory_slots_column_start + centred.x));
                REQUIRE(wrapped.y == Catch::Approx(hud_config::inventory_slots_row_start + centred.y + slot.height));
                REQUIRE(last_in_row.x == Catch::Approx(hud_config::inventory_slots_column_start + centred.x + static_cast<float>(columns - 1) * slot.width));
            }
        }
        WHEN("every slot is filled"){
            for(int index = 0; index < rows * columns; ++index){
                REQUIRE(storage.can_place());
                storage.place_at(gargoyle);
                storage.attach_button(static_cast<size_t>(index));
            }

            THEN("the page is full until a slot is freed"){
                REQUIRE_FALSE(storage.can_place());
                REQUIRE(storage.size() == static_cast<size_t>(rows * columns));
                REQUIRE(storage.take_item(3));
                REQUIRE(storage.can_place());
            }
        }
    }
}
SCENARIO("a stored item's button is scaled to the slot fit and centred in its slot", "[hud][inventory][placement]"){
    GIVEN("an initialised inventory with the camera panned"){
        testing::ecs_test_game game;
        hud_systems::hud::get_instance();
        hud_systems::hud_spatial_system::get_instance();
        systems::rendering_system::get_instance().move_camera(Vector2{300.0f, 2000.0f});
        auto& inventory = systems::inventory_system::get_instance();
        auto& navigation = systems::menu_navigation_system::get_instance();
        inventory.init();
        auto decoration = static_cast<size_t>(GENERATE(range(0, static_cast<int>(entity_config::decorations_size))));
        inventory.on_stored_item(events::store_item{entity_config::decoration_category, decoration});
        auto head = navigation.pages_of(menus::menu_ids::inventory, entity_config::decoration_category)[0];
        auto origin = component_managers::entity_positional_manager_.get_component(head)->get_position();
        auto slot = hud_config::inventory_item_slot_dimensions;
        auto size = items::item_encyclopedia::get_instance().definition_of(
            items::item_ref{entity_config::decoration_category, decoration}).get_size();
        auto scale = hud_config::inventory_item_fit / std::max(size.x, size.y);
        std::optional<size_t> button;
        for(auto element : component_managers::hud_manager_.get_component(head)->get_elements()){
            auto* clickable = component_managers::hud_clickable_manager_.get_component(element);
            if(clickable != nullptr and clickable->get_action() == hud_config::click_actions::select_item){ button = element; }
        }
        REQUIRE(button.has_value());
        auto box = component_managers::hud_collision_manager_.get_component(*button)->get_hitbox_component().get_hitbox().get_box();

        THEN("the hitbox is the item scaled so its larger side is the slot fit"){
            REQUIRE(box.width == Catch::Approx(size.x * scale));
            REQUIRE(box.height == Catch::Approx(size.y * scale));
            REQUIRE(std::max(box.width, box.height) == Catch::Approx(hud_config::inventory_item_fit));
        }
        THEN("the hitbox is centred in the first slot"){
            REQUIRE(box.x + box.width * 0.5f == Catch::Approx(origin.x + hud_config::inventory_slots_column_start + slot.width * 0.5f));
            REQUIRE(box.y + box.height * 0.5f == Catch::Approx(origin.y + hud_config::inventory_slots_row_start + slot.height * 0.5f));
        }
    }
}

SCENARIO("an inventory page stays pinned to the view when the camera pans", "[hud][inventory][camera]"){
    GIVEN("an inventory page built at the current view with its buttons"){
        testing::ecs_test_game game;
        hud_systems::hud::get_instance();
        hud_systems::hud_spatial_system::get_instance();
        auto& rendering = systems::rendering_system::get_instance();
        auto root = hud_systems::hud_lifespan_system::get_instance().create_inventory_head();
        hud_systems::hud_lifespan_system::get_instance().create_inventory_tail(root);
        auto* root_position = component_managers::entity_positional_manager_.get_component(root);
        auto* hud = component_managers::hud_manager_.get_component(root);
        REQUIRE(root_position != nullptr);
        REQUIRE(hud != nullptr);
        REQUIRE(hud->get_elements().size() >= 1);
        auto button = hud->get_elements().front();
        auto* button_position = component_managers::hud_positional_manager_.get_component(button);
        REQUIRE(button_position != nullptr);

        WHEN("the camera pans"){
            auto target_before = rendering.get_camera().target;
            auto root_before = root_position->get_position();
            auto button_before = button_position->get_position();
            rendering.move_camera(Vector2{40.0f, 30.0f});
            auto target_after = rendering.get_camera().target;
            REQUIRE((target_after.x != target_before.x or target_after.y != target_before.y));

            THEN("the page is still at the same place on screen"){
                auto anchor = GetScreenToWorld2D(hud_config::inventory_page_anchor, rendering.get_camera());
                REQUIRE(root_position->get_position().x == Catch::Approx(anchor.x));
                REQUIRE(root_position->get_position().y == Catch::Approx(anchor.y));
            }
            THEN("its buttons move by the same amount as the page"){
                auto root_delta = Vector2Subtract(root_position->get_position(), root_before);
                auto button_delta = Vector2Subtract(button_position->get_position(), button_before);
                REQUIRE(button_delta.x == Catch::Approx(root_delta.x));
                REQUIRE(button_delta.y == Catch::Approx(root_delta.y));
            }
        }
    }
}

namespace {
    Rectangle offset_box(Vector2 origin, float x, float y, float width, float height){
        return Rectangle{origin.x + x, origin.y + y, width, height};
    }

    void register_hud_box_sized(size_t hud_id, Rectangle box){
        std::vector<hitbox::hitbox> hitboxes{hitbox::hitbox(box)};
        component_helpers::register_hud_collision_component(hud_id,
            component_builders::build_hud_collision_component(
                component_builders::build_hud_hitbox_component(hitboxes, 0)));
        component_helpers::add_hud_hoverable_component(hud_id, hud_config::button_hover_scale);
    }

    size_t create_boxed_element_sized(size_t owner, Rectangle box){
        return hud_systems::hud_lifespan_system::get_instance().create_element(owner,
            [box](size_t id){ register_hud_box_sized(id, box); });
    }

    void activate(size_t owner){
        component_managers::hud_manager_.get_component(owner)->set_active(true);
    }
}

SCENARIO("check_collisions_with resolves the biggest overlap among several hud boxes", "[hud][spatial]"){
    const Vector2 origin{level_config::graph_x + 100.0f, level_config::graph_y + 100.0f};
    // the query box every GIVEN below collides a cursor-sized rectangle against
    const Rectangle cursor_box{origin.x, origin.y, 60.0f, 60.0f};
    const auto no_id = static_cast<size_t>(game_config::empty_entity);

    GIVEN("no hud elements are tracked"){
        testing::ecs_test_game game;
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();

        THEN("nothing is returned"){
            REQUIRE(hud_spatial.check_collisions_with(no_id, cursor_box) == game_config::empty_entity);
        }
    }

    GIVEN("one active hud box"){
        testing::ecs_test_game game;
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        auto owner = create_hud_owner();
        activate(owner);

        WHEN("it overlaps the query box"){
            auto element = create_boxed_element_sized(owner, offset_box(origin, 40.0f, 40.0f, 60.0f, 60.0f));

            THEN("it comes back without needing to compare anything"){
                REQUIRE(hud_spatial.check_collisions_with(no_id, cursor_box) == static_cast<int>(element));
            }
        }
        WHEN("it sits outside the query box"){
            create_boxed_element_sized(owner, offset_box(origin, 200.0f, 200.0f, 60.0f, 60.0f));

            THEN("nothing is returned"){
                REQUIRE(hud_spatial.check_collisions_with(no_id, cursor_box) == game_config::empty_entity);
            }
        }
    }

    GIVEN("two active hud boxes overlapping the query box by different amounts"){
        testing::ecs_test_game game;
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        auto owner = create_hud_owner();
        activate(owner);
        // big: intersection with cursor_box is [origin, origin+40] on both axes -> 40 * 40 = 1600
        const Rectangle big{offset_box(origin, -20.0f, -20.0f, 60.0f, 60.0f)};
        // small: intersection with cursor_box is 10 wide by 10 tall -> 100
        const Rectangle small{offset_box(origin, 50.0f, 50.0f, 60.0f, 60.0f)};

        WHEN("the bigger overlap is tracked first"){
            auto big_id = create_boxed_element_sized(owner, big);
            create_boxed_element_sized(owner, small);

            THEN("the bigger overlap wins"){
                REQUIRE(hud_spatial.check_collisions_with(no_id, cursor_box) == static_cast<int>(big_id));
            }
        }
        WHEN("the smaller overlap is tracked first"){
            create_boxed_element_sized(owner, small);
            auto big_id = create_boxed_element_sized(owner, big);

            THEN("the bigger overlap still wins, so the result isn't just tracking order"){
                REQUIRE(hud_spatial.check_collisions_with(no_id, cursor_box) == static_cast<int>(big_id));
            }
        }
    }

    GIVEN("two active hud boxes with equal overlap area but different proportions"){
        testing::ecs_test_game game;
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        auto owner = create_hud_owner();
        activate(owner);
        // square overlap: 20 * 20 = 400
        auto square_id = create_boxed_element_sized(owner, offset_box(origin, 40.0f, 40.0f, 60.0f, 60.0f));
        // oblong overlap: 40 * 10 = 400, same area, nothing like the same shape
        auto oblong_id = create_boxed_element_sized(owner, offset_box(origin, 20.0f, 50.0f, 50.0f, 10.0f));

        THEN("one of the two tied boxes is returned, not neither"){
            auto result = hud_spatial.check_collisions_with(no_id, cursor_box);
            REQUIRE((result == static_cast<int>(square_id) or result == static_cast<int>(oblong_id)));
        }
    }

    GIVEN("a bigger overlap that belongs to an inactive hud, alongside a smaller overlap that is active"){
        testing::ecs_test_game game;
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        auto inactive_owner = create_hud_owner();
        auto active_owner = create_hud_owner();
        activate(active_owner);
        // bigger overlap (1600) but its owner's hud was never activated
        create_boxed_element_sized(inactive_owner, offset_box(origin, -20.0f, -20.0f, 60.0f, 60.0f));
        // smaller overlap (100) on the active owner
        auto active_element = create_boxed_element_sized(active_owner, offset_box(origin, 50.0f, 50.0f, 60.0f, 60.0f));

        THEN("the inactive box is filtered out before the areas are even compared"){
            REQUIRE(hud_spatial.check_collisions_with(no_id, cursor_box) == static_cast<int>(active_element));
        }
    }

    GIVEN("a box that merely touches the query box's edge"){
        testing::ecs_test_game game;
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        auto owner = create_hud_owner();
        activate(owner);
        // left edge sits exactly on cursor_box's right edge - sharing an edge, not an interior
        create_boxed_element_sized(owner, offset_box(origin, 60.0f, 0.0f, 40.0f, 40.0f));

        THEN("it does not count as an overlap"){
            REQUIRE(hud_spatial.check_collisions_with(no_id, cursor_box) == game_config::empty_entity);
        }
    }

    GIVEN("a box that overlaps the query box by a single-unit sliver"){
        testing::ecs_test_game game;
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        auto owner = create_hud_owner();
        activate(owner);
        // one unit inside cursor_box's right edge -> 1 * 40 = 40, small but strictly positive
        auto sliver = create_boxed_element_sized(owner, offset_box(origin, 59.0f, 0.0f, 40.0f, 40.0f));

        THEN("the sliver still counts as the overlap"){
            REQUIRE(hud_spatial.check_collisions_with(no_id, cursor_box) == static_cast<int>(sliver));
        }
    }

    GIVEN("a box that fully contains the query box, alongside one that only partially overlaps it"){
        testing::ecs_test_game game;
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        auto owner = create_hud_owner();
        activate(owner);
        // contains cursor_box entirely, so the intersection is the whole 60 * 60 query box
        auto container = create_boxed_element_sized(owner, offset_box(origin, -10.0f, -10.0f, 80.0f, 80.0f));
        // partial overlap of only 100
        create_boxed_element_sized(owner, offset_box(origin, 50.0f, 50.0f, 60.0f, 60.0f));

        THEN("containment beats a partial overlap"){
            REQUIRE(hud_spatial.check_collisions_with(no_id, cursor_box) == static_cast<int>(container));
        }
    }
}

SCENARIO("a full inventory page spills onto a second page that can be reached", "[hud][inventory][pages]"){
    GIVEN("an inventory head page filled with decorations while the camera is panned"){
        testing::ecs_test_game game;
        hud_systems::hud::get_instance();
        auto& hud_spatial = hud_systems::hud_spatial_system::get_instance();
        auto& rendering = systems::rendering_system::get_instance();
        auto& inventory = systems::inventory_system::get_instance();
        auto& navigation = systems::menu_navigation_system::get_instance();
        const auto stale_pages = navigation.pages_of(menus::menu_ids::inventory).size();
        inventory.init();
        rendering.move_camera(Vector2{300.0f, 2000.0f});
        const auto gargoyle = entity_config::decorations::gargoyle;
        size_t stored = 0;
        while(stored < 200 and navigation.pages_of(menus::menu_ids::inventory).size() < stale_pages + 2){
            inventory.on_stored_item(events::store_item{entity_config::decoration_category, gargoyle});
            ++stored;
        }
        auto pages = navigation.pages_of(menus::menu_ids::inventory);
        REQUIRE(pages.size() == stale_pages + 2);
        auto head = pages[stale_pages];
        auto tail = pages[stale_pages + 1];
        auto frame = hud_config::inventory_page_frame;
        auto* head_position = component_managers::entity_positional_manager_.get_component(head);
        auto* tail_position = component_managers::entity_positional_manager_.get_component(tail);
        REQUIRE(head_position != nullptr);
        REQUIRE(tail_position != nullptr);
        WARN("stored before spill: " << stored);

        THEN("clicking the next arrow on the open inventory activates the second page"){
            if(stale_pages != 0){ SUCCEED("navigation singleton carries pages from an earlier scenario"); return; }
            navigation.on_key_press(events::key_press{game_config::key_press_actions::inventory_open});
            auto* head_hud = component_managers::hud_manager_.get_component(head);
            auto* tail_hud = component_managers::hud_manager_.get_component(tail);
            REQUIRE(head_hud != nullptr);
            REQUIRE(tail_hud != nullptr);
            REQUIRE(head_hud->is_active());
            REQUIRE_FALSE(tail_hud->is_active());
            int next_button = -1;
            for(auto element : head_hud->get_elements()){
                auto* clickable = component_managers::hud_clickable_manager_.get_component(element);
                if(clickable != nullptr and clickable->get_action() == hud_config::click_actions::change_page){
                    next_button = static_cast<int>(element);
                }
            }
            REQUIRE(next_button != -1);
            auto box = component_managers::hud_collision_manager_.get_component(static_cast<size_t>(next_button))
                ->get_hitbox_component().get_hitbox().get_box();
            auto centre = Vector2{box.x + box.width * 0.5f, box.y + box.height * 0.5f};
            REQUIRE(hud_systems::click_system::get_instance().click(centre));
            REQUIRE_FALSE(head_hud->is_active());
            REQUIRE(tail_hud->is_active());
        }
        THEN("the head page has a next button sitting inside its frame"){
            auto* hud = component_managers::hud_manager_.get_component(head);
            REQUIRE(hud != nullptr);
            int next_button = -1;
            for(auto element : hud->get_elements()){
                auto* clickable = component_managers::hud_clickable_manager_.get_component(element);
                if(clickable == nullptr or clickable->get_action() != hud_config::click_actions::change_page){ continue; }
                auto* turn = std::get_if<components::page_turn>(&clickable->get_payload());
                if(turn != nullptr and turn->get_direction() > 0){ next_button = static_cast<int>(element); }
            }
            REQUIRE(next_button != -1);
            auto* button_position = component_managers::hud_positional_manager_.get_component(static_cast<size_t>(next_button));
            auto* button_collision = component_managers::hud_collision_manager_.get_component(static_cast<size_t>(next_button));
            REQUIRE(button_position != nullptr);
            REQUIRE(button_collision != nullptr);
            auto box = button_collision->get_hitbox_component().get_hitbox().get_box();
            WARN("head origin " << head_position->get_position().x << ", " << head_position->get_position().y
                << " next button " << button_position->get_position().x << ", " << button_position->get_position().y
                << " hitbox " << box.x << ", " << box.y << ", " << box.width << ", " << box.height);
            REQUIRE(box.x >= head_position->get_position().x);
            REQUIRE(box.y >= head_position->get_position().y);
            REQUIRE(box.x + box.width <= head_position->get_position().x + frame.width);
            REQUIRE(box.y + box.height <= head_position->get_position().y + frame.height);
            REQUIRE(hud_spatial.is_tracked(static_cast<size_t>(next_button)));
            component_managers::hud_manager_.get_component(head)->set_active(true);
            auto centre = Vector2{box.x + box.width * 0.5f, box.y + box.height * 0.5f};
            REQUIRE(hud_spatial.check_collision_with(centre) == next_button);
        }
        THEN("the spilled item button sits inside the second page frame"){
            auto* hud = component_managers::hud_manager_.get_component(tail);
            REQUIRE(hud != nullptr);
            bool found_item = false;
            for(auto element : hud->get_elements()){
                auto* clickable = component_managers::hud_clickable_manager_.get_component(element);
                if(clickable == nullptr or clickable->get_action() != hud_config::click_actions::select_item){ continue; }
                found_item = true;
                auto* collision = component_managers::hud_collision_manager_.get_component(element);
                REQUIRE(collision != nullptr);
                auto box = collision->get_hitbox_component().get_hitbox().get_box();
                WARN("tail origin " << tail_position->get_position().x << ", " << tail_position->get_position().y
                    << " item hitbox " << box.x << ", " << box.y << ", " << box.width << ", " << box.height);
                REQUIRE(box.x >= tail_position->get_position().x);
                REQUIRE(box.y >= tail_position->get_position().y);
                REQUIRE(box.x + box.width <= tail_position->get_position().x + frame.width);
                REQUIRE(box.y + box.height <= tail_position->get_position().y + frame.height);
            }
            REQUIRE(found_item);
        }
    }
}
