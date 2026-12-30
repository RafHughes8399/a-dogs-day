#ifndef HITBOX_H
#define HITBOX_H


#include <vector>
#include "config/config.h"

#include "raylib.h"
namespace hitbox{
    class hitbox{
        public: // * constructor and op overloads
            ~hitbox() = default;
            hitbox(Rectangle box)
            : box_(box), sub_boxes_({}){}
            hitbox(Rectangle box, std::vector<Rectangle> sub_boxes)
            : box_(box), sub_boxes_(sub_boxes){}

            hitbox(const hitbox& other) = default;
            hitbox(hitbox&& other) = default;

            hitbox& operator=(const hitbox& other) = default;
            hitbox& operator=(hitbox&& other) = default;
        public: // * methods
            bool check_collision(const hitbox& other);
            const Rectangle& get_box() const;
            Rectangle get_sub_box(size_t index);
            std::vector<Rectangle> get_sub_boxes();
            void update(Vector2 new_position);    
        private: // * methods and fields
            bool check_collision_box_sub_boxes(const Rectangle& box, const std::vector<Rectangle>& other_boxes);
            bool check_collision_sub_boxes(const std::vector<Rectangle>& boxes, const std::vector<Rectangle> other_boxes);
            Rectangle box_;
            std::vector<Rectangle> sub_boxes_;
    };

} // namespace hitbox

namespace hitbox_builders{
    hitbox::hitbox build_hitbox(Vector2 position, Vector2 frame);

    hitbox::hitbox build_cursor_hitbox(Vector2 position);
    hitbox::hitbox build_paw_mark_hitbox(Vector2 position);
    hitbox::hitbox build_dog_across_hitbox(Vector2 position);
    hitbox::hitbox build_gianluca_hitbox(Vector2 position);
    hitbox::hitbox build_lionel_hitbox(Vector2 position);

    hitbox::hitbox build_test_decoration_hitbox(Vector2 position);
    hitbox::hitbox build_bone_temple_hitbox(Vector2 position);
    hitbox::hitbox build_bottlebrush_tree_hitbox(Vector2 position);
    hitbox::hitbox build_brother_may_i_have_some_oats_hitbox(Vector2 position);
    hitbox::hitbox build_cherry_tomatoes_hitbox(Vector2 position);
    hitbox::hitbox build_conversation_pit_hitbox(Vector2 position);
    hitbox::hitbox build_daft_pug_hitbox(Vector2 hitbox);
    hitbox::hitbox build_dog_balloons_hitbox(Vector2 position);
    hitbox::hitbox build_sam_and_max_hitbox(Vector2 position);
    hitbox::hitbox build_javier_ceo_hitbox(Vector2 position);
    hitbox::hitbox build_gromit_plane_hitbox(Vector2 position);

    hitbox::hitbox build_dog_painting_hitbox(Vector2 position);
    hitbox::hitbox build_doggie_bags_hitbox(Vector2 position);
    hitbox::hitbox build_table_hitbox(Vector2 position);
    hitbox::hitbox build_food_counter_hitbox(Vector2 position);
    hitbox::hitbox build_dishwasher_hitbox(Vector2 position);
    hitbox::hitbox build_bush_hitbox(Vector2 position);
    hitbox::hitbox build_chopping_board_hitbox(Vector2 position);
    hitbox::hitbox build_espresso_station_hitbox(Vector2 position);
    hitbox::hitbox build_mini_fridge_hitbox(Vector2 position);
    hitbox::hitbox build_oven_hitbox(Vector2 position);
    hitbox::hitbox build_schmoov_brown_table_hitbox(Vector2 position);
    hitbox::hitbox build_eldritch_mushrooms_hitbox(Vector2 position);
    hitbox::hitbox build_ficus_lytra_hitbox(Vector2 position);
    hitbox::hitbox build_fire_hydrant_a_hitbox(Vector2 position);
    hitbox::hitbox build_fire_hydrant_b_hitbox(Vector2 position);
    hitbox::hitbox build_fire_hydrant_c_hitbox(Vector2 position);
    hitbox::hitbox build_frangipani_hitbox(Vector2 position);
    hitbox::hitbox build_galahs_hitbox(Vector2 position);
    hitbox::hitbox build_gargoyle_hitbox(Vector2 position);
    hitbox::hitbox build_george_arr_arr_martin_hitbox(Vector2 position);
    hitbox::hitbox build_husky_choir_hitbox(Vector2 position);
    hitbox::hitbox build_koi_pond_hitbox(Vector2 position);
    hitbox::hitbox build_lady_and_the_tramp_hitbox(Vector2 position);
    hitbox::hitbox build_le_poisson_steve_hitbox(Vector2 position);
    hitbox::hitbox build_monsterra_hitbox(Vector2 position);
    hitbox::hitbox build_pavlov_hitbox(Vector2 position);
    hitbox::hitbox build_pisa_dogs_hitbox(Vector2 position);
    hitbox::hitbox build_poker_table_hitbox(Vector2 position);
    hitbox::hitbox build_polish_cow_hitbox(Vector2 position);
    hitbox::hitbox build_remy_skating_hitbox(Vector2 position);
    hitbox::hitbox build_straw_cerberus_hitbox(Vector2 position);
    hitbox::hitbox build_the_bone_throne_hitbox(Vector2 position);
    hitbox::hitbox build_the_pawdcast_hitbox(Vector2 position);
    hitbox::hitbox build_thinking_cat_statue_hitbox(Vector2 position);
    hitbox::hitbox build_this_is_fine_dog_hitbox(Vector2 position);
    hitbox::hitbox build_tony_and_joe_hitbox(Vector2 position);
    hitbox::hitbox build_schmoov_cream_table_hitbox(Vector2 position);
    hitbox::hitbox build_schmoov_green_table_hitbox(Vector2 position);
    hitbox::hitbox build_schmoov_pink_table_hitbox(Vector2 position);
    hitbox::hitbox build_schmoov_red_table_hitbox(Vector2 position);
    hitbox::hitbox build_schmoov_yellow_table_hitbox(Vector2 position);
    hitbox::hitbox build_steel_food_counter_hitbox(Vector2 position);
    hitbox::hitbox build_stove_hitbox(Vector2 position);
    hitbox::hitbox build_food_hitbox(Vector2 position);
    hitbox::hitbox build_bird_hitbox(Vector2 position);
    hitbox::hitbox build_blueberries_hitbox(Vector2 position);
    hitbox::hitbox build_bone_biscuits_hitbox(Vector2 position);
    hitbox::hitbox build_bucket_of_pizzels_hitbox(Vector2 position);
    hitbox::hitbox build_bunnings_snag_hitbox(Vector2 position);
    hitbox::hitbox build_butter_hitbox(Vector2 position);
    hitbox::hitbox build_carbonara_hitbox(Vector2 position);
    hitbox::hitbox build_charpoocherie_board_hitbox(Vector2 position);
    hitbox::hitbox build_cutlets_hitbox(Vector2 position);
    hitbox::hitbox build_escargot_hitbox(Vector2 position);
    hitbox::hitbox build_espresso_hitbox(Vector2 position);
    hitbox::hitbox build_fish_and_a_ricecake_hitbox(Vector2 position);
    hitbox::hitbox build_haianese_chicken_hitbox(Vector2 position);
    hitbox::hitbox build_lasagna_hitbox(Vector2 position);
    hitbox::hitbox build_lemongrass_hitbox(Vector2 position);
    hitbox::hitbox build_pandoro_hitbox(Vector2 position);
    hitbox::hitbox build_pork_knuckles_hitbox(Vector2 position);
    hitbox::hitbox build_prozac_hitbox(Vector2 position);
    hitbox::hitbox build_pup_cup_hitbox(Vector2 position);
    hitbox::hitbox build_puppardelle_ragu_hitbox(Vector2 position);
    hitbox::hitbox build_risotto_hitbox(Vector2 position);
    hitbox::hitbox build_sandvich_hitbox(Vector2 position);
    hitbox::hitbox build_sausage_on_a_stick_hitbox(Vector2 position);
    hitbox::hitbox build_shishamo_hitbox(Vector2 position);
    hitbox::hitbox build_tiger_pie_hitbox(Vector2 position);
} // namespace hitbox_builders


#endif
