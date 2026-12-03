#include "component_helpers.hpp"
#include "hitbox.h"
#include "hud_element_builders.hpp"
#include "items.h"
#include <algorithm>
#include "sprite.h"

// TODO ADD PARAM FOR SCALE
void button_builders::build_button(size_t id, Vector2 position, sprite::sprite& sprite, hitbox::hitbox& hitbox,
    size_t action, components::click_payload payload, Vector2 scale, Vector2 offset){
    component_helpers::add_hud_positional_component(id, position);

    std::vector<sprite::sprite> sprites{sprite};
    std::vector<components::renderable_component::sprite_part> bodys{component_builders::build_hud_body(sprites, 0, scale, offset)};
    component_helpers::add_hud_renderable_component(id, bodys);

    std::vector<hitbox::hitbox> hitboxes{hitbox};
    component_helpers::add_hud_collision_component(id,
        component_builders::build_hud_hitbox_component(hitboxes, 0));

    component_helpers::add_hud_clickable_component(id, action, payload);
    component_helpers::add_hud_hoverable_component(id, hud_config::button_hover_scale);
}
void button_builders::build_recipe_button(size_t id, Vector2 position, size_t recipe, sprite::sprite& sprite){
    auto hitbox = hitbox::hitbox(Rectangle{position.x, position.y,
        hud_config::recipe_icon_width, hud_config::recipe_icon_height});
    build_button(id, position, sprite, hitbox, hud_config::click_actions::select_recipe,
        components::recipe_choice{recipe});
}
void button_builders::build_recipe_button(size_t food, size_t id, Vector2 position, size_t recipe){
    switch(food){
        case entity_config::foods::lasagna: build_lasagna_button(id, position, recipe); return;
        case entity_config::foods::bone_biscuits: build_bone_biscuits_button(id, position, recipe); return;
        case entity_config::foods::espresso: build_espresso_button(id, position, recipe); return;
        case entity_config::foods::pup_cup: build_pup_cup_button(id, position, recipe); return;
        case entity_config::foods::cutlets: build_cutlets_button(id, position, recipe); return;
        case entity_config::foods::boiled_chicken: build_boiled_chicken_button(id, position, recipe); return;
        case entity_config::foods::risotto: build_risotto_button(id, position, recipe); return;
        case entity_config::foods::carbonara: build_carbonara_button(id, position, recipe); return;
        case entity_config::foods::bird: build_bird_button(id, position, recipe); return;
        case entity_config::foods::sausage_on_a_stick: build_sausage_on_a_stick_button(id, position, recipe); return;
        case entity_config::foods::pork_knuckles: build_pork_knuckles_button(id, position, recipe); return;
        case entity_config::foods::lemongrass: build_lemongrass_button(id, position, recipe); return;
        case entity_config::foods::mutton: build_mutton_button(id, position, recipe); return;
        case entity_config::foods::muttoff: build_muttoff_button(id, position, recipe); return;
        case entity_config::foods::prozac: build_prozac_button(id, position, recipe); return;
        case entity_config::foods::charpoocherie_board: build_charpoocherie_board_button(id, position, recipe); return;
        case entity_config::foods::cheddar: build_cheddar_button(id, position, recipe); return;
        case entity_config::foods::parmigiano: build_parmigiano_button(id, position, recipe); return;
        case entity_config::foods::shishamo: build_shishamo_button(id, position, recipe); return;
        case entity_config::foods::rabbit_foot: build_rabbit_foot_button(id, position, recipe); return;
        case entity_config::foods::brisket_leftovers: build_brisket_leftovers_button(id, position, recipe); return;
        case entity_config::foods::steak_leftovers: build_steak_leftovers_button(id, position, recipe); return;
        case entity_config::foods::escargot: build_escargot_button(id, position, recipe); return;
        default: return;
    }
}
void button_builders::build_lasagna_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_lasagna_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_bone_biscuits_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_espresso_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_espresso_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_pup_cup_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_cutlets_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_cutlets_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_mutton_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_mutton_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_muttoff_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_muttoff_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_prozac_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_prozac_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_escargot_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_escargot_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_boiled_chicken_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_risotto_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_carbonara_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_bird_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_sausage_on_a_stick_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_pork_knuckles_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_lemongrass_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_charpoocherie_board_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_cheddar_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_parmigiano_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_shishamo_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_rabbit_foot_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_brisket_leftovers_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
}
void button_builders::build_steak_leftovers_button(size_t id, Vector2 position, size_t recipe){
    auto sprite = sprite_builders::build_food_sprite();
    build_recipe_button(id, position, recipe, sprite);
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
}
void button_builders::build_to_storage_decoration_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_to_storage_decoration_button_sprite();
    build_decoration_button(id, position, sprite, hud_config::click_actions::store_item);
}
void button_builders::build_inventory_item_button(size_t id, Vector2 position, size_t packed_item){
    auto ref = items::item_ref::unpack(packed_item);
    auto size = items::item_encyclopedia::get_instance().definition_of(ref).get_size();
    auto scale = hud_config::inventory_item_fit / std::max(size.x, size.y);
    auto sprite = sprite_builders::build_item_sprite(ref.get_category(), ref.get_id());
    auto hitbox = hitbox::hitbox(Rectangle{position.x, position.y, size.x * scale, size.y * scale});
    build_button(id, position, sprite, hitbox, hud_config::click_actions::select_item,
        components::item_choice{ref}, Vector2{scale, scale});
}
void button_builders::build_inventory_category_button(size_t id, Vector2 position, size_t category){
    auto sprite = sprite_builders::build_to_storage_decoration_button_sprite();
    auto hitbox = hitbox::hitbox(Rectangle{position.x, position.y,
        hud_config::inventory_category_button_size, hud_config::inventory_category_button_size});
    build_button(id, position, sprite, hitbox, hud_config::click_actions::change_category,
        components::category_choice{category});
}
void button_builders::build_page_navigation_button(size_t id, Vector2 position, int direction){
    auto sprite = sprite_builders::build_to_storage_decoration_button_sprite();
    
    auto hitbox = hitbox::hitbox(Rectangle{position.x, position.y,
        hud_config::page_nav_button_size, hud_config::page_nav_button_size});
        build_button(id, position, sprite, hitbox, hud_config::click_actions::change_page,
            components::page_turn{direction});
        }
void button_builders::build_next_page_navigation_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_next_page_button_sprite();
    
    auto hitbox = hitbox::hitbox(Rectangle{position.x, position.y,
        hud_config::page_nav_button_size, hud_config::page_nav_button_size});
        build_button(id, position, sprite, hitbox, hud_config::click_actions::change_page,
            components::page_turn{1});
}
void button_builders::build_previous_page_navigation_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_previous_page_button_sprite();
    
    auto hitbox = hitbox::hitbox(Rectangle{position.x, position.y,
        hud_config::page_nav_button_size, hud_config::page_nav_button_size});
        build_button(id, position, sprite, hitbox, hud_config::click_actions::change_page,
            components::page_turn{-1});
}

