#ifndef ENTITY_CONFIG_H
#define ENTITY_CONFIG_H

#include "animation_config.h"
#include "cafe_config.h"
#include "config/cafe_config.h"
#include "raylib.h"
#include "raymath.h"

namespace entity_config{
    enum selectable_kinds{
        player_dog_kind = 0,
        decoration_kind,
        station_kind,
        customer_dog_kind,
        waiter_dog_kind,
        selectable_kinds_size
    };

    enum customers{
        bottomley_potts = 0,
        butch,
        hairy_maclary,
        ivy,
        jacques,
        minnie,
        molly,
        muffin_mclay,
        peg,
        saba,
        schnitzel_von_krum,
        snoopette,
        sookie,
        sprinkle,
        tex,
        zadie,
        customers_size
    };
    enum special_customers{
        garfield = customers_size,
        cumulative_customers_size
    };
    enum waiters{
        belle = 0,
        boris,
        gianluca,
        gianmarco,
        lionel,
        maxine,
        rox,
        ruby,
        waiters_size
    };
    enum stations{
        bush = 0,
        chopping_board,
        dining_table,
        espresso_station,
        mini_fridge,
        oven,
        schmoov_brown_table,
        schmoov_cream_table,
        schmoov_green_table,
        schmoov_pink_table,
        schmoov_red_table,
        schmoov_yellow_table,
        steel_food_counter,
        stove,
        test_table,
        tiled_table,
        tiled_table_blue,
        tiled_table_green,
        tiled_table_orange,
        tiled_table_red,
        wooden_food_counter,
        stations_size
    };
    inline bool is_table_station(size_t station){
        switch(station){
            case dining_table:
            case schmoov_brown_table:
            case schmoov_cream_table:
            case schmoov_green_table:
            case schmoov_pink_table:
            case schmoov_red_table:
            case schmoov_yellow_table:
            case test_table:
            case tiled_table:
            case tiled_table_blue:
            case tiled_table_green:
            case tiled_table_orange:
            case tiled_table_red:
                return true;
            default:
                return false;
        }
    }
    inline bool is_counter_station(size_t station){
        switch(station){
            case steel_food_counter:
            case wooden_food_counter:
                return true;
            default:
                return false;
        }
    }
    inline bool is_cooking_station(size_t station){
        switch(station){
            case bush:
            case chopping_board:
            case espresso_station:
            case mini_fridge:
            case oven:
            case stove:
                return true;
            default:
                return false;
        }
    }
    enum foods{
        bird = 0,
        blueberries,
        bone_biscuits,
        bucket_of_pizzels,
        bunnings_snag,
        butter,
        carbonara,
        charpoocherie_board,
        cutlets,
        escargot,
        espresso,
        fish_and_a_ricecake,
        haianese_chicken,
        lasagna,
        lemongrass,
        pandoro,
        pork_knuckles,
        prozac,
        pup_cup,
        puppardelle_ragu,
        risotto,
        sandvich,
        sausage_on_a_stick,
        shishamo,
        tiger_pie,
        foods_size
    };
    enum decorations{
        test_decoration = 0,
        bone_temple,
        bottlebrush_tree,
        brother_may_i_have_some_oats,
        cherry_tomatoes,
        conversation_pit,
        daft_pug,
        dog_balloons,
        dog_painting,
        doggie_bags,
        eldritch_mushrooms,
        ficus_lytra,
        fire_hydrant_a,
        fire_hydrant_b,
        fire_hyrandt_c,
        frangipani,
        galahs,
        gargoyle,
        george_arr_arr_martin,
        husky_choir,
        koi_pond,
        lady_and_the_tramp,
        le_poisson_steve,
        monsterra,
        pavlov,
        pisa_dogs,
        poker_table,
        polish_cow,
        remy_skating,
        straw_cerberus,
        the_bone_throne,
        the_pawdcast,
        thinking_cat_statue,
        this_is_fine_dog,
        tony_and_joe,
        decorations_size
    };
    enum item_categories{
        decoration_category = 0,
        station_category,
        waiter_category,
        customer_category,
        item_categories_size
    };
    enum counter_sprite_slots{
        counter_body = 0,
        counter_food,
        counter_sprite_slots_size
    };
    enum dog_sprite_slots{
        dog_body = 0,
        dog_tail,
        dog_head,
        dog_face,
        dog_sprite_slots_size
    };
    enum dog_part_directions{
        dog_part_left = 0,
        dog_part_right,
        dog_part_directions_size
    };
    inline const char* player_dog_debug_id_prefix = "pd_";
    inline const char* customer_dog_debug_id_prefix = "cd_";
    inline const char* npc_dog_debug_id_prefix = "npc_";
    inline const char* cursor_debug_id_prefix = "cursor_";
    inline const char* paw_mark_debug_id_prefix = "paw_";
    inline const char* decoration_debug_id_prefix = "dec_";
    inline const char* table_debug_id_prefix = "tbl_";
    inline const char* food_counter_debug_id_prefix = "fc_";
    inline const char* food_debug_id_prefix = "food_";
    inline const char* waiter_dog_debug_id_prefix = "wd_";
    inline const char* dishwasher_dog_debug_id_prefix = "dwd_";
    inline const char* dishwasher_debug_id_prefix = "dw_";

    // * authored in left-facing space; the right-facing sprite mirrors x across
    // * the dog's across width. offset is measured from the left edge of the across width.
    struct dog_part{
        public: // * methods and fields
        Vector2 frame;
        Vector2 offset;
        const char* left_path;
        const char* right_path;
    };

    // file paths
    // * ------------------------ ENVIRONMENT AND CURSOR PATHS --------------------------------------- *//
    inline const char* background_path = "../sprites/background.png" ;
    inline const char* cursor_path = "../sprites/cursor.png";
    inline const char* paw_mark_path = "../sprites/paw_mark.png";

    // * ------------------------ PLAYER DOG PATHS  --------------------------------------- *//
    inline const char* khiri_left_path = "../sprites/khiri_left.png";
    inline const char* khiri_right_path = "../sprites/khiri_right.png";
    inline const char* khiri_head_left_path = "../sprites/player-dogs/khiri-left-head.png";
    inline const char* khiri_head_right_path = "../sprites/player-dogs/khiri-right-head.png";
    inline const char* khiri_face_left_path = "../sprites/player-dogs/khiri-left-face.png";
    inline const char* khiri_face_right_path = "../sprites/player-dogs/khiri-right-face.png";
    inline const char* khiri_body_left_path = "../sprites/player-dogs/khiri-left-body.png";
    inline const char* khiri_body_right_path = "../sprites/player-dogs/khiri-right-body.png";
    inline const char* khiri_tail_left_path = "../sprites/player-dogs/khiri-left-tail.png";
    inline const char* khiri_tail_right_path = "../sprites/player-dogs/khiri-right-tail.png";

    inline const char* khiri_left_outline_path = "../sprites/khiri_left_outline.png";
    inline const char* khiri_right_outline_path = "../sprites/khiri_right_outline.png";

    inline const char* mack_left_path = "../sprites/mack_left.png";
    inline const char* mack_right_path = "../sprites/mack_right.png";
    inline const char* mack_head_left_path = "../sprites/player-dogs/mack-left-head.png";
    inline const char* mack_head_right_path = "../sprites/player-dogs/mack-right-head.png";
    inline const char* mack_face_left_path = "../sprites/player-dogs/mack-left-face.png";
    inline const char* mack_face_right_path = "../sprites/player-dogs/mack-right-face.png";
    inline const char* mack_body_left_path = "../sprites/player-dogs/mack-left-body.png";
    inline const char* mack_body_right_path = "../sprites/player-dogs/mack-right-body.png";
    inline const char* mack_tail_left_path = "../sprites/player-dogs/mack-left-tail.png";
    inline const char* mack_tail_right_path = "../sprites/player-dogs/mack-right-tail.png";

    inline const char* mack_left_outline_path = "../sprites/mack_left_outline.png";
    inline const char* mack_right_outline_path = "../sprites/mack_right_outline.png";

    // * ------------------------ WAITER DOG PATHS --------------------------------------- *//
    inline const char* gianluca_left_path = "../sprites/gianluca-left.png";
    inline const char* gianluca_right_path = "../sprites/gianluca-right.png";
    inline const char* gianluca_head_left_path = "../sprites/player-dogs/gianluca-left-head.png";
    inline const char* gianluca_head_right_path = "../sprites/player-dogs/gianluca-right-head.png";
    inline const char* gianluca_face_left_path = "../sprites/player-dogs/gianluca-left-face.png";
    inline const char* gianluca_face_right_path = "../sprites/player-dogs/gianluca-right-face.png";
    inline const char* gianluca_body_left_path = "../sprites/player-dogs/gianluca-left-body.png";
    inline const char* gianluca_body_right_path = "../sprites/player-dogs/gianluca-right-body.png";
    inline const char* gianluca_tail_left_path = "../sprites/player-dogs/gianluca-left-tail.png";
    inline const char* gianluca_tail_right_path = "../sprites/player-dogs/gianluca-right-tail.png";
    inline const char* lionel_left_path = "../sprites/lionel-left.png";
    inline const char* lionel_right_path = "../sprites/lionel-right.png";
    inline const char* lionel_head_left_path = "../sprites/player-dogs/lionel-left-head.png";
    inline const char* lionel_head_right_path = "../sprites/player-dogs/lionel-right-head.png";
    inline const char* lionel_face_left_path = "../sprites/player-dogs/lionel-left-face.png";
    inline const char* lionel_face_right_path = "../sprites/player-dogs/lionel-right-face.png";
    inline const char* lionel_body_left_path = "../sprites/player-dogs/lionel-left-body.png";
    inline const char* lionel_body_right_path = "../sprites/player-dogs/lionel-right-body.png";
    inline const char* lionel_tail_left_path = "../sprites/player-dogs/lionel-left-tail.png";
    inline const char* lionel_tail_right_path = "../sprites/player-dogs/lionel-right-tail.png";

    // * ------------------------ DECORATION PATHS --------------------------------------- *//
    inline const char* conversation_pit_path = "../sprites/conversation-pit.png";
    inline const char* javier_ceo_path = "../sprites/javier-ceo.png";
    inline const char* sam_and_max_path = "../sprites/sam-and-max.png";
    inline const char* gromit_plane_path = "../sprites/gromit-plane.png";
    inline const char* daft_pug_path = "../sprites/daft-pug.png";
    inline const char* dog_painting_decoration_path = "../sprites/one-dog-goes-this-way.png";
    inline const char* ficus_lytra_decoration_path = "../sprites/plants/ficus-lytra.png";
    inline const char* frangipani_decoration_path = "../sprites/plants/frangipani.png";
    inline const char* gargoyle_void_decoration_path = "../sprites/gargoyle-void.png";
    inline const char* gargoyle_sick_of_it_decoration_path = "../sprites/gargoyle_sick_of_it.png";
    inline const char* polish_cow_path = "../sprites/polish-cow.png";
    inline const char* pavlov_path = "../sprites/pavlov.png";
    inline const char* poker_table_decoration_path = "../sprites/dog-poker.png";
    inline const char* test_decoration_path ="../sprites/test_decoration.png";

    // * ------------------------ STATION PATHS --------------------------------------- *//
    inline const char* dining_table_station_path = "../sprites/dining-table.png";
    inline const char* tiled_table_station_path ="../sprites/tiled-table.png";
    inline const char* tiled_table_test_path ="../sprites/tiled-table-test.png";
    inline const char* tiled_table_orange_path = "../sprites/tiled-table_733a02.png";
    inline const char* tiled_table_red_path = "../sprites/tiled-table_630802.png";
    inline const char* tiled_table_green_path = "../sprites/tiled-table_1a2f03.png";
    inline const char* tiled_table_blue_path = "../sprites/tiled-table_032b59.png";
    inline const char* food_counter_station_path = "../sprites/wooden-counter.png";
    inline const char* stove_station_path = "../sprites/stove.png";
    inline const char* oven_station_path = "../sprites/oven.png";
    inline const char* espresso_station_path = "../sprites/espresso-station.png";
    inline const char* mini_fridge_station_path = "../sprites/mini-fridge.png";
    inline const char* bush_station_path = "../sprites/bush.png";
    inline const char* chopping_board_station_path = "../sprites/chopping-board.png";

    // * ------------------------ FOOD PATHS --------------------------------------- *//
    inline const char* lasagna_food_path = "../sprites/recipes/lasagna.png";
    inline const char* espresso_food_path = "../sprites/recipes/espresso.png";
    inline const char* cutlets_food_path = "../sprites/recipes/cutlets.png";
    inline const char* mutton_food_path = "../sprites/recipes/mutton.png"; // TODO art not made yet
    inline const char* muttoff_food_path = "../sprites/recipes/muttoff.png"; // TODO art not made yet
    inline const char* prozac_food_path = "../sprites/recipes/prozac.png"; // TODO art not made yet
    inline const char* escargot_food_path = "../sprites/recipes/escargot.png"; // TODO art not made yet
    inline const char* tiger_pie_food_path = "../sprites/recipes/tiger-pie.png";
    inline const char* sandvich_food_path = "../sprites/recipes/sandvich.png";
    inline const char* blueberries_food_path = "../sprites/recipes/blueberries.png";

    inline const float station_width = level_config::edge_weight * 1.5f;
    inline const float station_height = level_config::edge_weight * 1.5f;
    inline const float food_width = level_config::edge_weight * 0.6f;
    inline const float food_height = level_config::edge_weight * 0.6f;

    inline const float food_frame_size = 42.0f;
    // where stored food is drawn relative to the counter origin, centred on the counter.
    inline const Vector2 food_draw_offset = {(station_width - food_frame_size) * 0.5f, (station_height - food_frame_size) * 0.5f};
    inline const Vector2 food_carry_offset = {level_config::edge_weight * 0.25f, 0.0f};

    inline const Vector2 background_frame = {level_config::world_x, level_config::world_y};
    inline const Vector2 cursor_frame = {25.0f, 25.0f};
    inline const Vector2 paw_mark_frame = {20.0f, 20.0f};
    inline const Vector2 khiri_across_frame = {level_config::edge_weight * 2.0f, level_config::edge_weight * 0.75f}; // TODO update values (25 / 8 / 26)
    inline const Vector2 mack_across_frame = {level_config::edge_weight * 2.0f, level_config::edge_weight * 0.75f}; // TODO update values (25 / 8 / 26)
    inline const Vector2 gianluca_frame = {level_config::edge_weight * 2.25f, level_config::edge_weight * 0.91f};
    inline const Vector2 lionel_frame = {level_config::edge_weight * 1.75f, level_config::edge_weight * 0.75f};

    // TODO (06 / 09 / 26) placeholder splits - advancing widths sum to the matching
    // across width, but the proportions are guesses pending the part art
    inline const float placeholder_x = level_config::edge_weight;
    inline const float placeholder_y = level_config::edge_weight;
    inline const Vector2 khiri_head_frame = {30.0f, 48.0f};
    inline const Vector2 khiri_face_frame = {level_config::edge_weight * 0.35f, level_config::edge_weight * 0.30f};
    inline const Vector2 khiri_body_frame = {87.0f, 48.0f};
    inline const Vector2 khiri_tail_frame = {16.0f, 48.0f};

    inline const Vector2 mack_head_frame = {31.0f, 48.0f};
    inline const Vector2 mack_face_frame = {level_config::edge_weight * 0.35f, level_config::edge_weight * 0.30f};
    inline const Vector2 mack_body_frame = {90.0f, 48.0f};
    inline const Vector2 mack_tail_frame = {13.0f, 48.0f};

    inline const Vector2 gianluca_head_frame = {27.0f, 58.0f};
    inline const Vector2 gianluca_face_frame = {level_config::edge_weight * 0.40f, level_config::edge_weight * 0.35f};
    inline const Vector2 gianluca_body_frame = {110.0f, 58.0f};
    inline const Vector2 gianluca_tail_frame = {4.0f, 58.0f};

    inline const Vector2 lionel_head_frame = {35.0f, 48.0f};
    inline const Vector2 lionel_face_frame = {level_config::edge_weight * 0.30f, level_config::edge_weight * 0.30f};
    inline const Vector2 lionel_body_frame = {90.0f, 48.0f};
    inline const Vector2 lionel_tail_frame = {6.0f, 48.0f};

    inline const dog_part khiri_parts[dog_sprite_slots_size] = {
        {khiri_body_frame, Vector2{26.0f, 0.0f}, khiri_body_left_path, khiri_body_right_path},
        {khiri_tail_frame, Vector2{110.0f, 0.0f}, khiri_tail_left_path, khiri_tail_right_path},
        {khiri_head_frame, Vector2{0.0f, -14.0f}, khiri_head_left_path, khiri_head_right_path},
        {khiri_face_frame, Vector2{level_config::edge_weight * 0.15f, level_config::edge_weight * 0.15f}, khiri_face_left_path, khiri_face_right_path}};

    inline const dog_part mack_parts[dog_sprite_slots_size] = {
        {mack_body_frame, Vector2{21.0f, 0.0f}, mack_body_left_path, mack_body_right_path},
        {mack_tail_frame, Vector2{112.0f, 0.0f}, mack_tail_left_path, mack_tail_right_path},
        {mack_head_frame, Vector2{0.0f, 0.0f}, mack_head_left_path, mack_head_right_path},
        {mack_face_frame, Vector2{level_config::edge_weight * 0.15f, level_config::edge_weight * 0.15f}, mack_face_left_path, mack_face_right_path}};

    inline const dog_part gianluca_parts[dog_sprite_slots_size] = {
        {gianluca_body_frame, Vector2{0.0f, 0.0f}, gianluca_body_left_path, gianluca_body_right_path},
        {gianluca_tail_frame, Vector2{140.0f, 0.0f}, gianluca_tail_left_path, gianluca_tail_right_path},
        {gianluca_head_frame, Vector2{0.0f, 0.0f}, gianluca_head_left_path, gianluca_head_right_path},
        {gianluca_face_frame, Vector2{level_config::edge_weight * 0.18f, level_config::edge_weight * 0.18f}, gianluca_face_left_path, gianluca_face_right_path}};

    inline const dog_part lionel_parts[dog_sprite_slots_size] = {
        {lionel_body_frame, Vector2{16.0f, 0.0f}, lionel_body_left_path, lionel_body_right_path},
        {lionel_tail_frame, Vector2{105.0f, 0.0f}, lionel_tail_left_path, lionel_tail_right_path},
        {lionel_head_frame, Vector2{0.0f, 0.0f}, lionel_head_left_path, lionel_head_right_path},
        {lionel_face_frame, Vector2{level_config::edge_weight * 0.12f, level_config::edge_weight * 0.15f}, lionel_face_left_path, lionel_face_right_path}};

    
    inline const Vector2 test_decoration_frame = {40.0f, level_config::edge_weight * 1.5f};  // TODO update values (25 / 8 / 26)
    inline const Vector2 bone_temple_frame = {placeholder_x, placeholder_y};
    inline const Vector2 bottlebrush_tree_frame = {placeholder_x, placeholder_y};
    inline const Vector2 brother_may_i_have_some_oats_frame = {placeholder_x, placeholder_y};
    inline const Vector2 cherry_tomatoes_frame = {placeholder_x, placeholder_y};
    inline const Vector2 conversation_pit_frame = {level_config::edge_weight * 3.625f, level_config::edge_weight *  3.84375f};
    inline const Vector2 daft_pug_frame = {244.0f, 190.0f};
    inline const Vector2 dog_balloons_frame = {placeholder_x, placeholder_y};
    inline const Vector2 dog_painting_frame = {level_config::edge_weight * 2, level_config::edge_weight * 2.25f}; // TODO update values (24/08/26)
    inline const Vector2 gromit_plane_frame = {40.0f, level_config::edge_weight * 1.5f};
    inline const Vector2 javier_ceo_frame = {40.0f, level_config::edge_weight * 1.5f};
    inline const Vector2 sam_and_max_frame = {40.0f, level_config::edge_weight * 1.5f};
    inline const Vector2 doggie_bags_frame = {placeholder_x, placeholder_y};
    inline const Vector2 table_frame = {station_width, station_height};
    inline const Vector2 bush_frame = {station_width, station_height};
    inline const Vector2 chopping_board_frame = {station_width, station_height};

    inline const Vector2 food_counter_frame = {station_width, station_height};
    inline const Vector2 dishwasher_frame = {station_width, station_height};
    inline const Vector2 dining_table_frame = {station_width, station_height};
    inline const Vector2 espresso_station_frame = {station_width, station_height};
    inline const Vector2 mini_fridge_frame = {station_width, station_height};
    inline const Vector2 oven_frame = {station_width, station_height};
    inline const Vector2 schmoov_brown_table_frame = {placeholder_x, placeholder_y};
    inline const Vector2 schmoov_cream_table_frame = {placeholder_x, placeholder_y};

    // food is a small one-tile entity; it reuses the test_decoration texture for now.
    inline const Vector2 test_food_frame = {level_config::edge_weight, level_config::edge_weight};
    inline const Vector2 food_frame = {food_frame_size, food_frame_size};


    inline const Vector2 eldritch_mushrooms_frame = {placeholder_x, placeholder_y};
    inline const Vector2 ficus_lytra_frame = {level_config::edge_weight * 1.125f, level_config::edge_weight * 2.625f};
    inline const Vector2 fire_hydrant_a_frame = {placeholder_x, placeholder_y};
    inline const Vector2 fire_hydrant_b_frame = {placeholder_x, placeholder_y};
    inline const Vector2 fire_hydrant_c_frame = {placeholder_x, placeholder_y};
    inline const Vector2 frangipani_frame = {level_config::edge_weight *  1.96875f, level_config::edge_weight * 2.625f}; // TODO update values once exported
    inline const Vector2 galahs_frame = {placeholder_x, placeholder_y};
    inline const Vector2 gargoyle_decoration_frame = {40.0f, level_config::edge_weight * 1.5f};
    inline const Vector2 george_arr_arr_martin_frame = {placeholder_x, placeholder_y};
    inline const Vector2 husky_choir_frame = {placeholder_x, placeholder_y};
    inline const Vector2 koi_pond_frame = {placeholder_x, placeholder_y};
    inline const Vector2 lady_and_the_tramp_frame = {placeholder_x, placeholder_y};
    inline const Vector2 le_poisson_steve_frame = {placeholder_x, placeholder_y};
    inline const Vector2 monsterra_frame = {placeholder_x, placeholder_y};
    inline const Vector2 pavlov_frame = {level_config::edge_weight * 1.5f, level_config::edge_weight * 2.75f}; // TODO update values (24/08/26)
    inline const Vector2 pisa_dogs_frame = {placeholder_x, placeholder_y};
    inline const Vector2 poker_table_frame = {level_config::edge_weight * 5, level_config::edge_weight * 3}; // TODO update values (24/08/26)
    inline const Vector2 polish_cow_frame = {level_config::edge_weight * 2.03125f, level_config::edge_weight * 2.34375f};
    inline const Vector2 remy_skating_frame = {placeholder_x, placeholder_y};
    inline const Vector2 straw_cerberus_frame = {placeholder_x, placeholder_y};
    inline const Vector2 the_bone_throne_frame = {placeholder_x, placeholder_y};
    inline const Vector2 the_pawdcast_frame = {placeholder_x, placeholder_y};
    inline const Vector2 thinking_cat_statue_frame = {placeholder_x, placeholder_y};
    inline const Vector2 this_is_fine_dog_frame = {placeholder_x, placeholder_y};
    inline const Vector2 tony_and_joe_frame = {placeholder_x, placeholder_y};
    inline const Vector2 schmoov_green_table_frame = {placeholder_x, placeholder_y};
    inline const Vector2 schmoov_pink_table_frame = {placeholder_x, placeholder_y};
    inline const Vector2 schmoov_red_table_frame = {placeholder_x, placeholder_y};
    inline const Vector2 schmoov_yellow_table_frame = {placeholder_x, placeholder_y};
    inline const Vector2 steel_food_counter_frame = {placeholder_x, placeholder_y};
    inline const Vector2 stove_frame = {station_width, station_height};
    inline const Vector2 tiled_table_frame = {station_width, station_height};

    inline const Vector2 station_slot_left  = Vector2Zero();
    inline const Vector2 station_slot_right = Vector2Zero();

    inline const float station_reach = level_config::edge_weight * 0.5f;

    inline const int table_storage_capacity = 1;
    inline const int counter_storage_capcity = 999;
}
#endif
