/**
 *  file that handles animations from spritesheets
 *  
 *  author: raffa October 25
 */
#ifndef ANIMATION_H
#define ANIMATION_H

#include <vector>

#include "raglib.h"
#include "raylib.h"

namespace animation{
    class animation{
        public: // * constructor and op overloads
            ~animation() = default;
            animation(float frame_width, float frame_height, int row, int frames, int play_speed, bool repeat)
            : repeat_(repeat),
            frames_(frames), play_speed_(play_speed), row_(row), frame_(Rectangle{0.0f, frame_height * static_cast<float>(row), frame_width, frame_height}){
            }
            animation(const animation& other) = default;
            animation(animation&& other)= default;
                
            animation& operator=(const animation& other) = delete;
            animation& operator=(animation&& other) = delete;
        public: // * methods
            bool playing();
            const Rectangle& get_frame() const;
            int get_current_frame(); 
            int get_play_speed();
            int get_row();
            int num_frames();
            void advance(int frame);
            void goto_frame(const int frame);
            void next_frame(bool wrap = true);
            void pause();
            void play(bool repeat = true);
        private: // * methods and fields
        bool is_playing_ = false;
        bool repeat_;

        int current_frame_ = 0;
        // num frames in the animation (columns)
        const int frames_;
        int play_speed_;
        // the row this animation occupies on the sheet
        const int row_;
        // the frame of the sprite sheet
        Rectangle frame_;
    };
} // namespace name
namespace animation_builders{
    animation::animation build_animation(float frame_width, float frame_height, int row,
        int frames, int play_speed, bool repeat);
    // TODO eventually uncomment and integrate 
    /**
    animation::animation build_dog_idle_animation(float frame_width, float frame_height);
    animation::animation build_dog_downward_dog_animation(float frame_width, float frame_height);
    animation::animation build_dog_eating_animation(float frame_width, float frame_height);
    animation::animation build_dog_walking_animation(float frame_width, float frame_height);
    animation::animation build_dog_sitting_animation(float frame_width, float frame_height);
    animation::animation build_dog_interacting_animation(float frame_width, float frame_height);
    animation::animation build_dog_carrying_animation(float frame_width, float frame_height);

    animation::animation build_dog_head_pinned_back_animation(float frame_width, float frame_height);
    animation::animation build_dog_head_one_up_animation(float frame_width, float frame_height);
    animation::animation build_dog_head_bouncing_animation(float frame_width, float frame_height);
    
    animation::animation build_dog_face_sniffing_animation(float frame_width, float frame_height);
    animation::animation build_dog_face_panting_animation(float frame_width, float frame_height);
    animation::animation build_dog_face_licking_animation(float frame_width, float frame_height);
    
    animation::animation build_dog_body_pawing_animation(float frame_width, float frame_height);
    
    animation::animation build_dog_tail_wag_animation(float frame_width, float frame_height);
    
    std::vector<animation::animation> build_shared_dog_animations(float frame_width, float frame_height);
    std::vector<animation::animation> build_dog_head_animations(float frame_width, float frame_height);
    std::vector<animation::animation> build_dog_face_animations(float frame_width, float frame_height);
    std::vector<animation::animation> build_dog_body_animations(float frame_width, float frame_height);
    std::vector<animation::animation> build_dog_tail_animations(float frame_width, float frame_height);
    */
    animation::animation build_button_hover_animation(float frame_width, float frame_height);
    animation::animation build_button_click_animation(float frame_width, float frame_height);
    animation::animation build_button_greyscale_animation(float frame_width, float frame_height);
    std::vector<animation::animation> build_button_animations(float frame_width, float frame_height);
    std::vector<animation::animation> build_greyscale_button_animations(float frame_width, float frame_height);

    std::vector<animation::animation> build_food_animations(float frame_width, float frame_height);
    animation::animation build_food_eaten_animation(float frame_width, float frame_height);
}
#endif
