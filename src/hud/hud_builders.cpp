#include "component_managers.hpp"
#include "config/entity_config.h"
#include "hud_element_builders.hpp"
#include "hud_layout.hpp"
#include "hud_systems/hud_systems.hpp"
#include "system.h"
#include <raylib.h>
#include <raymath.h>
#include <string>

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
void hud_builders::build_cooking_station_hud(size_t station_id){
    auto recipes_cmp = component_managers::entity_recipes_manager_.get_component(station_id);
    auto* position_cmp = component_managers::entity_positional_manager_.get_component(station_id);
    if(not recipes_cmp or not position_cmp){ return; }
    auto origin = Vector2Add(position_cmp->get_position(), hud_config::cook_station_hud_offset);
    auto panel = hud_config::cook_station_hud_sprite;
    auto navigation_size = hud_config::recipe_nav_button_size;
    auto& lifespan = hud_systems::hud_lifespan_system::get_instance();

    Vector2 recipe_position{origin.x + (panel.width - hud_config::recipe_icon_width) / 2.0f,
        origin.y + (panel.height - hud_config::recipe_icon_height) / 2.0f};
    if(not recipes_cmp->get_recipes().empty()){
        lifespan.create_recipe_icon(station_id, recipe_position, recipes_cmp);
    }
    auto navigation_y = origin.y + (panel.height - navigation_size) / 2.0f;
    lifespan.request_button(station_id, hud_config::button_kinds::previous_recipe_button,
        Vector2{origin.x + 4, navigation_y});
    lifespan.request_button(station_id, hud_config::button_kinds::next_recipe_button,
        Vector2{origin.x + panel.width - navigation_size - 4, navigation_y});
}

void hud_builders::build_counter_hud(size_t counter_id){
    // get the storage cmp 
    auto storage_cmp = component_managers::entity_food_storage_manager_.get_component(counter_id);
    if(not storage_cmp) {return;}
    auto num_items = storage_cmp->total();
    auto item_position = storage_cmp->get_item_position();
    // food dimensions - font size, // TODO add this to a config 
    auto font_size = 12;
    auto spacing = 0;
    auto text_offset = Vector2{entity_config::food_attributes[entity_config::attributes::frame_width] - font_size, entity_config::food_attributes[entity_config::attributes::frame_height] - font_size};
    auto text_position = Vector2Add(item_position, text_offset);
    // get the text and the position from the storage cmp
    // get the font, size, spacing and colour from the config
    // and create using the lifespan system
    hud_systems::hud_lifespan_system::get_instance().create_text(counter_id, text_position, num_items == 0 ? "" : std::to_string(num_items), GetFontDefault(), font_size, spacing, WHITE);
}