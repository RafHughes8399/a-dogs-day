#ifndef FACTORIES_H
#define FACTORIES_H
#define CUSTOMERS 6
#define SPECIAL_CUSTOMERS 1
#define SPAWN_POSITIONS 2  
#define DESTINATION_POSITIONS 2
#include <array>
#include "entity.h"
#include <functional>
#include "raylib.h"
namespace factories{

    class dog_factory{
        public: // * constructor and op overloads
            static dog_factory& get_instance(){
                static dog_factory instance;
                return instance;
            }
            ~dog_factory() = default;
            dog_factory(const dog_factory& other) = delete;
            dog_factory(dog_factory&& other) = delete;
            dog_factory& operator=(const dog_factory& other) = delete;
            dog_factory& operator=(dog_factory&& other) = delete;
        public: // * methods
            void build_customer_dog(size_t id);
            void build_waiter_dog(size_t waiter, size_t entity_id, Vector2 position);
        private: // * constructor
            dog_factory()
            :customer_builders_({
                [](size_t id, Vector2 position) -> void {ecs_entities::build_bottomley_potts(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_butch(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_hairy_maclary(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_ivy(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_jacques(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_minnie(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_molly(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_muffin_mclay(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_peg(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_saba(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_schnitzel_von_krum(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_snoopette(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_sookie(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_sprinkle(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_tex(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_zadie(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_garfield(id, position);}
            }), waiter_builders_({
                [](size_t id, Vector2 position) -> void {ecs_entities::build_belle(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_boris(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_gianluca(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_gianmarco(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_lionel(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_maxine(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_rox(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_ruby(id, position);}
                
            }), customer_destination_positions_({
                Vector2{level_config::edge_weight,
                    level_config::footpath_y + level_config::footpath_height - level_config::edge_weight},
                Vector2{level_config::edge_weight * 3,
                    level_config::footpath_y + level_config::edge_weight}
            }),
             customer_spawn_positions_({
                Vector2{level_config::edge_weight,
                    level_config::footpath_y + level_config::edge_weight},
                Vector2{level_config::edge_weight * 3,
                    level_config::footpath_y + level_config::footpath_height - level_config::edge_weight}
            }), customer_dogs_({}){
                refresh_dogs();
            }
        private: // * methods and fields
            // define the customer marble bag as per that video
            size_t pick_dog();
            size_t pick_route();
            void refresh_dogs();
            size_t index_ = 0;
            std::array<std::function<void(size_t, Vector2)>, entity_config::cumulative_customers_size> customer_builders_;
            std::array<std::function<void(size_t, Vector2)>, entity_config::waiters_size> waiter_builders_;
            std::array<Vector2, DESTINATION_POSITIONS> customer_destination_positions_;

            std::array<Vector2, SPAWN_POSITIONS> customer_spawn_positions_;
            // * parallel array in a sense to the dogs enum, the dog type is an index, 
            // * and the value at the index is the number that dog left and the function to build that dog
            std::vector<size_t> customer_dogs_;
    };
    class station_factory{
        public: // * constructor and op overloads
            static station_factory& get_instance(){
                static station_factory instance;
                return instance;
            }
            ~station_factory() = default;
            station_factory(const station_factory& other) = delete;
            station_factory(station_factory&& other) = delete;
            station_factory& operator=(const station_factory& other) = delete;
            station_factory& operator=(station_factory&& other) = delete;
        public: // * methods
            void build_station(size_t station, size_t entity_id, Vector2 position);
        private: // * constructor
            station_factory()
            :station_builders_({
                [](size_t id, Vector2 position) -> void {ecs_entities::build_bush(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_chopping_board(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_dining_table(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_espresso_station(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_mini_fridge(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_oven(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_schmoov_brown_table(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_schmoov_cream_table(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_schmoov_green_table(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_schmoov_pink_table(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_schmoov_red_table(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_schmoov_yellow_table(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_steel_food_counter(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_stove(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_test_table(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_tiled_table(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_tiled_table_blue(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_tiled_table_green(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_tiled_table_orange(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_tiled_table_red(id, position);},
                [](size_t id, Vector2 position) -> void {ecs_entities::build_wooden_food_counter(id, position);}
            }){

            }
        private: // * methods and fields
            std::array<std::function<void(size_t, Vector2)>, entity_config::stations_size> station_builders_;
    };
    class food_factory {
    public: // * constructor and op overloads
        static food_factory& get_instance(){
            static food_factory instance;
            return instance;
        }
        ~food_factory() = default;
        food_factory(const food_factory& other) = delete;
        food_factory(food_factory&& other) = delete;
    
        food_factory& operator=(const food_factory& other) = delete;
        food_factory& operator=(food_factory&& other) = delete;
    public: // * methods
        sprite::sprite build_food_sprite(size_t food_id);
        void build_food(size_t food, size_t entity_id, Vector2 position);
    private: // * constructor
        food_factory()
        :// * The food sprite builders take a an offset that defaults to the station offset. this is poor for multiple reasons
        /**
            * 1. the offset is wrong and bad and stinky 
            * 2. the default offset should be zero, and it should be the counter that specifies the offset
            AND TODO: REPLCAE THE LASAGNA CALLS WITH THE ACTUAL CALLS WHEN THE FOOD IS DRAWN
        */
        food_sprite_builders_({
            []() -> sprite::sprite {return sprite_builders::build_bird_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_blueberries_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_bone_biscuits_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_bucket_of_pizzels_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_bunnings_snag_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_butter_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_carbonara_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_charpoocherie_board_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_cutlets_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_escargot_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_espresso_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_fish_and_a_ricecake_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_haianese_chicken_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_lasagna_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_lemongrass_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_pandoro_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_pork_knuckles_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_prozac_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_pup_cup_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_puppardelle_ragu_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_risotto_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_sandvich_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_sausage_on_a_stick_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_shishamo_sprite();},
            []() -> sprite::sprite {return sprite_builders::build_tiger_pie_sprite();}
        }),
        food_builders_({
        [](size_t id, Vector2 position) -> void {ecs_entities::build_bird(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_blueberries(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_bone_biscuits(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_bucket_of_pizzels(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_bunnings_snag(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_butter(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_carbonara(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_charpoocherie_board(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_cutlets(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_escargot(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_espresso(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_fish_and_a_ricecake(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_haianese_chicken(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_lasagna(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_lemongrass(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_pandoro(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_pork_knuckles(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_prozac(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_pup_cup(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_puppardelle_ragu(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_risotto(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_sandvich(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_sausage_on_a_stick(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_shishamo(id, position);},
        [](size_t id, Vector2 position) -> void {ecs_entities::build_tiger_pie(id, position);}

        }){}
    private: // * methods and fields
        std::array<std::function<sprite::sprite()>, entity_config::foods_size> food_sprite_builders_;
        std::array<std::function<void(size_t, Vector2)>, entity_config::foods_size> food_builders_;
    };

    class decoration_factory {
    public: // * constructor and op overloads
        static decoration_factory& get_instance(){
            static decoration_factory instance;
            return instance;
        }
        ~decoration_factory() = default;
        decoration_factory(const decoration_factory& other) = delete;
        decoration_factory(decoration_factory&& other) = delete;

        decoration_factory& operator=(const decoration_factory& other) = delete;
        decoration_factory& operator=(decoration_factory&& other) = delete;
    public: // * methods
        void build_decoration(size_t decoration, size_t entity_id, Vector2 position);
    private: // * constructor
        decoration_factory()
        :decoration_builders_({
            [](size_t id, Vector2 position) -> void {ecs_entities::build_test_decoration(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_bone_temple(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_bottlebrush_tree(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_brother_may_i_have_some_oats(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_cherry_tomatoes(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_conversation_pit(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_daft_pug(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_dog_balloons(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_dog_painting(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_doggie_bags(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_eldritch_mushrooms(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_ficus_lytra(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_fire_hydrant_a(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_fire_hydrant_b(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_fire_hyrandt_c(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_frangipani(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_galahs(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_gargoyle(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_george_arr_arr_martin(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_husky_choir(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_koi_pond(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_lady_and_the_tramp(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_le_poisson_steve(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_monsterra(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_pavlov(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_pisa_dogs(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_poker_table(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_polish_cow(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_remy_skating(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_straw_cerberus(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_the_bone_throne(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_the_pawdcast(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_thinking_cat_statue(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_this_is_fine_dog(id, position);},
            [](size_t id, Vector2 position) -> void {ecs_entities::build_tony_and_joe(id, position);}
        }){

        }
    private: // * methods and fields
        std::array<std::function<void(size_t, Vector2)>, entity_config::decorations_size> decoration_builders_;
    };
}
#endif
