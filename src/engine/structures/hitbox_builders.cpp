#include "hitbox.h"
#include "config/config.h"

hitbox::hitbox hitbox_builders::build_hitbox(Vector2 position, Vector2 frame){
    return hitbox::hitbox(Rectangle{position.x, position.y, frame.x, frame.y});
}

hitbox::hitbox hitbox_builders::build_cursor_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::cursor_frame);
}
hitbox::hitbox hitbox_builders::build_paw_mark_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::paw_mark_frame);
}
hitbox::hitbox hitbox_builders::build_dog_across_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::khiri_across_frame);
}
hitbox::hitbox hitbox_builders::build_gianluca_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::gianluca_frame);
}
hitbox::hitbox hitbox_builders::build_lionel_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::lionel_frame);
}

hitbox::hitbox hitbox_builders::build_test_decoration_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::test_decoration_frame);
}
hitbox::hitbox hitbox_builders::build_gargoyle_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::gargoyle_decoration_frame);
}
hitbox::hitbox hitbox_builders::build_pavlov_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::pavlov_frame);
}
hitbox::hitbox hitbox_builders::build_polish_cow_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::polish_cow_frame);
}
hitbox::hitbox hitbox_builders::build_poker_table_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::poker_table_frame);
}
hitbox::hitbox hitbox_builders::build_dog_painting_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::dog_painting_frame);
}
hitbox::hitbox hitbox_builders::build_ficus_lytra_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::ficus_lytra_frame);
}
hitbox::hitbox hitbox_builders::build_daft_pug_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::daft_pug_frame);
}
    
hitbox::hitbox hitbox_builders::build_conversation_pit_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::conversation_pit_frame);
}
hitbox::hitbox hitbox_builders::build_sam_and_max_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::sam_and_max_frame);
}
hitbox::hitbox hitbox_builders::build_javier_ceo_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::javier_ceo_frame);
}
hitbox::hitbox hitbox_builders::build_gromit_plane_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::gromit_plane_frame);
}
hitbox::hitbox hitbox_builders::build_frangipani_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::frangipani_frame);
}
hitbox::hitbox hitbox_builders::build_table_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::table_frame);
}
hitbox::hitbox hitbox_builders::build_food_counter_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::food_counter_frame);
}
hitbox::hitbox hitbox_builders::build_dishwasher_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::dishwasher_frame);
}
hitbox::hitbox hitbox_builders::build_stove_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::stove_frame);
}
hitbox::hitbox hitbox_builders::build_oven_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::oven_frame);
}
hitbox::hitbox hitbox_builders::build_espresso_station_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::espresso_station_frame);
}
hitbox::hitbox hitbox_builders::build_mini_fridge_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::mini_fridge_frame);
}
hitbox::hitbox hitbox_builders::build_bush_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::bush_frame);
}
hitbox::hitbox hitbox_builders::build_chopping_board_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::chopping_board_frame);
}
hitbox::hitbox hitbox_builders::build_food_hitbox(Vector2 position){
    return build_hitbox(position, {entity_config::food_width, entity_config::food_height});
}
