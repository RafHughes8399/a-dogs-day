#include "hitbox.h"
#include "config/config.h"

hitbox::hitbox hitbox_builders::build_hitbox(Vector2 position, float frame_width, float frame_height){
    return hitbox::hitbox(Rectangle{position.x, position.y, frame_width, frame_height});
}

hitbox::hitbox hitbox_builders::build_cursor_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::cursor_attributes[entity_config::attributes::frame_width],
        entity_config::cursor_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_paw_mark_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::paw_mark_attributes[entity_config::attributes::frame_width],
        entity_config::paw_mark_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_dog_across_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::khiri_across_attributes[entity_config::attributes::frame_width],
        entity_config::khiri_across_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_gianluca_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::gianluca_attributes[entity_config::attributes::frame_width],
        entity_config::gianluca_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_lionel_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::lionel_attributes[entity_config::attributes::frame_width],
        entity_config::lionel_attributes[entity_config::attributes::frame_height]);
}

hitbox::hitbox hitbox_builders::build_test_decoration_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::test_decoration_attributes[entity_config::attributes::frame_width],
        entity_config::test_decoration_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_gargoyle_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::gargoyle_decoration_attributes[entity_config::attributes::frame_width],
        entity_config::gargoyle_decoration_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_pavlov_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::pavlov_attributes[entity_config::attributes::frame_width],
    entity_config::pavlov_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_polish_cow_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::polish_cow_attributes[entity_config::attributes::frame_width],
    entity_config::polish_cow_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_poker_table_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::poker_table_attributes[entity_config::attributes::frame_width],
        entity_config::poker_table_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_dog_painting_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::dog_painting_attributes[entity_config::attributes::frame_width],
        entity_config::dog_painting_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_ficus_lytra_hitbox(Vector2 position){
    return build_hitbox(position, 
        entity_config::ficus_lytra_attributes[entity_config::attributes::frame_width], 
        entity_config::ficus_lytra_attributes[entity_config::attributes::frame_height] 
    );
}
hitbox::hitbox hitbox_builders::build_daft_pug_hitbox(Vector2 position){
    return build_hitbox(position, 
        entity_config::daft_pug_attributes[entity_config::attributes::frame_width], 
        entity_config::daft_pug_attributes[entity_config::attributes::frame_height] 
    );
}
    
hitbox::hitbox hitbox_builders::build_conversation_pit_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::conversation_pit_attributes[entity_config::attributes::frame_width], entity_config::conversation_pit_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_sam_and_max_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::sam_and_max_attributes[entity_config::attributes::frame_width], entity_config::sam_and_max_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_javier_ceo_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::javier_ceo_attributes[entity_config::attributes::frame_width], entity_config::javier_ceo_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_gromit_plane_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::gromit_plane_attributes[entity_config::attributes::frame_width], entity_config::gromit_plane_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_frangipani_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::frangipani_attributes[entity_config::attributes::frame_width],
        entity_config::frangipani_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_table_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::table_attributes[entity_config::attributes::frame_width],
        entity_config::table_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_food_counter_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::food_counter_attributes[entity_config::attributes::frame_width],
        entity_config::food_counter_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_dishwasher_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::dishwasher_attributes[entity_config::attributes::frame_width],
        entity_config::dishwasher_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_stove_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::stove_attributes[entity_config::attributes::frame_width],
        entity_config::stove_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_oven_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::oven_attributes[entity_config::attributes::frame_width],
        entity_config::oven_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_espresso_station_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::espresso_station_attributes[entity_config::attributes::frame_width],
        entity_config::espresso_station_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_mini_fridge_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::mini_fridge_attributes[entity_config::attributes::frame_width],
        entity_config::mini_fridge_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_bush_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::bush_attributes[entity_config::attributes::frame_width],
        entity_config::bush_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_chopping_board_hitbox(Vector2 position){
    return build_hitbox(position,
        entity_config::chopping_board_attributes[entity_config::attributes::frame_width],
        entity_config::chopping_board_attributes[entity_config::attributes::frame_height]);
}
hitbox::hitbox hitbox_builders::build_food_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::food_width, entity_config::food_height);
}
