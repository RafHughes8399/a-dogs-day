#ifndef ANIMATION_CONFIG_H
#define ANIMATION_CONFIG_H

#include "config/dog_config.h"
namespace animation_config{
    // * sheet rows, one enum per dog sprite slot. indices 0 - shared_size are the
    // * same animation on every part, so a whole-body action plays with one index
    // * across all four slots; part-specific rows start at shared_size.
    // * index 0 is what a freshly built sprite shows - a sprite's active animation
    // * starts there - so it is the resting row on every part.
    enum shared{
        idle = 0,
        downward_dog,
        eating,
        walking,
        sitting,
        interacting,
        carrying,
        shared_size
    };
    namespace tail{
        enum tags{
            idle = shared::idle,
            downward_dog = shared::downward_dog,
            eating = shared::eating,
            walking = shared::walking,
            sitting = shared::sitting,
            interacting = shared::interacting,
            carrying = shared::carrying,
            wag = shared::shared_size,
            size
        };
    }
    namespace body{
        enum tags{
            idle = shared::idle,
            downward_dog = shared::downward_dog,
            eating = shared::eating,
            walking = shared::walking,
            sitting = shared::sitting,
            interacting = shared::interacting,
            carrying = shared::carrying,
            pawing = shared::shared_size,
            size
        };
    }
    namespace head{
        enum tags{
            idle = shared::idle,
            downward_dog = shared::downward_dog,
            eating = shared::eating,
            walking = shared::walking,
            sitting = shared::sitting,
            interacting = shared::interacting,
            carrying = shared::carrying,
            pinned_back = shared::shared_size,
            one_up,
            bouncing,
            size
        };
    }
    namespace face{
        enum tags{
            idle = shared::idle,
            downward_dog = shared::downward_dog,
            eating = shared::eating,
            walking = shared::walking,
            sitting = shared::sitting,
            interacting = shared::interacting,
            carrying = shared::carrying,
            sniffing = shared::shared_size,
            panting,
            licking,
            size
        };
    }
    namespace station{
        enum tags{
            idle = 0,
            active,
            size
        };
    }

    // *default animation
    inline const int base_row = 0;
    
    // * PLAY SPEEDS
    inline const int button_play_speeds = 1;
    inline constexpr int default_play_speed = 6;

    // * repeat
    inline const bool looped_animation = true;

    inline constexpr int idle_frames = 4;
    inline constexpr int idle_play_speed = 10;
    inline constexpr int downward_dog_frames = 6;
    inline constexpr int downward_dog_play_speed = default_play_speed;
    inline constexpr int eating_frames = 6;
    inline constexpr int eating_play_speed = default_play_speed;
    inline constexpr int walking_frames = 6;
    inline constexpr int walking_play_speed = default_play_speed;
    inline constexpr int sitting_frames = 3;
    inline constexpr int sitting_play_speed = 10;
    inline constexpr int interacting_frames = 5;
    inline constexpr int interacting_play_speed = default_play_speed;
    inline constexpr int carrying_frames = 6;
    inline constexpr int carrying_play_speed = default_play_speed;

    inline constexpr int head_pinned_back_frames = 2;
    inline constexpr int head_pinned_back_play_speed = 10;
    inline constexpr int head_one_up_frames = 2;
    inline constexpr int head_one_up_play_speed = 10;
    inline constexpr int head_bouncing_frames = 4;
    inline constexpr int head_bouncing_play_speed = default_play_speed;

    inline constexpr int face_sniffing_frames = 4;
    inline constexpr int face_sniffing_play_speed = default_play_speed;
    inline constexpr int face_panting_frames = 6;
    inline constexpr int face_panting_play_speed = 5;
    inline constexpr int face_licking_frames = 5;
    inline constexpr int face_licking_play_speed = default_play_speed;

    inline constexpr int body_pawing_frames = 4;
    inline constexpr int body_pawing_play_speed = default_play_speed;

    inline constexpr int tail_wag_frames = 4;
    inline constexpr int tail_wag_play_speed = 5;

    inline constexpr int static_frames = 1;
    inline constexpr int static_play_speed = 1;

    // * DOG ANIMATIONS * //

    // * COOK STATION ANIMATIONS * //

    // * BUTTON ANIMATIONS *//

    inline const int button_animations = 2;
    inline const int greyscale_button_animations = button_animations + 1;
    inline const int hover_frames = 1;
    inline const int hover_row = 1;


    inline const int click_frames = 1; // FOR NOW ART IS ONE BUT WILL UPDATE
    inline const int click_row = 2;
    
    inline const int greyscale_frames = 1;
    inline const int greyscale_row = 3; 
    // * FOOD ANIMATIONS * //
    inline const int food_animations  = 2;
    inline const int food_eaten_frames = 4;
    inline const int food_eaten_speed = dog_config::eating_duration_s / food_eaten_frames;
    inline const int eaten_row = 1;
    inline const int finished_row = 1;
    inline const int finished_frames = 1;
}
#endif
