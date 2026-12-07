#include <cassert>
#include <cmath>
#include <raylib.h>
#include <string>
#include "config.h"
#include "sprite.h"
#include "texture.h"
#include "debug_log_interface.h"
sprite::sprite sprite_builders::build_sprite(Texture2D texture, float frame_width, float frame_height, float frames, float animations,
    Vector2 draw_position_offset){
    return sprite::sprite(texture, frame_width, frame_height, frames, animations, draw_position_offset);
}
sprite::sprite sprite_builders::build_cursor_sprite(){
    auto cursor_texture = textures::textures_.get_texture(textures::cursor, entity_config::cursor_path);
    return build_sprite(cursor_texture,entity_config::cursor_attributes[entity_config::attributes::frame_width],
        entity_config::cursor_attributes[entity_config::attributes::frame_height],
        entity_config::cursor_attributes[entity_config::attributes::frames],
        entity_config::cursor_attributes[entity_config::attributes::animations]);
}
sprite::sprite sprite_builders::build_dog_sprite(int texture_key, const char* path,
    const float attributes[entity_config::attributes::size], Vector2 draw_position_offset){
    return build_sprite(textures::textures_.get_texture(texture_key, path),
        attributes[entity_config::attributes::frame_width],
        attributes[entity_config::attributes::frame_height],
        attributes[entity_config::attributes::frames],
        attributes[entity_config::attributes::animations],
        draw_position_offset);
}

sprite::sprite sprite_builders::build_dog_part_sprite(int texture_key, const char* path, const float attributes[entity_config::attributes::size], Vector2 draw_position_offset){
    return build_sprite(textures::textures_.get_texture(texture_key, path),
        attributes[entity_config::attributes::frame_width],
        attributes[entity_config::attributes::frame_height],
        attributes[entity_config::attributes::frames],
        attributes[entity_config::attributes::animations],
        draw_position_offset);
}

namespace{
    std::vector<animation::animation> build_part_animations(size_t slot, float frame_width, float frame_height){
        switch(slot){
            case entity_config::dog_sprite_slots::dog_head:
                return animation_builders::build_dog_head_animations(frame_width, frame_height);
            case entity_config::dog_sprite_slots::dog_face:
                return animation_builders::build_dog_face_animations(frame_width, frame_height);
            case entity_config::dog_sprite_slots::dog_body:
                return animation_builders::build_dog_body_animations(frame_width, frame_height);
            default:
                return animation_builders::build_dog_tail_animations(frame_width, frame_height);
        }
    }
}
std::vector<std::vector<sprite::sprite>> sprite_builders::build_dog_part_layers(
    const entity_config::dog_part parts[entity_config::dog_sprite_slots_size],
    const int texture_keys[entity_config::dog_sprite_slots_size][entity_config::dog_part_directions_size],
    float expected_total_width){
    std::vector<std::vector<sprite::sprite>> layers;

    for(size_t slot = 0; slot < entity_config::dog_sprite_slots_size; ++slot){
        const auto& part = parts[slot];
        auto width = part.attributes[entity_config::attributes::frame_width];
        auto x_left = part.offset.x;
        auto x_right = expected_total_width - x_left - width;
        assert(x_left >= 0.0f and x_left + width <= expected_total_width + 0.01f
            and "dog part must sit inside the across hitbox width");

        auto frame_height = part.attributes[entity_config::attributes::frame_height];

        std::vector<sprite::sprite> directions;
        directions.push_back(build_dog_part_sprite(texture_keys[slot][entity_config::dog_part_left],
            part.left_path, part.attributes,
            Vector2{x_left, part.offset.y}));
        directions.push_back(build_dog_part_sprite(texture_keys[slot][entity_config::dog_part_right],
            part.right_path, part.attributes,
            Vector2{x_right, part.offset.y}));
        layers.push_back(std::move(directions));
    }
    return layers;
}
std::vector<sprite::sprite> sprite_builders::build_gianluca_sprites(){
    std::vector<sprite::sprite> sprites;
    sprites.push_back(build_dog_sprite(textures::gianluca_left,
        entity_config::gianluca_left_path, entity_config::gianluca_attributes));
    sprites.push_back(build_dog_sprite(textures::gianluca_right,
        entity_config::gianluca_right_path, entity_config::gianluca_attributes));
    return sprites;
}
std::vector<sprite::sprite> sprite_builders::build_lionel_sprites(){
    std::vector<sprite::sprite> sprites;
    sprites.push_back(build_dog_sprite(textures::lionel_left,
        entity_config::lionel_left_path, entity_config::lionel_attributes));
    sprites.push_back(build_dog_sprite(textures::lionel_right,
        entity_config::lionel_right_path, entity_config::lionel_attributes));
    return sprites;
}
sprite::sprite sprite_builders::build_test_decoration_sprite(const float attributes[entity_config::attributes::size]){
    return build_sprite(textures::textures_.get_texture(textures::test_decoration, entity_config::test_decoration_path),
        attributes[entity_config::attributes::frame_width],
        attributes[entity_config::attributes::frame_height],
        attributes[entity_config::attributes::frames],
        attributes[entity_config::attributes::animations]);
}
sprite::sprite sprite_builders::build_decoration_sprite(size_t texture_id, const char* decoration_path, const float attributes[entity_config::attributes::size],
    Vector2 draw_position_offset){
    return build_sprite(textures::textures_.get_texture(static_cast<int>(texture_id), decoration_path), 
    attributes[entity_config::attributes::frame_width],
    attributes[entity_config::attributes::frame_height],
    attributes[entity_config::attributes::frames],
    attributes[entity_config::attributes::animations],
    draw_position_offset);
}
sprite::sprite sprite_builders::build_conversation_pit(){
    return sprite_builders::build_decoration_sprite(textures::conversation_pit, entity_config::conversation_pit_path, entity_config::conversation_pit_attributes);
}
sprite::sprite sprite_builders::build_javier_ceo(){
    return sprite_builders::build_decoration_sprite(textures::javier_ceo, entity_config::javier_ceo_path, entity_config::javier_ceo_attributes);
}
sprite::sprite sprite_builders::build_sam_and_max(){
    return sprite_builders::build_decoration_sprite(textures::sam_and_max, entity_config::sam_and_max_path, entity_config::sam_and_max_attributes);
}
sprite::sprite sprite_builders::build_gromit_plane(){
    return sprite_builders::build_decoration_sprite(textures::gromit_plane, entity_config::gromit_plane_path, entity_config::gromit_plane_attributes);
}
sprite::sprite sprite_builders::build_daft_pug(){
    return sprite_builders::build_decoration_sprite(textures::daft_pug, entity_config::daft_pug_path, entity_config::daft_pug_attributes);
}
sprite::sprite sprite_builders::build_pavlov(){
    return sprite_builders::build_decoration_sprite(textures::pavlov, entity_config::pavlov_path, entity_config::pavlov_attributes);
}
sprite::sprite sprite_builders::build_polish_cow(){
    return sprite_builders::build_decoration_sprite(textures::polish_cow, entity_config::polish_cow_path, entity_config::polish_cow_attributes);
}
sprite::sprite sprite_builders::build_poker_table(){
    return build_decoration_sprite(textures::poker_table, entity_config::poker_table_decoration_path, entity_config::poker_table_attributes);
}
sprite::sprite sprite_builders::build_dog_painting(){
    return build_decoration_sprite(textures::dog_painting, entity_config::dog_painting_decoration_path, entity_config::dog_painting_attributes);
}
sprite::sprite sprite_builders:: build_ficus_lytra(){
    return build_decoration_sprite(textures::ficus_lytra, entity_config::ficus_lytra_decoration_path,  entity_config::ficus_lytra_attributes);
}
sprite::sprite sprite_builders::build_frangipani(){
    return build_decoration_sprite(textures::frangipani, entity_config::frangipani_decoration_path, entity_config::frangipani_attributes);
}
sprite::sprite sprite_builders::build_gargoyle(){
        return build_decoration_sprite(textures::gargoyle_void, entity_config::gargoyle_void_decoration_path, entity_config::gargoyle_decoration_attributes);
}
sprite::sprite sprite_builders::build_table_sprite(){
    return build_test_decoration_sprite(entity_config::table_attributes);
}
    sprite::sprite sprite_builders::build_dining_table_sprite(){
        return build_decoration_sprite(textures::dining_table, entity_config::dining_table_station_path, entity_config::dining_table_attributes);
    }
    sprite::sprite sprite_builders::build_tiled_table_sprite(){
        return build_decoration_sprite(textures::tiled_table, entity_config::tiled_table_station_path, entity_config::tiled_table_attributes);
    }
    sprite::sprite sprite_builders::build_test_table(){
        return sprite_builders::build_decoration_sprite(textures::table_test, entity_config::tiled_table_test_path, entity_config::tiled_table_attributes);
    }
    sprite::sprite sprite_builders::build_tiled_table_orange_sprite(){
        return sprite_builders::build_decoration_sprite(textures::tiled_table_orange, entity_config::tiled_table_orange_path, entity_config::tiled_table_attributes);
    }
    sprite::sprite sprite_builders::build_tiled_table_red_sprite(){
        return sprite_builders::build_decoration_sprite(textures::tiled_table_red, entity_config::tiled_table_red_path, entity_config::tiled_table_attributes);
    }
    sprite::sprite sprite_builders::build_tiled_table_green_sprite(){
        return sprite_builders::build_decoration_sprite(textures::tiled_table_green, entity_config::tiled_table_green_path, entity_config::tiled_table_attributes);
    }
    sprite::sprite sprite_builders::build_tiled_table_blue_sprite(){
        return sprite_builders::build_decoration_sprite(textures::tiled_table_blue, entity_config::tiled_table_blue_path, entity_config::tiled_table_attributes);
    }

    sprite::sprite sprite_builders::build_wooden_food_counter_sprite(){
        return build_decoration_sprite(textures::wooden_food_counter, entity_config::food_counter_station_path, entity_config::food_counter_attributes);
    }
sprite::sprite sprite_builders::build_dishwasher_sprite(){
    return build_test_decoration_sprite(entity_config::dishwasher_attributes);
}
sprite::sprite sprite_builders::build_stove_sprite(){
    return build_decoration_sprite(textures::stove, entity_config::stove_station_path, entity_config::stove_attributes);
}
sprite::sprite sprite_builders::build_oven_sprite(){
    return build_decoration_sprite(textures::oven, entity_config::oven_station_path, entity_config::oven_attributes);
}
sprite::sprite sprite_builders::build_espresso_station_sprite(){
    return build_decoration_sprite(textures::espresso_station, entity_config::espresso_station_path, entity_config::espresso_station_attributes);
}
sprite::sprite sprite_builders::build_mini_fridge_sprite(){
    return build_decoration_sprite(textures::mini_fridge, entity_config::mini_fridge_station_path, entity_config::mini_fridge_attributes);
}
sprite::sprite sprite_builders::build_bush_sprite(){
    return build_decoration_sprite(textures::bush, entity_config::bush_station_path, entity_config::bush_attributes);
}
sprite::sprite sprite_builders::build_chopping_board_sprite(){
    return build_decoration_sprite(textures::chopping_board, entity_config::chopping_board_station_path, entity_config::chopping_board_attributes);
}
sprite::sprite sprite_builders::build_food_sprite(){
    return build_test_decoration_sprite(entity_config::test_food_attributes);
}
sprite::sprite sprite_builders::build_lasagna_sprite(Vector2 draw_position_offset){
    return build_decoration_sprite(textures::lasagna,
        entity_config::lasagna_food_path, entity_config::food_attributes,
        draw_position_offset);
}
sprite::sprite sprite_builders::build_espresso_sprite(Vector2 draw_position_offset){
    return build_decoration_sprite(textures::espresso,
        entity_config::espresso_food_path, entity_config::food_attributes,
        draw_position_offset);
}
sprite::sprite sprite_builders::build_cutlets_sprite(Vector2 draw_position_offset){
    return build_decoration_sprite(textures::cutlets,
        entity_config::cutlets_food_path, entity_config::food_attributes,
        draw_position_offset);
}
sprite::sprite sprite_builders::build_mutton_sprite(Vector2 draw_position_offset){
    return build_decoration_sprite(textures::mutton,
        entity_config::mutton_food_path, entity_config::food_attributes,
        draw_position_offset);
}
sprite::sprite sprite_builders::build_muttoff_sprite(Vector2 draw_position_offset){
    return build_decoration_sprite(textures::muttoff,
        entity_config::muttoff_food_path, entity_config::food_attributes,
        draw_position_offset);
}
sprite::sprite sprite_builders::build_prozac_sprite(Vector2 draw_position_offset){
    return build_decoration_sprite(textures::prozac,
        entity_config::prozac_food_path, entity_config::food_attributes,
        draw_position_offset);
}
sprite::sprite sprite_builders::build_escargot_sprite(Vector2 draw_position_offset){
    return build_decoration_sprite(textures::escargot,
        entity_config::escargot_food_path, entity_config::food_attributes,
        draw_position_offset);
}
sprite::sprite sprite_builders::build_tiger_pie_sprite(Vector2 draw_position_offset){
    return build_decoration_sprite(textures::tiger_pie,
        entity_config::tiger_pie_food_path, entity_config::food_attributes,
        draw_position_offset);
}
sprite::sprite sprite_builders::build_sandvich_sprite(Vector2 draw_position_offset){
    return build_decoration_sprite(textures::sandvich,
        entity_config::sandvich_food_path, entity_config::food_attributes,
        draw_position_offset);
}
sprite::sprite sprite_builders::build_food_item_sprite(size_t food, Vector2 draw_position_offset){
    switch(food){
        case entity_config::foods::lasagna: return build_lasagna_sprite(draw_position_offset);
        case entity_config::foods::espresso: return build_espresso_sprite(draw_position_offset);
        case entity_config::foods::cutlets: return build_cutlets_sprite(draw_position_offset);
        case entity_config::foods::mutton: return build_mutton_sprite(draw_position_offset);
        case entity_config::foods::muttoff: return build_muttoff_sprite(draw_position_offset);
        case entity_config::foods::prozac: return build_prozac_sprite(draw_position_offset);
        case entity_config::foods::escargot: return build_escargot_sprite(draw_position_offset);
        case entity_config::foods::tiger_pie: return build_tiger_pie_sprite(draw_position_offset);
        case entity_config::foods::sandvich: return build_sandvich_sprite(draw_position_offset);
        default: return build_food_sprite();
    }
}
std::vector<sprite::sprite> sprite_builders::build_food_sprites(){
    std::vector<sprite::sprite> sprites;
    for(size_t food = 0; food < entity_config::foods_size; ++food){
        sprites.push_back(build_food_item_sprite(food));
    }
    return sprites;
}
sprite::sprite sprite_builders::build_nine_corner_piece(){
    return build_sprite(textures::textures_.get_texture(textures::nine_sprite_corner, hud_config::nine_sprite_corner_path), hud_config::nine_sprite_corner_width, hud_config::nine_sprite_corner_height, hud_config::nine_sprite_frames, hud_config::nine_sprite_animations);
}
sprite::sprite sprite_builders::build_nine_centre_piece(){
    return build_sprite(textures::textures_.get_texture(textures::nine_sprite_centre, hud_config::nine_sprite_centre_path), hud_config::nine_sprite_centre_width, hud_config::nine_sprite_centre_height, hud_config::nine_sprite_frames, hud_config::nine_sprite_animations);
}
sprite::sprite sprite_builders::build_nine_vertical_piece(){
    return build_sprite(textures::textures_.get_texture(textures::nine_sprite_vertical, hud_config::nine_sprite_vertical_path), hud_config::nine_sprite_corner_width, hud_config::nine_sprite_centre_height, hud_config::nine_sprite_frames, hud_config::nine_sprite_animations);
}
sprite::sprite sprite_builders::build_nine_horizontal_piece(){
    return build_sprite(textures::textures_.get_texture(textures::nine_sprite_horizontal, hud_config::nine_sprite_horizontal_path), hud_config::nine_sprite_centre_width, hud_config::nine_sprite_corner_height, hud_config::nine_sprite_frames, hud_config::nine_sprite_animations);
}
sprite::nine_sprite sprite_builders::build_decoration_nine_sprite(Rectangle frame){
    return sprite::nine_sprite(frame, WHITE, hud_config::decoration_hud_corner_scale);
}
sprite::nine_sprite sprite_builders::build_menu_page_nine_sprite(Rectangle frame){
    return sprite::nine_sprite(frame, WHITE, hud_config::decoration_hud_corner_scale);
}

sprite::nine_sprite sprite_builders::build_stove_nine_sprite(){
    return sprite::nine_sprite(hud_config::cook_station_hud_sprite, hud_config::cook_station_hud_tint);
}
sprite::nine_sprite sprite_builders::build_oven_nine_sprite(){
    return sprite::nine_sprite(hud_config::cook_station_hud_sprite, hud_config::cook_station_hud_tint);
}
sprite::nine_sprite sprite_builders::build_espresso_station_nine_sprite(){
    return sprite::nine_sprite(hud_config::cook_station_hud_sprite, hud_config::cook_station_hud_tint);
}
sprite::nine_sprite sprite_builders::build_mini_fridge_nine_sprite(){
    return sprite::nine_sprite(hud_config::cook_station_hud_sprite, hud_config::cook_station_hud_tint);
}
sprite::nine_sprite sprite_builders::build_bush_nine_sprite(){
    return sprite::nine_sprite(hud_config::cook_station_hud_sprite, hud_config::cook_station_hud_tint);
}
sprite::nine_sprite sprite_builders::build_chopping_board_nine_sprite(){
    return sprite::nine_sprite(hud_config::cook_station_hud_sprite, hud_config::cook_station_hud_tint);
}
sprite::sprite sprite_builders::build_background_sprite(){
    // TODO * load all the images, then patch them to add everything 
    // lets do a 4 * 4 then just repeat it four times, assume the naming convention of "backround_tile_[num]"
    std::string file_name_base = "../sprites/background-tile-";
    std::string file_extension = ".png";
    Image base = LoadImage(entity_config::background_path);
    // * an inline load image here will suffice, its a one off, could be a helper if we need it to be
    for(size_t i = 1; i <= level_config::num_tiles; ++i){
        std::string path = file_name_base + std::to_string(i) + file_extension;
        auto tile_image = LoadImage(path.c_str());
        auto tile_rectangle = Rectangle{0.0f, 0.0f, static_cast<float>(tile_image.width), static_cast<float>(tile_image.height)};
        auto tile_index = i - 1;
        auto tile_column = tile_index % level_config::tile_columns;
        auto tile_row = tile_index / level_config::tile_columns;
        auto background_sub_rectangle = Rectangle{
            static_cast<float>(tile_column) * level_config::tile_width,
            static_cast<float>(tile_row) * level_config::tile_height,
            level_config::tile_width,
            level_config::tile_height};
        debug::log("[build background]: load tile " + std::to_string(i) + " draw onto image at " + std::to_string(background_sub_rectangle.x) + ",  " + std::to_string(background_sub_rectangle.y) + ", " + std::to_string(background_sub_rectangle.x + background_sub_rectangle.width) + 
        ", " + std::to_string(background_sub_rectangle.y + background_sub_rectangle.height));
        ImageDraw(&base, tile_image, tile_rectangle, background_sub_rectangle, WHITE);
        UnloadImage(tile_image);
    }
    // *then once the image is built, you can just load it as a texture, can keep the same path and everything no stress
    if(not textures::textures_.check_texture(textures::background)){
        textures::textures_.load_texture(textures::background, LoadTextureFromImage(base));
    }
    UnloadImage(base);
    auto background_texture = textures::textures_.get_texture(textures::background, entity_config::background_path);
    return build_sprite(background_texture,
        entity_config::background_attributes[entity_config::attributes::frame_width],
        entity_config::background_attributes[entity_config::attributes::frame_height],
        entity_config::background_attributes[entity_config::attributes::frames],
        entity_config::background_attributes[entity_config::attributes::animations]);
}

// TODO update these values, they should not all be the same size 
sprite::sprite sprite_builders::build_button_sprite(size_t texture_id, const char *button_path, const float attributes[entity_config::attributes::size]){
    return build_sprite(textures::textures_.get_texture(texture_id, button_path),
        attributes[entity_config::attributes::frame_width],
        attributes[entity_config::attributes::frame_height],
        attributes[entity_config::attributes::frames],
        attributes[entity_config::attributes::animations]);
}
sprite::sprite sprite_builders::build_move_decoration_button_sprite(){
    return build_button_sprite(textures::move_decoration_button, hud_config::move_decoration_path, hud_config::decoration_button_attributes);
}
sprite::sprite sprite_builders::build_sell_decoration_button_sprite(){
    return build_button_sprite(textures::sell_decoration_button, hud_config::sell_decoration_path, hud_config::decoration_button_attributes);
}
sprite::sprite sprite_builders::build_to_storage_decoration_button_sprite(){
    return build_button_sprite(textures::to_storage_button, hud_config::store_item_path, hud_config::decoration_button_attributes);
}
sprite::sprite sprite_builders::build_next_page_button_sprite(){
    return sprite_builders::build_button_sprite(textures::next_page_button, hud_config::next_page_navigation_path, hud_config::page_nav_button_attributes);
}
sprite::sprite sprite_builders::build_previous_page_button_sprite(){
    return sprite_builders::build_button_sprite(textures::previous_page_button, hud_config::previous_page_navigation_path, hud_config::page_nav_button_attributes);

}
sprite::sprite sprite_builders::build_item_sprite(size_t category, size_t id){
    if(category == entity_config::station_category){
        switch(id){
            case entity_config::stations::dining_table: return build_dining_table_sprite();
            case entity_config::stations::tiled_table: return build_tiled_table_sprite();
            case entity_config::stations::test_table: return build_test_table();
            case entity_config::stations::tiled_table_orange: return build_tiled_table_orange_sprite();
            case entity_config::stations::tiled_table_red: return build_tiled_table_red_sprite();
            case entity_config::stations::tiled_table_green: return build_tiled_table_green_sprite();
            case entity_config::stations::tiled_table_blue: return build_tiled_table_blue_sprite();
            case entity_config::stations::wooden_food_counter: return build_wooden_food_counter_sprite();
            case entity_config::stations::stove: return build_stove_sprite();
            case entity_config::stations::oven: return build_oven_sprite();
            case entity_config::stations::espresso_station: return build_espresso_station_sprite();
            case entity_config::stations::mini_fridge: return build_mini_fridge_sprite();
            case entity_config::stations::bush: return build_bush_sprite();
            case entity_config::stations::chopping_board: return build_chopping_board_sprite();
            default: return build_test_decoration_sprite(entity_config::test_decoration_attributes);
        }
    }
    switch(id){
        case entity_config::decorations::conversation_pit: return build_conversation_pit();
        case entity_config::decorations::gargoyle: return build_gargoyle();
        case entity_config::decorations::pavlov: return build_pavlov();
        case entity_config::decorations::polish_cow: return build_polish_cow();
        case entity_config::decorations::poker_table: return build_poker_table();
        case entity_config::decorations::dog_painting: return build_dog_painting();
        case entity_config::decorations::ficus_lytra: return build_ficus_lytra();
        case entity_config::decorations::frangipani: return build_frangipani();
        default: return build_test_decoration_sprite(entity_config::test_decoration_attributes);
    }
}