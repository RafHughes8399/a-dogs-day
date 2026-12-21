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
    hitbox::hitbox build_hitbox(Vector2 position, float frame_width, float frame_height);

    hitbox::hitbox build_cursor_hitbox(Vector2 position);
    hitbox::hitbox build_paw_mark_hitbox(Vector2 position);
    hitbox::hitbox build_dog_across_hitbox(Vector2 position);
    hitbox::hitbox build_gianluca_hitbox(Vector2 position);
    hitbox::hitbox build_lionel_hitbox(Vector2 position);

    hitbox::hitbox build_test_decoration_hitbox(Vector2 position);
    hitbox::hitbox build_gargoyle_hitbox(Vector2 position);
    hitbox::hitbox build_pavlov_hitbox(Vector2 position);
    hitbox::hitbox build_polish_cow_hitbox(Vector2 position);
    hitbox::hitbox build_poker_table_hitbox(Vector2 position);
    hitbox::hitbox build_dog_painting_hitbox(Vector2 position);
    hitbox::hitbox build_daft_pug_hitbox(Vector2 hitbox);
    hitbox::hitbox build_conversation_pit_hitbox(Vector2 position);
    hitbox::hitbox build_sam_and_max_hitbox(Vector2 position);
    hitbox::hitbox build_javier_ceo_hitbox(Vector2 position);
    hitbox::hitbox build_gromit_plane_hitbox(Vector2 position);

    hitbox::hitbox build_ficus_lytra_hitbox(Vector2 position);
    hitbox::hitbox build_frangipani_hitbox(Vector2 position);
    hitbox::hitbox build_table_hitbox(Vector2 position);
    hitbox::hitbox build_food_counter_hitbox(Vector2 position);
    hitbox::hitbox build_dishwasher_hitbox(Vector2 position);
    hitbox::hitbox build_stove_hitbox(Vector2 position);
    hitbox::hitbox build_oven_hitbox(Vector2 position);
    hitbox::hitbox build_espresso_station_hitbox(Vector2 position);
    hitbox::hitbox build_mini_fridge_hitbox(Vector2 position);
    hitbox::hitbox build_bush_hitbox(Vector2 position);
    hitbox::hitbox build_chopping_board_hitbox(Vector2 position);
    hitbox::hitbox build_food_hitbox(Vector2 position);
} // namespace hitbox_builders


#endif
