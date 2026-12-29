#include "component_helpers.hpp"
#include "factories.hpp"
#include "hitbox.h"
#include "hud_element_builders.hpp"
#include "items.h"
#include <algorithm>
#include "sprite.h"

void button_builders::build_button(size_t id, Vector2 position, sprite::sprite& sprite, hitbox::hitbox& hitbox,
    size_t action, type_config::click_payload payload, Vector2 scale, Vector2 offset){
    component_helpers::add_hud_positional_component(id, position);

    std::vector<sprite::sprite> sprites{sprite};
    std::vector<components::renderable_component::sprite_part> bodies{component_builders::build_hud_body(sprites, 0, scale, offset)};
    component_helpers::add_hud_renderable_component(id, bodies);

    std::vector<hitbox::hitbox> hitboxes{hitbox};
    component_helpers::add_hud_collision_component(id,
        component_builders::build_hud_hitbox_component(hitboxes, 0));

    component_helpers::add_hud_clickable_component(id, action, payload);
    component_helpers::add_hud_hoverable_component(id, hud_config::button_hover_scale);
    component_helpers::add_hud_hidden_component(id);
}
void button_builders::build_decoration_button(size_t id, Vector2 position, sprite::sprite& sprite, size_t action){
    auto hitbox = hitbox::hitbox(Rectangle{position.x, position.y,
        hud_config::decoration_hud_button_size, hud_config::decoration_hud_button_size});
    build_button(id, position, sprite, hitbox, action);
}
void button_builders::build_move_decoration_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_move_decoration_button_sprite();
    build_decoration_button(id, position, sprite, hud_config::click_actions::move_decoration);
}
void button_builders::build_sell_decoration_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_sell_decoration_button_sprite();
    build_decoration_button(id, position, sprite, hud_config::click_actions::sell_decoration);
    component_helpers::add_hud_state_machine_component(id,
        state_machine_builders::build_button_state_machine(hud_config::click_actions::sell_decoration));
}
void button_builders::build_to_storage_decoration_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_to_storage_decoration_button_sprite();
    build_decoration_button(id, position, sprite, hud_config::click_actions::store_item);
    component_helpers::add_hud_state_machine_component(id,
        state_machine_builders::build_button_state_machine(hud_config::click_actions::store_item));
}
void button_builders::build_inventory_item_button(size_t id, Vector2 position, size_t packed_item){
    auto ref = items::item_ref::unpack(packed_item);
    auto size = items::item_encyclopedia::get_instance().definition_of(ref).get_size();
    auto scale = hud_config::inventory_item_fit / std::max(size.x, size.y);
    auto sprite = sprite_builders::build_item_sprite(ref.get_category(), ref.get_id());
    auto hitbox = hitbox::hitbox(Rectangle{position.x, position.y, size.x * scale, size.y * scale});
    build_button(id, position, sprite, hitbox, hud_config::click_actions::select_item,
        type_config::item_choice{ref}, Vector2{scale, scale});
}
void button_builders::build_inventory_category_button(size_t id, Vector2 position, size_t category){
    auto sprite = sprite_builders::build_to_storage_decoration_button_sprite();
    auto hitbox = hitbox::hitbox(Rectangle{position.x, position.y,
        hud_config::inventory_category_button_size, hud_config::inventory_category_button_size});
    build_button(id, position, sprite, hitbox, hud_config::click_actions::change_category,
        type_config::category_choice{category});
}
void button_builders::build_page_navigation_button(size_t id, Vector2 position, sprite::sprite& sprite, int direction){
    auto hitbox = hitbox::hitbox(Rectangle{position.x, position.y,
        hud_config::page_nav_button_size, hud_config::page_nav_button_size});
    build_button(id, position, sprite, hitbox, hud_config::click_actions::change_page,
        type_config::page_turn{direction},
        Vector2{hud_config::page_nav_button_scale, hud_config::page_nav_button_scale});
}
void button_builders::build_next_page_navigation_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_next_page_button_sprite();
    build_page_navigation_button(id, position, sprite, 1);
}
void button_builders::build_previous_page_navigation_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_previous_page_button_sprite();
    build_page_navigation_button(id, position, sprite, -1);
}
void button_builders::build_recipe_navigation_button(size_t id, Vector2 position, sprite::sprite& sprite, int direction){
    auto hitbox = hitbox::hitbox(Rectangle{position.x, position.y,
        hud_config::recipe_nav_button_size, hud_config::recipe_nav_button_size});
    build_button(id, position, sprite, hitbox, hud_config::click_actions::change_recipe,
        type_config::page_turn{direction},
        Vector2{hud_config::recipe_nav_button_scale, hud_config::recipe_nav_button_scale});
}
void button_builders::build_previous_recipe_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_previous_page_button_sprite();
    build_recipe_navigation_button(id, position, sprite, -1);
}
void button_builders::build_next_recipe_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_next_page_button_sprite();
    build_recipe_navigation_button(id, position, sprite, 1);
}