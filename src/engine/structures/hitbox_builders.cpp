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
hitbox::hitbox hitbox_builders::build_bone_temple_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::bone_temple_frame);
}
hitbox::hitbox hitbox_builders::build_bottlebrush_tree_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::bottlebrush_tree_frame);
}
hitbox::hitbox hitbox_builders::build_brother_may_i_have_some_oats_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::brother_may_i_have_some_oats_frame);
}
hitbox::hitbox hitbox_builders::build_cherry_tomatoes_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::cherry_tomatoes_frame);
}
hitbox::hitbox hitbox_builders::build_conversation_pit_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::conversation_pit_frame);
}
hitbox::hitbox hitbox_builders::build_daft_pug_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::daft_pug_frame);
}
hitbox::hitbox hitbox_builders::build_dog_balloons_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::dog_balloons_frame);
}
    
hitbox::hitbox hitbox_builders::build_dog_painting_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::dog_painting_frame);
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
hitbox::hitbox hitbox_builders::build_doggie_bags_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::doggie_bags_frame);
}
hitbox::hitbox hitbox_builders::build_eldritch_mushrooms_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::eldritch_mushrooms_frame);
}
hitbox::hitbox hitbox_builders::build_ficus_lytra_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::ficus_lytra_frame);
}
hitbox::hitbox hitbox_builders::build_fire_hydrant_a_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::fire_hydrant_a_frame);
}
hitbox::hitbox hitbox_builders::build_fire_hydrant_b_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::fire_hydrant_b_frame);
}
hitbox::hitbox hitbox_builders::build_fire_hydrant_c_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::fire_hydrant_c_frame);
}
hitbox::hitbox hitbox_builders::build_frangipani_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::frangipani_frame);
}
hitbox::hitbox hitbox_builders::build_galahs_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::galahs_frame);
}
hitbox::hitbox hitbox_builders::build_gargoyle_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::gargoyle_decoration_frame);
}
hitbox::hitbox hitbox_builders::build_george_arr_arr_martin_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::george_arr_arr_martin_frame);
}
hitbox::hitbox hitbox_builders::build_husky_choir_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::husky_choir_frame);
}
hitbox::hitbox hitbox_builders::build_koi_pond_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::koi_pond_frame);
}
hitbox::hitbox hitbox_builders::build_lady_and_the_tramp_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::lady_and_the_tramp_frame);
}
hitbox::hitbox hitbox_builders::build_le_poisson_steve_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::le_poisson_steve_frame);
}
hitbox::hitbox hitbox_builders::build_monsterra_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::monsterra_frame);
}
hitbox::hitbox hitbox_builders::build_pavlov_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::pavlov_frame);
}
hitbox::hitbox hitbox_builders::build_pisa_dogs_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::pisa_dogs_frame);
}
hitbox::hitbox hitbox_builders::build_poker_table_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::poker_table_frame);
}
hitbox::hitbox hitbox_builders::build_polish_cow_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::polish_cow_frame);
}
hitbox::hitbox hitbox_builders::build_remy_skating_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::remy_skating_frame);
}
hitbox::hitbox hitbox_builders::build_straw_cerberus_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::straw_cerberus_frame);
}
hitbox::hitbox hitbox_builders::build_the_bone_throne_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::the_bone_throne_frame);
}
hitbox::hitbox hitbox_builders::build_the_pawdcast_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::the_pawdcast_frame);
}
hitbox::hitbox hitbox_builders::build_thinking_cat_statue_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::thinking_cat_statue_frame);
}
hitbox::hitbox hitbox_builders::build_this_is_fine_dog_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::this_is_fine_dog_frame);
}
hitbox::hitbox hitbox_builders::build_tony_and_joe_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::tony_and_joe_frame);
}
hitbox::hitbox hitbox_builders::build_table_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::table_frame);
}
hitbox::hitbox hitbox_builders::build_bush_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::bush_frame);
}
hitbox::hitbox hitbox_builders::build_chopping_board_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::chopping_board_frame);
}
hitbox::hitbox hitbox_builders::build_espresso_station_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::espresso_station_frame);
}
hitbox::hitbox hitbox_builders::build_mini_fridge_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::mini_fridge_frame);
}
hitbox::hitbox hitbox_builders::build_oven_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::oven_frame);
}
hitbox::hitbox hitbox_builders::build_schmoov_brown_table_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::schmoov_brown_table_frame);
}
hitbox::hitbox hitbox_builders::build_schmoov_cream_table_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::schmoov_cream_table_frame);
}
hitbox::hitbox hitbox_builders::build_food_counter_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::food_counter_frame);
}
hitbox::hitbox hitbox_builders::build_dishwasher_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::dishwasher_frame);
}
hitbox::hitbox hitbox_builders::build_schmoov_green_table_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::schmoov_green_table_frame);
}
hitbox::hitbox hitbox_builders::build_schmoov_pink_table_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::schmoov_pink_table_frame);
}
hitbox::hitbox hitbox_builders::build_schmoov_red_table_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::schmoov_red_table_frame);
}
hitbox::hitbox hitbox_builders::build_schmoov_yellow_table_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::schmoov_yellow_table_frame);
}
hitbox::hitbox hitbox_builders::build_steel_food_counter_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::steel_food_counter_frame);
}
hitbox::hitbox hitbox_builders::build_stove_hitbox(Vector2 position){
    return build_hitbox(position, entity_config::stove_frame);
}
hitbox::hitbox hitbox_builders::build_food_hitbox(Vector2 position){
    return build_hitbox(position, {entity_config::food_width, entity_config::food_height});
}
hitbox::hitbox hitbox_builders::build_bird_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_blueberries_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_bone_biscuits_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_bucket_of_pizzels_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_bunnings_snag_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_butter_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_carbonara_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_charpoocherie_board_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_cutlets_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_escargot_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_espresso_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_fish_and_a_ricecake_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_haianese_chicken_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_lasagna_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_lemongrass_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_pandoro_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_pork_knuckles_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_prozac_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_pup_cup_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_puppardelle_ragu_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_risotto_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_sandvich_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_sausage_on_a_stick_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_shishamo_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
hitbox::hitbox hitbox_builders::build_tiger_pie_hitbox(Vector2 position){
    return build_food_hitbox(position);
}
