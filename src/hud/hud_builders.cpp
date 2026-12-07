#include "hud_element_builders.hpp"
#include "hud_layout.hpp"
#include "system.h"

void hud_builders::build_decoration_hud(size_t owner){
    auto* selectable = component_managers::entity_selectable_manager_.get_component(owner);
    auto* collision = component_managers::entity_collision_manager_.get_component(owner);
    if(component_managers::hud_manager_.get_component(owner) == nullptr
        or selectable == nullptr or collision == nullptr){ return; }
    if(selectable->get_kind() != entity_config::selectable_kinds::decoration_kind
        and selectable->get_kind() != entity_config::selectable_kinds::station_kind){ return; }

    using button_builder = void (*)(size_t, Vector2);
    const std::array<button_builder, hud_config::decoration_hud_button_count> builders{
        &button_builders::build_move_decoration_button,
        &button_builders::build_sell_decoration_button,
        &button_builders::build_to_storage_decoration_button};
    auto panel = hud_layout::decoration_panel(collision->get_hitbox_component().get_hitbox().get_box());
    for(size_t index = 0; index < builders.size(); ++index){
        auto position = hud_layout::decoration_button_position(panel, index);
        auto builder = builders[index];
        hud_systems::hud_lifespan_system::get_instance().create_element(owner,
            [builder, position](size_t id){ builder(id, position); });
    }
}
void hud_builders::build_cooking_station_hud(size_t owner, const std::vector<size_t>& foods){
    auto* recipes = component_managers::entity_recipes_manager_.get_component(owner);
    auto* position = component_managers::entity_positional_manager_.get_component(owner);
    if(recipes == nullptr or position == nullptr){ return; }
    auto origin = Vector2Add(position->get_position(), hud_config::cook_station_hud_offset);
    auto panel = hud_config::cook_station_hud_sprite;
    auto navigation_size = hud_config::recipe_nav_button_size;
    auto& lifespan = hud_systems::hud_lifespan_system::get_instance();

    Vector2 recipe_position{origin.x + (panel.width - hud_config::recipe_icon_width) / 2.0f,
        origin.y + (panel.height - hud_config::recipe_icon_height) / 2.0f};
    for(auto food : foods){
        auto* recipe = recipes->find_recipe(food);
        auto button = lifespan.request_button(owner, hud_config::button_kinds::recipe_button, recipe_position, food);
        if(recipe == nullptr or not button){ continue; }
        recipe->set_button(*button);
        if(recipe != &recipes->get_selected_recipe()){
            component_managers::hud_hidden_manager_.get_component(*button)->hide();
        }
    }
    auto navigation_y = origin.y + (panel.height - navigation_size) / 2.0f;
    lifespan.request_button(owner, hud_config::button_kinds::previous_recipe_button,
        Vector2{origin.x + 4, navigation_y});
    lifespan.request_button(owner, hud_config::button_kinds::next_recipe_button,
        Vector2{origin.x + panel.width - navigation_size - 4, navigation_y});
}
void hud_builders::build_stove_hud(size_t owner){
    build_cooking_station_hud(owner, hud_config::stove_hud_foods);
}
void hud_builders::build_oven_hud(size_t owner){
    build_cooking_station_hud(owner, hud_config::oven_hud_foods);
}
void hud_builders::build_espresso_station_hud(size_t owner){
    build_cooking_station_hud(owner, hud_config::espresso_station_hud_foods);
}
void hud_builders::build_mini_fridge_hud(size_t owner){
    build_cooking_station_hud(owner, hud_config::mini_fridge_hud_foods);
}
void hud_builders::build_bush_hud(size_t owner){
    build_cooking_station_hud(owner, hud_config::bush_hud_foods);
}
void hud_builders::build_chopping_board_hud(size_t owner){
    build_cooking_station_hud(owner, hud_config::chopping_board_hud_foods);
}
void hud_builders::build_station_hud(size_t station, size_t owner){
    switch(station){
        case entity_config::stations::stove: build_stove_hud(owner); return;
        case entity_config::stations::oven: build_oven_hud(owner); return;
        case entity_config::stations::espresso_station: build_espresso_station_hud(owner); return;
        case entity_config::stations::mini_fridge: build_mini_fridge_hud(owner); return;
        case entity_config::stations::bush: build_bush_hud(owner); return;
        case entity_config::stations::chopping_board: build_chopping_board_hud(owner); return;
        default: return;
    }
}
