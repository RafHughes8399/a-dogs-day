#ifndef ENTITY_H
#define ENTITY_H

#include "config/config.h"
#include "config/game_config.h"
#include "events.h"
#include "events_interface.h"
#include "hitbox.h"
#include "recipe.hpp"
#include "sprite.h"
#include "raylib.h"
#include "debug_log_interface.h"
#include "query_interface.h"
#include "queries.h"
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <queue>

#include "component.h"
// TODO (25 / 8 / 26) RENAME AFFTER REFACTOR IS COMPLETE, THIS IS TEMPOARARY WHILE THE REFFACTOR IS BEING INTERGRATED
namespace ecs_entities {
    //**
    // need builders for the following
    // * player dogs [khiri and mack]
    // * npc dogs [customers and waiters]
    // * the cursor [cursor and paw mark]
    // * decorations [tables, counters, stations]
    // * food  */
    // ! dog builders and destroyers
    void build_player(size_t player_id, size_t cursor_id);
    void build_dog(size_t id, Vector2 position,
        const std::vector<std::vector<sprite::sprite>>& sprites, hitbox::hitbox dog_hitbox,
        size_t kind, float reach, state_machine::state_machine machine);
        void build_khiri(size_t id);
        void build_mack(size_t id);

    void build_customer_dog(size_t id, Vector2 position,
        const std::vector<std::vector<sprite::sprite>>& sprites, hitbox::hitbox customer_hitbox);
        void build_bottomley_potts(size_t id, Vector2 position);
        void build_butch(size_t id, Vector2 position);
        void build_hairy_maclary(size_t id, Vector2 position);
        void build_ivy(size_t id, Vector2 position);
        void build_jacques(size_t id, Vector2 position);
        void build_minnie(size_t id, Vector2 position);
        void build_molly(size_t id, Vector2 position);
        void build_muffin_mclay(size_t id, Vector2 position);
        void build_peg(size_t id, Vector2 position);
        void build_saba(size_t id, Vector2 position);
        void build_schnitzel_von_krum(size_t id, Vector2 position);
        void build_sookie(size_t id, Vector2 position);
        void build_snoopette(size_t id, Vector2 position);
        void build_sprinkle(size_t id, Vector2 position);
        void build_tex(size_t id, Vector2 position);
        void build_zadie(size_t id, Vector2 position);
        void build_garfield(size_t id, Vector2 position);
        //**

        // .
        // .
        // .
        // build duck_hunt_dog();

        //  */

    void build_waiter_dog(size_t id, Vector2 position,
        const std::vector<std::vector<sprite::sprite>>& sprites, hitbox::hitbox waiter_hitbox);
    //**
    // build_saba()
    //  */
        void build_belle(size_t id, Vector2 position);
        void build_boris(size_t id, Vector2 position);
        void build_gianluca(size_t id, Vector2 position);
        void build_gianmarco(size_t id, Vector2 position);
        void build_lionel(size_t id, Vector2 position);
        void build_maxine(size_t id, Vector2 position);
        void build_rox(size_t id , Vector2 position);
        void build_ruby(size_t id, Vector2 position);
    void build_cursor(size_t id);

    void build_decoration(size_t id, Vector2 position,
        sprite::sprite decoration_sprite, hitbox::hitbox decoration_hitbox, size_t decoration_id);
        void build_test_decoration(size_t id, Vector2 position);
        void build_bone_temple(size_t id, Vector2 position);
        void build_bottlebrush_tree(size_t id, Vector2 position);
        void build_brother_may_i_have_some_oats(size_t id, Vector2 position);
        void build_cherry_tomatoes(size_t id, Vector2 position);
        void build_conversation_pit(size_t id, Vector2 position);
        void build_daft_pug(size_t id, Vector2 position);
        void build_dog_balloons(size_t id, Vector2 position);
        void build_dog_painting(size_t id, Vector2 position);
        void build_doggie_bags(size_t id, Vector2 position);
        void build_eldritch_mushrooms(size_t id, Vector2 position);
        void build_ficus_lytra(size_t id, Vector2 position);
        void build_fire_hydrant_a(size_t id, Vector2 position);
        void build_fire_hydrant_b(size_t id, Vector2 position);
        void build_fire_hyrandt_c(size_t id, Vector2 position);
        void build_frangipani(size_t id, Vector2 position);
        void build_galahs(size_t id, Vector2 position);
        void build_gargoyle(size_t id, Vector2 position);
        void build_george_arr_arr_martin(size_t id, Vector2 position);
        void build_husky_choir(size_t id, Vector2 position);
        void build_lady_and_the_tramp(size_t id, Vector2 position);
        void build_le_poisson_steve(size_t id, Vector2 position);
        void build_koi_pond(size_t id, Vector2 position);
        void build_monsterra(size_t id, Vector2 position);
        void build_pavlov(size_t id, Vector2 position);
        void build_polish_cow(size_t id, Vector2 position);
        void build_poker_table(size_t id, Vector2 position);
        void build_pisa_dogs(size_t id, Vector2 position);
        void build_remy_skating(size_t id, Vector2 position);
        void build_straw_cerberus(size_t id, Vector2 position);
        void build_the_bone_throne(size_t id, Vector2 position);
        void build_the_pawdcast(size_t id, Vector2 position);
        void build_thinking_cat_statue(size_t id, Vector2 position);
        void build_this_is_fine_dog(size_t id, Vector2 position);
        void build_tony_and_joe (size_t id, Vector2 position);

    void build_station(size_t id, Vector2 position,
        sprite::sprite station_sprite, hitbox::hitbox station_hitbox,
        float station_reach, std::array<std::optional<Vector2>, DIRECTIONS> slot_offsets, std::vector<size_t> interactable_interactions = {});

    void build_hud_root(size_t id, Vector2 position, sprite::nine_sprite& panel);
    void build_cooking_station(size_t id, Vector2 position,
        sprite::sprite station_sprite, hitbox::hitbox station_hitbox,
        float station_reach, std::array<std::optional<Vector2>, DIRECTIONS> slot_offsets,
        std::vector<recipe::recipe> recipes);
        void build_counter(size_t id, Vector2 position, sprite::sprite counter_sprite, hitbox::hitbox counter_hitbox);
            void build_wooden_food_counter(size_t id, Vector2 position);
            void build_steel_food_counter(size_t id, Vector2 position);

            void build_table(size_t id, Vector2 position, sprite::sprite table_sprite, hitbox::hitbox table_hitbox);
            void build_dining_table(size_t id, Vector2 position);
            void build_tiled_table(size_t id, Vector2 position);
            void build_test_table(size_t id, Vector2 position);
            void build_tiled_table_orange(size_t id, Vector2 position);
            void build_tiled_table_red(size_t id, Vector2 position);
            void build_tiled_table_green(size_t id, Vector2 position);
            void build_tiled_table_blue(size_t id, Vector2 position);
            void build_schmoov_red_table(size_t id, Vector2 position);
            void build_schmoov_green_table(size_t id, Vector2 position);
            void build_schmoov_cream_table(size_t id, Vector2 position);
            void build_schmoov_yellow_table(size_t id, Vector2 position);
            void build_schmoov_brown_table(size_t id, Vector2 position);
            void build_schmoov_pink_table(size_t id, Vector2 position);
        
        void build_dishwasher(size_t id, Vector2 position);
            void build_stove(size_t id, Vector2 position);
            void build_oven(size_t id, Vector2 position);
            void build_espresso_station(size_t id, Vector2 position);
            void build_mini_fridge(size_t id, Vector2 position);
            void build_bush(size_t id, Vector2 position);
            void build_chopping_board(size_t id, Vector2 position);
        /**
        */

    void build_food(size_t id, Vector2 position, sprite::sprite food_sprite);
        void build_bird(size_t id, Vector2 position);
        void build_blueberries(size_t id, Vector2 position);
        void build_bone_biscuits(size_t id, Vector2 position);
        void build_bucket_of_pizzels(size_t id, Vector2 position);
        void build_bunnings_snag(size_t id, Vector2 position);
        void build_butter(size_t id, Vector2 position);
        void build_carbonara(size_t id, Vector2 position);
        void build_charpoocherie_board(size_t id, Vector2 position);
        void build_cutlets(size_t id, Vector2 position);
        void build_espresso(size_t id, Vector2 position);
        void build_escargot(size_t id, Vector2 position);
        void build_fish_and_a_ricecake(size_t id, Vector2 position);
        void build_haianese_chicken(size_t id, Vector2 position);
        void build_lasagna(size_t id, Vector2 position);
        void build_lemongrass(size_t id, Vector2 position);
        void build_pork_knuckles(size_t id, Vector2 position);
        void build_pandoro(size_t id, Vector2 position);
        void build_prozac(size_t id, Vector2 position);
        void build_pup_cup(size_t id, Vector2 position);
        void build_puppardelle_ragu(size_t id, Vector2 position);
        void build_risotto(size_t id, Vector2 position);
        void build_tiger_pie(size_t id, Vector2 position);
        void build_sandvich(size_t id, Vector2 position);
        void build_sausage_on_a_stick(size_t id, Vector2 position);
        void build_shishamo(size_t id, Vector2 position);

    // the level backdrop - renderable only, no hitbox, no collision
    void build_background(size_t id);
}
#endif
