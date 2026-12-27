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
void button_builders::build_recipe_button(size_t id, Vector2 position, size_t food, sprite::sprite& sprite){
    auto icon_scale = hud_config::recipe_icon_width / sprite.get_animation().get_frame().width;
    auto hitbox = hitbox::hitbox(Rectangle{position.x, position.y,
        hud_config::recipe_icon_width, hud_config::recipe_icon_height});
    build_button(id, position, sprite, hitbox, hud_config::click_actions::select_recipe,
        type_config::recipe_choice{food}, Vector2{icon_scale, icon_scale});
}
void button_builders::build_recipe_button(size_t food, size_t id, Vector2 position){
    switch(food){
        case entity_config::foods::lasagna: build_lasagna_button(id, position); return;
        case entity_config::foods::bone_biscuits: build_bone_biscuits_button(id, position); return;
        case entity_config::foods::espresso: build_espresso_button(id, position); return;
        case entity_config::foods::pup_cup: build_pup_cup_button(id, position); return;
        case entity_config::foods::cutlets: build_cutlets_button(id, position); return;
        case entity_config::foods::boiled_chicken: build_boiled_chicken_button(id, position); return;
        case entity_config::foods::risotto: build_risotto_button(id, position); return;
        case entity_config::foods::carbonara: build_carbonara_button(id, position); return;
        case entity_config::foods::bird: build_bird_button(id, position); return;
        case entity_config::foods::sausage_on_a_stick: build_sausage_on_a_stick_button(id, position); return;
        case entity_config::foods::pork_knuckles: build_pork_knuckles_button(id, position); return;
        case entity_config::foods::lemongrass: build_lemongrass_button(id, position); return;
        case entity_config::foods::mutton: build_mutton_button(id, position); return;
        case entity_config::foods::muttoff: build_muttoff_button(id, position); return;
        case entity_config::foods::prozac: build_prozac_button(id, position); return;
        case entity_config::foods::charpoocherie_board: build_charpoocherie_board_button(id, position); return;
        case entity_config::foods::cheddar: build_cheddar_button(id, position); return;
        case entity_config::foods::parmigiano: build_parmigiano_button(id, position); return;
        case entity_config::foods::shishamo: build_shishamo_button(id, position); return;
        case entity_config::foods::rabbit_foot: build_rabbit_foot_button(id, position); return;
        case entity_config::foods::brisket_leftovers: build_brisket_leftovers_button(id, position); return;
        case entity_config::foods::steak_leftovers: build_steak_leftovers_button(id, position); return;
        case entity_config::foods::escargot: build_escargot_button(id, position); return;
        case entity_config::foods::tiger_pie: build_tiger_pie_button(id, position); return;
        case entity_config::foods::sandvich: build_sandvich_button(id, position); return;
        default: return;
    }
}
void button_builders::build_lasagna_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_lasagna_sprite();
    build_recipe_button(id, position, entity_config::foods::lasagna, sprite);
}
void button_builders::build_bone_biscuits_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::bone_biscuits);
    build_recipe_button(id, position, entity_config::foods::bone_biscuits, sprite);
}
void button_builders::build_espresso_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_espresso_sprite();
    build_recipe_button(id, position, entity_config::foods::espresso, sprite);
}
void button_builders::build_pup_cup_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::pup_cup);
    build_recipe_button(id, position, entity_config::foods::pup_cup, sprite);
}
void button_builders::build_cutlets_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_cutlets_sprite();
    build_recipe_button(id, position, entity_config::foods::cutlets, sprite);
}
void button_builders::build_mutton_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_mutton_sprite();
    build_recipe_button(id, position, entity_config::foods::mutton, sprite);
}
void button_builders::build_muttoff_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_muttoff_sprite();
    build_recipe_button(id, position, entity_config::foods::muttoff, sprite);
}
void button_builders::build_prozac_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_prozac_sprite();
    build_recipe_button(id, position, entity_config::foods::prozac, sprite);
}
void button_builders::build_escargot_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_escargot_sprite();
    build_recipe_button(id, position, entity_config::foods::escargot, sprite);
}
void button_builders::build_boiled_chicken_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::boiled_chicken);
    build_recipe_button(id, position, entity_config::foods::boiled_chicken, sprite);
}
void button_builders::build_risotto_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::risotto);
    build_recipe_button(id, position, entity_config::foods::risotto, sprite);
}
void button_builders::build_carbonara_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::carbonara);
    build_recipe_button(id, position, entity_config::foods::carbonara, sprite);
}
void button_builders::build_bird_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::bird);
    build_recipe_button(id, position, entity_config::foods::bird, sprite);
}
void button_builders::build_sausage_on_a_stick_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::sausage_on_a_stick);
    build_recipe_button(id, position, entity_config::foods::sausage_on_a_stick, sprite);
}
void button_builders::build_pork_knuckles_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::pork_knuckles);
    build_recipe_button(id, position, entity_config::foods::pork_knuckles, sprite);
}
void button_builders::build_lemongrass_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::lemongrass);
    build_recipe_button(id, position, entity_config::foods::lemongrass, sprite);
}
void button_builders::build_charpoocherie_board_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::charpoocherie_board);
    build_recipe_button(id, position, entity_config::foods::charpoocherie_board, sprite);
}
void button_builders::build_cheddar_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::cheddar);
    build_recipe_button(id, position, entity_config::foods::cheddar, sprite);
}
void button_builders::build_parmigiano_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::parmigiano);
    build_recipe_button(id, position, entity_config::foods::parmigiano, sprite);
}
void button_builders::build_shishamo_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::shishamo);
    build_recipe_button(id, position, entity_config::foods::shishamo, sprite);
}
void button_builders::build_rabbit_foot_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::rabbit_foot);
    build_recipe_button(id, position, entity_config::foods::rabbit_foot, sprite);
}
void button_builders::build_brisket_leftovers_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::brisket_leftovers);
    build_recipe_button(id, position, entity_config::foods::brisket_leftovers, sprite);
}
void button_builders::build_steak_leftovers_button(size_t id, Vector2 position){
    auto sprite = factories::food_factory::get_instance().build_food_sprite(entity_config::foods::steak_leftovers);
    build_recipe_button(id, position, entity_config::foods::steak_leftovers, sprite);
}
void button_builders::build_tiger_pie_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_tiger_pie_sprite();
    build_recipe_button(id, position, entity_config::foods::tiger_pie, sprite);
}
void button_builders::build_sandvich_button(size_t id, Vector2 position){
    auto sprite = sprite_builders::build_sandvich_sprite();
    build_recipe_button(id, position, entity_config::foods::sandvich, sprite);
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