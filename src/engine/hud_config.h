#ifndef HUD_CONFIG_H
#define HUD_CONFIG_H

#include "cafe_config.h"
#include "entity_config.h"
#include "game_config.h"
#include "raylib.h"
#include <vector>

namespace hud_config{
    enum click_actions{
        select_recipe = 0,
        change_page,
        change_recipe,
        move_decoration,
        sell_decoration,
        store_item,
        select_item,
        change_category,
        size
    };
    enum button_kinds{
        move_decoration_button = 0,
        sell_decoration_button,
        store_item_button,
        inventory_item_button,
        previous_page_button,
        next_page_button,
        inventory_category_button,
        recipe_button,
        previous_recipe_button,
        next_recipe_button,
        button_kinds_size
    };
    inline const Rectangle inventory_item_slot_dimensions = Rectangle {0.0, 0.0, level_config::edge_weight * 2.5f, level_config::edge_weight * 2.5f};
    inline const float inventory_item_fit = inventory_item_slot_dimensions.width;
    inline const Vector2 button_hover_scale = Vector2 {1.15f, 1.15f};
    inline const Rectangle menu_frame = Rectangle{400.0f, 400.0f, 200.0f, 200.0f};
    inline const float page_nav_button_size = 20;
    inline const float page_nav_button_art_size = 32.0f;
    inline const float page_nav_button_attributes[entity_config::attributes::size] = {
        page_nav_button_art_size, page_nav_button_art_size, 1.0f, 1.0f};
    inline const float page_nav_button_scale = page_nav_button_size / page_nav_button_art_size;
    inline const float recipe_nav_button_scale = 0.35f;
    inline const float recipe_nav_button_size = page_nav_button_art_size * recipe_nav_button_scale;
    inline const float page_nav_button_buffer = level_config::edge_weight * 0.25f;
    inline const float inventory_category_button_size = 40.0f;
    inline const float inventory_category_button_buffer = page_nav_button_buffer;

    inline const float inventory_page_width_buffer = 1 * level_config::edge_weight;
    inline const float inventory_page_height_buffer = 1 * level_config::edge_weight;
    inline const Rectangle inventory_page_frame = Rectangle{0.0f + inventory_page_width_buffer, 0.0f + inventory_page_height_buffer,
        level_config::screen_width - (2 * inventory_page_width_buffer), level_config::screen_height - (2* inventory_page_height_buffer)};
    inline const Vector2 inventory_page_anchor = Vector2{inventory_page_frame.x, inventory_page_frame.y};
    inline const float inventory_item_border = 16.0f;
    inline const float inventory_slots_row_start = page_nav_button_buffer;
    inline const float inventory_slots_column_start = page_nav_button_buffer;
    inline const float inventory_slots_row_end = inventory_slots_row_start
        + static_cast<int>((inventory_page_frame.height - 2.0f * page_nav_button_buffer - (page_nav_button_size + page_nav_button_buffer) + inventory_item_border)
            / (inventory_item_slot_dimensions.height + inventory_item_border)) * (inventory_item_slot_dimensions.height + inventory_item_border);
    inline const float inventory_slots_column_end = inventory_slots_column_start
        + static_cast<int>((inventory_page_frame.width - 2.0f * page_nav_button_buffer + inventory_item_border)
            / (inventory_item_slot_dimensions.width + inventory_item_border)) * (inventory_item_slot_dimensions.width + inventory_item_border);
    inline const float inventory_scale_max = 0.9f;
    inline const float inventory_scale_min = 0.5f;
    inline const float inventory_scale_threshold = level_config::edge_weight * 2.0f;
    inline const float inventory_scale_reference = level_config::edge_weight * 5.0f;


    inline const float  shop_page_width_buffer = inventory_page_width_buffer;
    inline const float shop_page_height_buffer = inventory_page_height_buffer;
    inline const Rectangle shop_page_frame = inventory_page_frame;

    inline const float quest_page_width_buffer = inventory_page_width_buffer / 2;
    inline const float quest_page_height_buffer = inventory_page_height_buffer / 2;
    inline const float quest_page_width = 8 * level_config::edge_weight;
    inline const Rectangle quest_page_frame = Rectangle{0.0f + quest_page_width_buffer, 0.0f + quest_page_height_buffer, quest_page_width, level_config::screen_height - (2 * quest_page_height_buffer) };


    inline unsigned char opacity = 120;
    inline Color green_decoration_highlight = Color {0, 255, 0, opacity};
    inline Color red_decoration_highlight = Color {255, 255, 0, opacity};
    inline Color decoration_grid_highlight = Color{243, 252, 255, opacity};
    inline const int decoration_grid_thickness = 3;
    // hud elements paths
    inline const char* cursor_edit_progres_wheel = "../sprites/edit_wheel.png";
    inline const char* edit_grid = "../sprites/edit_grid.png";
    inline const char* move_decoration_path = "../sprites/hud/move-decoration.png";
    inline const char* store_item_path = "../sprites/hud/store-decoration.png";
    inline const char* sell_decoration_path = "../sprites/hud/sell-decoration.png";
    inline const char* previous_page_navigation_path = "../sprites/hud/previous-page.png";
    inline const char* next_page_navigation_path = "../sprites/hud/next-page.png";
    inline const float edit_wheel_attributes[entity_config::attributes::size] = {35.0f, 35.0f, static_cast<float>(game_config::hold_duration),  1.0f}; // for now, pending animation play speed implementation , frames is 90

    inline const float nine_sprite_corner_width = level_config::edge_weight * 0.5;
    inline const float nine_sprite_corner_height = level_config::edge_weight * 0.5;
    inline const Vector2 nine_sprite_corner = {nine_sprite_corner_width, nine_sprite_corner_height};
    inline const float nine_sprite_centre_width = level_config::edge_weight;
    inline const float nine_sprite_centre_height = level_config::edge_weight;
    inline const Vector2 nine_sprite_centre{nine_sprite_centre_width, nine_sprite_centre_height};

    inline const Vector2 nine_sprite_horizontal = {nine_sprite_centre_width, nine_sprite_corner_height};
    inline const Vector2 nine_sprite_vertical = {nine_sprite_corner_width, nine_sprite_centre_height};

    inline const Vector2 top_left_corner_offset = {};
    inline const Vector2 top_right_corner_offset = {};
    inline const Vector2 bottom_left_corner_offset = {};
    inline const Vector2 bottom_right_corner_offset = {};

    inline const float nine_sprite_frames = 1.0f;
    inline const float nine_sprite_animations = 1.0f;

    inline const char* nine_sprite_corner_path = "../sprites/hud/nine_sprite_corner.png";
    inline const char* nine_sprite_centre_path = "../sprites/hud/nine_sprite_centre.png";
    inline const char* nine_sprite_horizontal_path = "../sprites/hud/nine_sprite_horizontal.png";
    inline const char* nine_sprite_vertical_path = "../sprites/hud/nine_sprite_vertical.png";

    inline const float recipe_icon_width = entity_config::food_width * 0.8;
    inline const float recipe_icon_height = recipe_icon_width;
    inline const float reicpe_icon_width_buffer = entity_config::food_width * 0.2;
    inline const float recipe_icon_height_buffer = reicpe_icon_width_buffer;

    inline const Rectangle cook_station_hud_sprite = {0.0f, 0.0f,
        2 * (recipe_icon_width + reicpe_icon_width_buffer),
        2 * (recipe_icon_height + recipe_icon_height_buffer) };
    inline const Color cook_station_hud_tint = Color{201, 176, 138, 255};
    inline const std::vector<size_t> stove_hud_foods = {
        entity_config::foods::cutlets, entity_config::foods::boiled_chicken,
        entity_config::foods::risotto, entity_config::foods::carbonara,
        entity_config::foods::escargot};
    inline const std::vector<size_t> oven_hud_foods = {
        entity_config::foods::lasagna, entity_config::foods::bone_biscuits,
        entity_config::foods::mutton, entity_config::foods::tiger_pie};
    inline const std::vector<size_t> espresso_station_hud_foods = {
        entity_config::foods::espresso, entity_config::foods::pup_cup};
    inline const std::vector<size_t> bush_hud_foods = {
        entity_config::foods::bird, entity_config::foods::sausage_on_a_stick,
        entity_config::foods::lemongrass, entity_config::foods::pork_knuckles};
    inline const std::vector<size_t> chopping_board_hud_foods = {
        entity_config::foods::charpoocherie_board, entity_config::foods::cheddar,
        entity_config::foods::parmigiano, entity_config::foods::shishamo,
        entity_config::foods::rabbit_foot};
    inline const std::vector<size_t> mini_fridge_hud_foods = {
        entity_config::foods::brisket_leftovers, entity_config::foods::steak_leftovers,
        entity_config::foods::muttoff, entity_config::foods::prozac,
        entity_config::foods::sandvich};
    inline const Vector2 cook_station_hud_offset = {entity_config::station_width - (entity_config::station_width / 6), entity_config::station_height  * 0.1f};

    inline const float decoration_hud_height_ratio = 0.6f;
    inline const float decoration_hud_corner_scale = 0.5f;
    inline const float decoration_hud_width = nine_sprite_corner_width * 2.0f * decoration_hud_corner_scale;
    inline const float decoration_hud_edge_gap = level_config::edge_weight * 0.0625f;
    inline const float decoration_hud_button_size = 20.0f;
    inline const float decoration_hud_button_buffer = level_config::edge_weight * 0.0625f;
    inline const int decoration_hud_button_count = 3;
    inline const float decoration_hud_min_height = decoration_hud_button_count * decoration_hud_button_size
        + (decoration_hud_button_count + 1) * decoration_hud_button_buffer;
    inline const float decoration_button_attributes[entity_config::attributes::size] = {
        decoration_hud_button_size, decoration_hud_button_size, 1.0f, 1.0f};
}
#endif
