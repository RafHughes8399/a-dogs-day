/**
 *  header file for handling spritesheets for entities, holds the animation details too. 
 *  ! basic overview of how it works !
 *  author: raffa, october 25 
 */
#ifndef SPRITE_H
#define SPRITE_H

#include "animation.h"
#include "config/config.h"
#include <raylib.h>
#include <vector>
#include <array>
#define NINE_SPRITE_ROWS 3
#define NINE_SPRITE_COLS NINE_SPRITE_ROWS
namespace sprite{
    class sprite{
        public: // * constructor and op overloads
            ~sprite() = default;
            sprite(Texture2D texture, std::vector<animation::animation> animations,
                Vector2 draw_position_offset = Vector2Zero())
                : animations_(std::move(animations)),
                sprite_texture_(texture),
                draw_position_offset_(draw_position_offset){}
            sprite(const sprite& other) = default;
            sprite(sprite&& other) = default;
            
            sprite& operator=(const sprite& other) = delete;
            sprite& operator=(sprite&& other) = delete;
        public: // * methods
            animation::animation& get_animation();
            animation::animation& get_animation(size_t index);
            const Texture2D& get_texture();
            size_t get_animation_index() const;
            size_t num_animations() const;
            Vector2 get_draw_position_offset() const;
            void render(Vector2 position, int frame, Vector2 scale = Vector2One(), float rotation = 0.0f, Color tint = WHITE);
            void set_animation(size_t index);
        private: // * methods and fields
            size_t animation_index_ = 0;
            // has the texture
            // and the animation
            std::vector<animation::animation> animations_;
            const Texture2D sprite_texture_;
            Vector2 draw_position_offset_;
    };
    class nine_sprite {
    public: // * constructor and op overloads
        ~nine_sprite() = default;
        nine_sprite(Rectangle frame, Color tint, float corner_scale = 1.0f);
        nine_sprite(const nine_sprite& other) = default;
        nine_sprite(nine_sprite&& other) = default;
    
        nine_sprite& operator=(const nine_sprite& other) = delete;
        nine_sprite& operator=(nine_sprite&& other) = delete;
    public: // * methods
        void render(Vector2 position, int frame);
#ifdef DOG_DAYS_TESTING
        Rectangle get_frame() const{
            return frame_;
        }
        Vector2 get_scale() const{
            return scale_;
        }
        Color get_tint() const{
            return tint_;
        }
        float get_corner_scale() const{
            return corner_scale_;
        }
#endif
    private: // * methods and fields
        [[maybe_unused]] Color tint_;
        float corner_scale_;
        Rectangle frame_;
        sprite centre_piece_;
        sprite corner_piece_;
        sprite horizontal_piece_;
        sprite vertical_piece_;
        Vector2 scale_;
    };
    class spriteset{
        public: // * constructor and op overloads
            ~spriteset() = default;
            spriteset(std::vector<sprite>& sprites, size_t index = 0)
            : current_(index), sprites_(sprites){}
            spriteset(const spriteset& other) = default;
            spriteset(spriteset&& other) = default;

            spriteset& operator=(const spriteset& other) = default;
            spriteset& operator=(spriteset&& other) = default;

            sprite& operator[](size_t index){
                return sprites_[index];
            }
        public: // * methods
            size_t index();
            sprite& get_sprite();
            std::vector<sprite>& get_sprites();
            void render(Vector2 position, int frame);
            void set_index(size_t index);
        private: // * methods and fields
            [[maybe_unused]] Color tint_;
            size_t current_;
            std::vector<sprite> sprites_;
    };
    // a sprite should have multiple textures, up to 4 (up down left right)
    // potential use for displaying things like shop items
    // i.e all the hats exist on one sprite sheet, then the shop displays them, idk more thought needded
    class spritesheet{
        public:
        private:
        // has a texture
        // not an animation though, something else, ? maybe a grid or something ?
    };
    class tilesheet{
        public:
        private:
            // has a texture
            // and a grid thing as well, denoting how many tiles 
            // and can select a tile by referencing its position in the grid 

    };

    // perhaps a sprite builder could be of use
    // sprite_builder::build_background();
}
namespace sprite_builders{
    sprite::sprite build_sprite(Texture2D texture, Vector2 frame, std::vector<animation::animation> animations,
        Vector2 draw_position_offset = Vector2Zero());
    sprite::sprite build_cursor_sprite();
    sprite::sprite build_background_sprite();
    // every dog sprite is a frame size off a cached texture
    sprite::sprite build_dog_sprite(int texture_key, const char* path,
        Vector2 frame,
        Vector2 draw_position_offset = Vector2Zero(), std::vector<animation::animation> animations = {});
    sprite::sprite build_dog_part_sprite(int texture_key, const char* path, Vector2 frame, Vector2 draw_position_offset =  Vector2Zero(),
        std::vector<animation::animation> animations = {});
    // one inner vector per dog_sprite_slots entry, each {left, right}
    std::vector<std::vector<sprite::sprite>> build_dog_part_layers(
        const entity_config::dog_part parts[entity_config::dog_sprite_slots_size],
        const int texture_keys[entity_config::dog_sprite_slots_size][entity_config::dog_part_directions_size],
        float expected_total_width);
    std::vector<sprite::sprite> build_gianluca_sprites();
    std::vector<sprite::sprite> build_lionel_sprites();
    // decorations, stations and food all draw off the test_decoration sheet and
    // differ only by their frame size
    sprite::sprite build_test_decoration_sprite(Vector2 frame);
    
    // *-------------------- deocration sprites --------------------* //
    sprite::sprite build_decoration_sprite(size_t texture_id, const char* decoration_path, Vector2 frame,
        std::vector<animation::animation> animations, Vector2 draw_position_offset = Vector2Zero());
    sprite::sprite build_bone_temple();
    sprite::sprite build_bottlebrush_tree();
    sprite::sprite build_brother_may_i_have_some_oats();
    sprite::sprite build_cherry_tomatoes();
    sprite::sprite build_conversation_pit();
    sprite::sprite build_daft_pug();
    sprite::sprite build_dog_balloons();
    sprite::sprite build_dog_painting();
    sprite::sprite build_sam_and_max();
    sprite::sprite build_javier_ceo();
    sprite::sprite build_gromit_plane();
    sprite::sprite build_doggie_bags();
    sprite::sprite build_eldritch_mushrooms();
    sprite::sprite build_ficus_lytra();
    sprite::sprite build_fire_hydrant_a();
    sprite::sprite build_fire_hydrant_b();
    sprite::sprite build_fire_hydrant_c();
    sprite::sprite build_frangipani();
    sprite::sprite build_galahs();
    sprite::sprite build_gargoyle();
    sprite::sprite build_george_arr_arr_martin();
    sprite::sprite build_husky_choir();
    sprite::sprite build_koi_pond();
    sprite::sprite build_lady_and_the_tramp();
    sprite::sprite build_le_poisson_steve();
    sprite::sprite build_monsterra();
    sprite::sprite build_pavlov();
    sprite::sprite build_pisa_dogs();
    sprite::sprite build_poker_table();
    sprite::sprite build_polish_cow();
    sprite::sprite build_remy_skating();
    sprite::sprite build_straw_cerberus();
    sprite::sprite build_the_bone_throne();
    sprite::sprite build_the_pawdcast();
    sprite::sprite build_thinking_cat_statue();
    sprite::sprite build_this_is_fine_dog();
    sprite::sprite build_tony_and_joe();
    // *-------------------- station sprites --------------------* //
    sprite::sprite build_table_sprite();
    sprite::sprite build_bush_sprite();
    sprite::sprite build_chopping_board_sprite();
    sprite::sprite build_dining_table_sprite();
    sprite::sprite build_espresso_station_sprite();
    sprite::sprite build_mini_fridge_sprite();
    sprite::sprite build_oven_sprite();
    sprite::sprite build_schmoov_brown_table_sprite();
    sprite::sprite build_schmoov_cream_table_sprite();
    sprite::sprite build_schmoov_green_table_sprite();
    sprite::sprite build_schmoov_pink_table_sprite();
    sprite::sprite build_schmoov_red_table_sprite();
    sprite::sprite build_schmoov_yellow_table_sprite();
    sprite::sprite build_steel_food_counter_sprite();
    sprite::sprite build_stove_sprite();
    sprite::sprite build_test_table();
    sprite::sprite build_dishwasher_sprite();
    sprite::sprite build_tiled_table_sprite();
    sprite::sprite build_tiled_table_blue_sprite();
    sprite::sprite build_tiled_table_green_sprite();
    sprite::sprite build_tiled_table_orange_sprite();
    sprite::sprite build_tiled_table_red_sprite();
    sprite::sprite build_wooden_food_counter_sprite();

    // * ------------------------ food sprites -------------------- * //
    sprite::sprite build_food_sprite(size_t texture_id, const char* decoration_path, Vector2 frame);
    sprite::sprite build_bird_sprite();
    sprite::sprite build_blueberries_sprite();
    sprite::sprite build_bone_biscuits_sprite();
    sprite::sprite build_mutton_sprite();
    sprite::sprite build_muttoff_sprite();
    sprite::sprite build_bucket_of_pizzels_sprite();
    sprite::sprite build_bunnings_snag_sprite();
    sprite::sprite build_butter_sprite();
    sprite::sprite build_carbonara_sprite();
    sprite::sprite build_charpoocherie_board_sprite();
    sprite::sprite build_cutlets_sprite();
    sprite::sprite build_escargot_sprite();
    sprite::sprite build_espresso_sprite();
    sprite::sprite build_fish_and_a_ricecake_sprite();
    sprite::sprite build_haianese_chicken_sprite();
    sprite::sprite build_lasagna_sprite();
    sprite::sprite build_lemongrass_sprite();
    sprite::sprite build_pandoro_sprite();
    sprite::sprite build_pork_knuckles_sprite();
    sprite::sprite build_prozac_sprite();
    sprite::sprite build_pup_cup_sprite();
    sprite::sprite build_puppardelle_ragu_sprite();
    sprite::sprite build_risotto_sprite();
    sprite::sprite build_sandvich_sprite();
    sprite::sprite build_sausage_on_a_stick_sprite();
    sprite::sprite build_shishamo_sprite();
    sprite::sprite build_tiger_pie_sprite();

    // * ------------------------------- button spirtes ------------------------- * //
    sprite::sprite build_button_sprite(size_t texutre_id, const char* button_path, Vector2 frame);
    sprite::sprite build_greyscale_button_sprite(size_t texture_id, const char* button_path, Vector2 frame);
    sprite::sprite build_move_decoration_button_sprite();
    sprite::sprite build_sell_decoration_button_sprite();
    sprite::sprite build_to_storage_decoration_button_sprite();
    sprite::sprite build_next_page_button_sprite();
    sprite::sprite build_previous_page_button_sprite();
    sprite::sprite build_item_sprite(size_t category, size_t id);

    sprite::sprite build_nine_corner_piece();
    sprite::sprite build_nine_centre_piece();
    sprite::sprite build_nine_vertical_piece();
    sprite::sprite build_nine_horizontal_piece();

    sprite::nine_sprite build_decoration_nine_sprite(Rectangle frame);

    sprite::nine_sprite build_cooking_station_nine_sprite();
    sprite::nine_sprite build_inventory_item_frame(Rectangle frame);
    sprite::nine_sprite build_menu_page_nine_sprite(Rectangle frame);


    
}
#endif
