#ifndef ENTITY_SYSTEMS_HPP
#define ENTITY_SYSTEMS_HPP
#include "animation_events.h"
#include "component.h"
#include "component_managers.hpp"
#include "config/config.h"
#include "entity.h"
#include "entity_events.h"
#include "button_events.hpp"
#include "event_core.h"
#include "events.h"
#include "dog_systems/dog_behavioural_systems.h"
#include "factories.hpp"
#include "hud_element_builders.hpp"
#include "quadtree.h"
#include "events_interface.h"
#include "queries.h"
#include "render_layer.h"
#include <array>
#include <functional>
#include <map>
#include <optional>
#include <raymath.h>
#include <utility>
#include <vector>
#include <raylib.h>
#include "graph.h"
#include "path.h"
#include "sprite.h"
namespace systems{
    // storage system [quadtree managemet]
    // moovemnet sytem [ posiitons, pathfinding logic etc]
    // rendering system
    // menu system ?
    // hud system ?
    // systems are non-copyable and non-movable - they subscribe handlers in the
    // constructor and unsubscribe in the destructor, so a copy double-subscribes

    //** for processing and performing animations */
    class animation_system{
        public: // * types
            struct animation{
                public: // * methods and fields
                size_t animation_id_;
                size_t renderable_id_;
                sprite::sprite* sprite_ptr_;
            };
        public: // * constructor and op overloads
            static animation_system& get_instance(){
                static animation_system instance;
                return instance;
            }
            ~animation_system(){
                event_interface::unsubscribe<events::remove_entity>(remove_entity_handler_);
                event_interface::unsubscribe<events::play_animation>(play_animation_handler_);
                event_interface::unsubscribe<events::pause_animation>(pause_animation_handler_);
                event_interface::unsubscribe<events::change_animation>(change_animation_handler_);
            }
            animation_system(const animation_system& other) = delete;
            animation_system(animation_system&& other) = delete;


            animation_system& operator=(const animation_system& other) = delete;
            animation_system& operator=(animation_system&& other) = delete;
        public: // * methods
            void change_animation(sprite::sprite* sprite_ptr, size_t animation_index);
            void clear();
            void on_change_animation(const events::change_animation& event);
            void on_destroyed_entity(const events::remove_entity& event);
            void on_pause_animaition(const events::pause_animation& event);
            void on_play_animation(const events::play_animation& event);
            void update(float delta, int frame_n);
        private: // * constructor
            animation_system()
            : change_animation_handler_([this](const events::change_animation& event) -> void {on_change_animation(event);}),
            pause_animation_handler_([this](const events::pause_animation& event) -> void {on_pause_animaition(event);}),
            play_animation_handler_([this](const events::play_animation& event) -> void {on_play_animation(event);}),
            remove_entity_handler_([this](const events::remove_entity& event) -> void {on_destroyed_entity(event);}){
                event_interface::subscribe<events::remove_entity>(remove_entity_handler_);
                event_interface::subscribe<events::play_animation>(play_animation_handler_);
                event_interface::subscribe<events::pause_animation>(pause_animation_handler_);
                event_interface::subscribe<events::change_animation>(change_animation_handler_);
            }
        private: // * methods and fields
            animation* find_animation(const size_t animation_id, const size_t renderable_id);
            void create_animation(size_t animation_id, size_t renderable_id, sprite::sprite* sprite_ptr);
            void destroy_animation(size_t animation_id, size_t renderable_id);
            void destroy_animations(size_t renderable_id);
            std::vector<animation> current_animations_;

            // * handlers *
            events::event_handler<events::change_animation> change_animation_handler_;
            events::event_handler<events::pause_animation> pause_animation_handler_;
            events::event_handler<events::play_animation> play_animation_handler_;
            events::event_handler<events::remove_entity> remove_entity_handler_;
    };

    class carrier_system{
        public: // * constructor and op overloads
            static carrier_system& get_instance(){
                static carrier_system instance;
                return instance;
            }
            ~carrier_system() = default;
            carrier_system(const carrier_system& other) = delete;
            carrier_system(carrier_system&& other) = delete;

            carrier_system& operator=(const carrier_system& other) = delete;
            carrier_system& operator=(carrier_system&& other) = delete;
        public: // * methods
            static Vector2 mouth_offset(size_t carrier);
            void update(float delta);
        private: // * constructor
            carrier_system() = default;
    };

    class state_machine_system{
        public: // * constructor and op overloads
            static state_machine_system& get_instance(){
                static state_machine_system instance;
                return instance;
            }
            ~state_machine_system(){
                event_interface::unsubscribe<events::dog_started_path>(started_path_handler_);
                event_interface::unsubscribe<events::dog_completed_path>(completed_path_handler_);
                event_interface::unsubscribe<events::player_work_station>(player_work_station_handler_);
                event_interface::unsubscribe<events::interaction_finished>(interaction_finished_handler_);
                event_interface::unsubscribe<events::interaction_started>(interaction_started_handler_);
                event_interface::unsubscribe<events::order_served>(order_served_handler_);
                event_interface::unsubscribe<events::food_placed>(food_placed_handler_);
                event_interface::unsubscribe<events::waiter_collected_food>(collected_food_handler_);
                event_interface::unsubscribe<events::customer_finished_meal>(finished_meal_handler_);
                event_interface::unsubscribe<events::customer_dog_left>(customer_left_handler_);
                event_interface::unsubscribe<events::button_disabled>(button_disabled_handler_);
                event_interface::unsubscribe<events::button_enabled>(button_enabled_handler_);
                event_interface::unsubscribe<events::button_hover>(button_hover_handler_);
                event_interface::unsubscribe<events::create_hud_element>(created_hud_element_handler_);
            }
            state_machine_system(const state_machine_system& other) = delete;
            state_machine_system(state_machine_system&& other) = delete;

            state_machine_system& operator=(const state_machine_system& other) = delete;
            state_machine_system& operator=(state_machine_system&& other) = delete;
        public: // * methods
            void clear(){
            }
            void on_button_disabled(const events::button_disabled& event);
            void on_button_enabled(const events::button_enabled& event);
            void on_button_hover(const events::button_hover& event);
            void on_collected_food(const events::waiter_collected_food& event);
            void on_completed_path(const events::dog_completed_path& event);
            void on_created_hud_element(const events::create_hud_element& event);
            void on_customer_left(const events::customer_dog_left& event);
            void on_finished_meal(const events::customer_finished_meal& event);
            void on_food_placed(const events::food_placed& event);
            void on_interaction_finished(const events::interaction_finished& event);
            void on_interaction_started(const events::interaction_started& event);
            void on_order_served(const events::order_served& event);
            void on_player_work_station(const events::player_work_station& event);
            void on_started_path(const events::dog_started_path& event);

            void transition(size_t entity, int transition,
                std::optional<size_t> payload = std::nullopt);
            void update(float delta);
#ifdef DOG_DAYS_TESTING
            std::optional<size_t> state_of(size_t entity){
                auto* component = component_managers::entity_state_machine_manager_.get_component(entity);
                if(component == nullptr){ return std::nullopt; }
                return component->get_machine().current();
            }
#endif
        private: // * constructor
            state_machine_system()
            : customer_left_handler_([this](const events::customer_dog_left& event) -> void {on_customer_left(event);}),
            finished_meal_handler_([this](const events::customer_finished_meal& event) -> void {on_finished_meal(event);}),
            completed_path_handler_([this](const events::dog_completed_path& event) -> void {on_completed_path(event);}),
            started_path_handler_([this](const events::dog_started_path& event) -> void {on_started_path(event);}),
            food_placed_handler_([this](const events::food_placed& event) -> void {on_food_placed(event);}),
            interaction_finished_handler_([this](const events::interaction_finished& event) -> void {on_interaction_finished(event);}),
            interaction_started_handler_([this](const events::interaction_started& event) -> void {on_interaction_started(event);}),
            order_served_handler_([this](const events::order_served& event) -> void {on_order_served(event);}),
            player_work_station_handler_([this](const events::player_work_station& event) -> void {on_player_work_station(event);}),
            collected_food_handler_([this](const events::waiter_collected_food& event) -> void {on_collected_food(event);}),
            button_disabled_handler_([this](const events::button_disabled& event) -> void {on_button_disabled(event);}),
            button_enabled_handler_([this](const events::button_enabled& event) -> void {on_button_enabled(event);}),
            button_hover_handler_([this](const events::button_hover& event) -> void {on_button_hover(event);}),
            created_hud_element_handler_([this](const events::create_hud_element& event) -> void {on_created_hud_element(event);}){
                event_interface::subscribe<events::dog_started_path>(started_path_handler_);
                event_interface::subscribe<events::dog_completed_path>(completed_path_handler_);
                event_interface::subscribe<events::player_work_station>(player_work_station_handler_);
                event_interface::subscribe<events::interaction_finished>(interaction_finished_handler_);
                event_interface::subscribe<events::interaction_started>(interaction_started_handler_);
                event_interface::subscribe<events::order_served>(order_served_handler_);
                event_interface::subscribe<events::food_placed>(food_placed_handler_);
                event_interface::subscribe<events::waiter_collected_food>(collected_food_handler_);
                event_interface::subscribe<events::customer_finished_meal>(finished_meal_handler_);
                event_interface::subscribe<events::customer_dog_left>(customer_left_handler_);
                event_interface::subscribe<events::button_disabled>(button_disabled_handler_);
                event_interface::subscribe<events::button_enabled>(button_enabled_handler_);
                event_interface::subscribe<events::button_hover>(button_hover_handler_);
                event_interface::subscribe<events::create_hud_element>(created_hud_element_handler_);
            }
        private: // * methods
            void transition_buttons(size_t entity, size_t transition);
        private: // * fields
            // * handlers *
            events::event_handler<events::customer_dog_left> customer_left_handler_;
            events::event_handler<events::customer_finished_meal> finished_meal_handler_;
            events::event_handler<events::dog_completed_path> completed_path_handler_;
            events::event_handler<events::dog_started_path> started_path_handler_;
            events::event_handler<events::food_placed> food_placed_handler_;
            events::event_handler<events::interaction_finished> interaction_finished_handler_;
            events::event_handler<events::interaction_started> interaction_started_handler_;
            events::event_handler<events::order_served> order_served_handler_;
            events::event_handler<events::player_work_station> player_work_station_handler_;
            events::event_handler<events::waiter_collected_food> collected_food_handler_;
            events::event_handler<events::button_disabled> button_disabled_handler_;
            events::event_handler<events::button_enabled> button_enabled_handler_;
            events::event_handler<events::button_hover> button_hover_handler_;
            events::event_handler<events::create_hud_element> created_hud_element_handler_;
    };

    class collision_system{
        public: // * constructor and op overloads
        // for physics based collisions
            static collision_system& get_instance(){
                static collision_system instance;
                return instance;
            }
            ~collision_system() = default;
            collision_system(const collision_system& other) = delete;
            collision_system(collision_system&& other) = delete;

            collision_system& operator=(const collision_system& other) = delete;
            collision_system& operator=(collision_system&& other) = delete;
        public: // * methods
            void update(float delta);
        private: // * constructor
            collision_system() = default;

    };
    class control_input_system{
        public: // * constructor and op overloads
        // for player input and control, maps the control input to a function.
            static control_input_system& get_instance(){
                static control_input_system instance;
                return instance;
            }
            ~control_input_system(){
                event_interface::unsubscribe<events::cursor_created>(cursor_created_handler_);
                event_interface::unsubscribe<events::item_from_inventory>(item_from_inventory_handler_);
            }
            control_input_system(const control_input_system& other) = delete;
            control_input_system(control_input_system&& other) = delete;

            control_input_system& operator=(const control_input_system& other) = delete;
            control_input_system& operator=(control_input_system&& other) = delete;
        public: // * methods
            int get_cursor_id() const{
                return cursor_id_;
            }
            size_t get_control_state() const{
                return control_state_;
            }
            // teardown between test scenarios - the singleton outlives them
            void clear(){
                selected_dog_ = level_config::mack_id;
                cursor_id_ = game_config::empty_entity;
                control_state_ = game_config::default_controls;
            }
            void on_cursor_created(const events::cursor_created& event);
            void on_item_from_inventory(const events::item_from_inventory& event);
            void set_control_state(size_t state){
                control_state_ = state;
            }
            void update(float delta);
#ifdef DOG_DAYS_TESTING
            // * raylib 5.5 has no way to inject key or button state - IsKeyPressed
            // * and friends read state only PollInputEvents writes - so the tests
            // * enter one step below the device. this is exactly what check_inputs
            // * calls once a binding has fired, so the lookup and the action are
            // * the real path; only the "did the device do it" question is faked.
            void simulate_input(const game_config::input& input, size_t id, float delta = 0.0f){
                dispatch(input.key_, input.action_, id, delta);
            }
            bool is_bound(int key, int action, size_t state = game_config::default_controls){
                return control_function_maps_[state].find({key, action}) != control_function_maps_[state].end();
            }
            size_t bound_count(size_t state = game_config::default_controls){
                return control_function_maps_[state].size();
            }
            size_t get_selected_dog(){
                return selected_dog_;
            }
#endif
        private: // * constructor
            control_input_system()
            : selected_dog_(level_config::mack_id), control_function_maps_(),
              cursor_created_handler_([this](const events::cursor_created& event) -> void {on_cursor_created(event);}),
              item_from_inventory_handler_([this](const events::item_from_inventory& event) -> void {on_item_from_inventory(event);}){
                build_control_map();
                event_interface::subscribe<events::cursor_created>(cursor_created_handler_);
                event_interface::subscribe<events::item_from_inventory>(item_from_inventory_handler_);
            }
        private: // * methods and fields
            // the actions, mirroring player::controls' default scheme
            void back();
            void build_control_map();
            void check_inputs(size_t id, std::vector<game_config::input>& controls, float delta);
            void check_mouse_scroll(float time_delta);
            void dispatch(int key, int action, size_t id, float delta);
            void left_click(size_t id);
            void mouse_scroll(Vector2 scroll_delta, float time_delta);
            void move_view_frame(Vector2 direction_scalar, float delta);
            void open_inventory();
            void open_map();
            void open_menu();
            void open_quests();
            void open_shop();
            void placing_from_inventory_back();
            void placing_from_inventory_left_click(size_t id);
            void queue_key_press(int key);
            void right_click(size_t id);
            void select_dog();
            void switch_dog();
            void toggle_debug_logger();
            int cursor_id_ = game_config::empty_entity;
            size_t control_state_ = game_config::default_controls;
            // mirrors player::selected_dog_ - switch_dog flips it, right_click carries it
            size_t selected_dog_;
            // * keyed on {key_, action_}, not the key alone - KEY_E is both
            // * key_hold_actions::edit_mode and key_press_actions::exit_edit, and
            // * MOUSE_BUTTON_LEFT is 0, which is also a legal KEY_* value, so a
            // * lookup on the raw int would alias all three.
            std::array<std::map<std::pair<int, int>, std::function<void(size_t, float)>>, game_config::control_states_size> control_function_maps_;

            // * handlers *
            events::event_handler<events::cursor_created> cursor_created_handler_;
            events::event_handler<events::item_from_inventory> item_from_inventory_handler_;
    };
    /**
    // * something of a dense comment here to explain the build relationships
    // * entity lifespan is how the game triggers building and destroying of entities, it is the entry point.
    // ! it is where the registration and unregistration happens for other systems as it is guarnateed that those systems will be accessible 
    // ! the general create and destroy functions emit the events for other systems like collision and spatial to listen to and update their 
    // ! internal representation accordingly 
    // * the lifespan system holds factories which have the builders that are passed in as its create function
    // * the factories manage and call the entity_builders, they pick which entity to build 
    // */
    class entity_lifespan_system{
        public: // * constructor and op overloads
        // responsible for managing entity creation and destruction
            static entity_lifespan_system& get_instance(){
                static entity_lifespan_system instance;
                return instance;
            }
            ~entity_lifespan_system(){
                event_interface::unsubscribe<events::item_from_inventory>(item_from_inventory_handler_);
                query_interface::unsubscribe<queries::create_food_entity_query>(create_food_entity_handler_);
            }
            entity_lifespan_system(const entity_lifespan_system& other) = delete;
            entity_lifespan_system(entity_lifespan_system&& other) = delete;

            entity_lifespan_system& operator=(const entity_lifespan_system& other) = delete;
            entity_lifespan_system& operator=(entity_lifespan_system&& other) = delete;
        public: // * methods
            // allocate -> build -> announce, so nothing can be built without
            // reaching the spatial index and a render layer
            // ! think  we overload with differnet paramters
                // ! one for just entity id 
                // ! one for entity id and position
                // ! one for entity id, position and the type for the factory's builder 
            size_t create(std::function<void(size_t)> build, size_t layer){
                auto id = next_id();
                build(id);
                // executed, never queued - listeners must see the entity this frame
                events::create_entity created{id, layer};
                event_interface::execute_event(created);
                hud_builders::build_decoration_hud(id);
                return id;
            }
            size_t create(std::function<void(size_t, Vector2)> build, Vector2 position, size_t layer){
                auto id = next_id();
                build(id, position);
                // executed, never queued - listeners must see the entity this frame
                events::create_entity created{id, layer};
                event_interface::execute_event(created);
                hud_builders::build_decoration_hud(id);
                return id;
            }
            size_t create(std::function<void(size_t, size_t, Vector2)> build, size_t entity, Vector2 position, size_t layer){
                auto id = next_id();
                build(entity, id, position);
                // executed, never queued - listeners must see the entity this frame
                events::create_entity created{id, layer};
                event_interface::execute_event(created);
                hud_builders::build_decoration_hud(id);
                return id;
            }
            size_t create_bush(Vector2 position);
            size_t create_chopping_board(Vector2 position);
            size_t create_cooking_station(size_t cooking_station, Vector2 position);
            size_t create_counter(size_t counter, Vector2 position);
            size_t create_customer_dog();
            size_t create_decoration(size_t decoration, Vector2 position);
            size_t create_espresso_station(Vector2 position);
            size_t create_food(size_t food, Vector2 position);
            size_t create_mini_fridge(Vector2 position);
            size_t create_oven(Vector2 position);
            size_t create_station(size_t station, Vector2 position);
            size_t create_stove(Vector2 position);
            size_t create_table(size_t table, Vector2 position);
            size_t create_waiter_dog(size_t waiter, Vector2 position);
            // ids are centrally allocated/recycled here even for hud elements,
            // which hud_systems::hud_lifespan_system builds and tears down
            size_t on_create_food_entity_query(const queries::create_food_entity_query& query);
            size_t next_id();
            // teardown between test scenarios - the singleton outlives them
            void clear(){
                recycled_ids_ = {};
                fresh_id_ = 0;
            }
            void destroy(size_t entity_id);
            void destroy_cooking_station(size_t id);
            void destroy_counter(size_t id);
            void destroy_customer_dog(size_t id);
            void destroy_decoration(size_t id);
            void destroy_food(size_t id);
            void destroy_station(size_t id);
            void destroy_table(size_t id);
            void destroy_waiter_dog(size_t id);
            void on_item_from_inventory(const events::item_from_inventory& event);
            void recycle(size_t id);
            void update(float delta);
        private: // * constructor
            entity_lifespan_system()
            : create_food_entity_handler_([this](const queries::create_food_entity_query& query) -> size_t {return on_create_food_entity_query(query);}),
            item_from_inventory_handler_([this](const events::item_from_inventory& event) -> void {on_item_from_inventory(event);}){
                event_interface::subscribe<events::item_from_inventory>(item_from_inventory_handler_);
                query_interface::subscribe<queries::create_food_entity_query>(create_food_entity_handler_);
            }
        private: // * methods and fields
            size_t fresh_id_ = 0;
            std::queue<size_t> recycled_ids_;

            // * handlers *
            queries::query_handler<queries::create_food_entity_query> create_food_entity_handler_;
            events::event_handler<events::item_from_inventory> item_from_inventory_handler_;
    };
    class interaction_system{
        public: // * types
        // for behavioural interactions
            class interaction {
            public: // * constructor and op overloads
                ~interaction() = default;
                interaction(size_t interactor, size_t interactee)
                : interactee_(interactee), interactor_(interactor){
                    performable_interactions_ = determine_performable_interactions();
                }
                interaction(const interaction& other) = default;
                interaction(interaction&& other) = default;
            
                interaction& operator=(const interaction& other) = default;
                interaction& operator=(interaction&& other) = default;
            public: // * methods
                size_t get_interactee();
                size_t get_interactor();
                std::vector<size_t> get_performable_interactions();
            private: // * methods and fields
                std::vector<size_t> determine_performable_interactions();
                size_t interactee_;
                size_t interactor_;
                std::vector<size_t> performable_interactions_;
            };
        public: // * constructor and op overloads
            static interaction_system& get_instance(){
                static interaction_system instance;
                return instance;
            }
            ~interaction_system(){
                event_interface::unsubscribe<events::move_entity>(move_entity_handler_);
                event_interface::unsubscribe<events::remove_entity>(remove_entity_handler_);
                event_interface::unsubscribe<events::dog_completed_path>(dog_completed_path_handler_);
            }
            interaction_system(const interaction_system& other) = delete;
            interaction_system(interaction_system&& other) = delete;

            interaction_system& operator=(const interaction_system& other) = delete;
            interaction_system& operator=(interaction_system&& other) = delete;
        public: // * methods
            bool establish_handhsake(size_t interactor, size_t interactable);
            bool in_reach(size_t interactor, size_t interactable);
            interaction create_interaction(size_t interactor, size_t interactee);
            void add_interaction(interaction& interaction);
            void clear(){
                interactions_to_process_.clear();
            }
            void on_destroyed_entity(const events::remove_entity& event);
            void on_moved_entity(const events::move_entity& event);
            void on_path_finished(const events::dog_completed_path& event);
            void process_interaction(interaction& interaction, float delta);
            void process_interactions(float delta);
            void remove_interaction(size_t entity_id);
            void teardown_handshake(size_t interactor, size_t interactable);
            void update(float delta);
#ifdef DOG_DAYS_TESTING
            size_t interaction_count(){
                return interactions_to_process_.size();
            }
            bool has_interaction(size_t interactor, size_t interactee){
                for(auto& interaction : interactions_to_process_){
                    if(interaction.get_interactor() == interactor
                        and interaction.get_interactee() == interactee){
                        return true;
                    }
                }
                return false;
            }
            std::vector<size_t> performable_interactions_of(size_t interactor, size_t interactee){
                for(auto& interaction : interactions_to_process_){
                    if(interaction.get_interactor() == interactor
                        and interaction.get_interactee() == interactee){
                        return interaction.get_performable_interactions();
                    }
                }
                return {};
            }
            void set_interaction_behaviour(size_t index,
                std::function<void(size_t, size_t, float)> behaviour){
                defined_interactions_[index] = std::move(behaviour);
            }
            void restore_interaction_behaviours(){
                defined_interactions_ = {
                    customer_table_sit,
                    waiter_table_serve,
                    waiter_counter_pickup,
                    waiter_counter_place_down,
                    player_station_cook
                };
            }
#endif
        private: // * constructor
            interaction_system()
            : defined_interactions_({
                customer_table_sit,
                waiter_table_serve,
                waiter_counter_pickup, 
                waiter_counter_place_down,
            player_station_cook
            }), interactions_to_process_(),
            dog_completed_path_handler_([this](const events::dog_completed_path& event) -> void {on_path_finished(event);}),
            move_entity_handler_([this](const events::move_entity& event) -> void {on_moved_entity(event);}),
            remove_entity_handler_([this](const events::remove_entity& event) -> void {on_destroyed_entity(event);}){
                event_interface::subscribe<events::move_entity>(move_entity_handler_);
                event_interface::subscribe<events::remove_entity>(remove_entity_handler_);
                event_interface::subscribe<events::dog_completed_path>(dog_completed_path_handler_);
            }
        private: // * methods and fields
            // * behaviour signature is (interactor, interactee, delta) - the same shape
            // * defined_interactions_ is declared with, indexed by
            // * the interaction_config::interactions enum

            // customer holds the table's slot, sits for a while, then releases and leaves
            static void customer_table_sit(size_t interactor, size_t interactee, float delta);
            static void player_station_cook(size_t interactor, size_t interactee, float delta);
            static void waiter_counter_pickup(size_t interactor, size_t interactee, float delta);
            static void waiter_counter_place_down(size_t interactor, size_t interactee, float delta);
            // waiter carries food to the table, hands it over, then releases the slot
            static void waiter_table_serve(size_t interactor, size_t interactee, float delta);
            std::array<std::function<void(size_t, size_t, float)>, interaction_config::size> defined_interactions_;
            std::vector<interaction> interactions_to_process_;

            // * handlers *
            events::event_handler<events::dog_completed_path> dog_completed_path_handler_;
            events::event_handler<events::move_entity> move_entity_handler_;
            events::event_handler<events::remove_entity> remove_entity_handler_;
    };
    // -> movement system assigning, calculating, processing and updating paths
    // -> the movment system is where the level_graph should be stored so it can in house process and check paths
    // * quick chill interface for items being placed and taken from counters
    // * a way to interact with the storage component i suppose

    // * what about the table ? it can just exist on the table, it doesnt need ot be placed down on a storage
    // * component i think ?
    class food_item_system {
    public: // * constructor and op overloads
        static food_item_system& get_instance(){
            static food_item_system instance;
            return instance;
        }
        ~food_item_system() = default;
        food_item_system(const food_item_system& other) = default;
        food_item_system(food_item_system&& other) = default;
        
        food_item_system& operator=(const food_item_system& other) = default;
        food_item_system& operator=(food_item_system&& other) = default;
    public: // * methods
        // * current shape is to return the size_t of the created item entity
        bool place_item(size_t counter_id, size_t item);
        std::optional<size_t> take_item(size_t counter_id);
    private: // * constructor
            food_item_system() = default;
            // don't think i need to track the counters 
    };
    class movement_system{
        public: // * constructor and op overloads
        // the level graph and pathfinding
            static movement_system& get_instance(){
                static movement_system instance;
                return instance;
            }
            ~movement_system(){
                event_interface::unsubscribe<events::create_entity>(create_entity_handler_);
                event_interface::unsubscribe<events::move_entity>(move_entity_handler_);
                event_interface::unsubscribe<events::remove_entity>(remove_entity_handler_);
                event_interface::unsubscribe<events::create_path_to>(create_path_to_handler_);
                event_interface::unsubscribe<events::create_path_to_entity>(create_path_to_entity_handler_);
                event_interface::unsubscribe<events::picked_up_decoration>(picked_up_decoration_handler_);
                event_interface::unsubscribe<events::placed_down_decoration>(placed_down_decoration_handler_);
                event_interface::unsubscribe<events::cancel_paths_to>(cancel_paths_to_handler_);
            }
            movement_system(const movement_system& other) = delete;
            movement_system(movement_system&& other) = delete;

            movement_system& operator=(const movement_system& other) = delete;
            movement_system& operator=(movement_system&& other) = delete;
        public: // * methods
            bool is_node_occupied(Vector2 position, int node_id, size_t target_entity,
                std::optional<size_t> destination_entity){
                return resolve_graph(position).is_node_occupied(node_id, target_entity, destination_entity);
            }
            bool is_walkable(Vector2 position){
                return resolve_graph(position).occupant_at(position) == graph_config::empty_node;
            }
            graph::level_graph::node* nearest_node_at(Vector2 position){
                return resolve_graph(position).nearest_node_at(position);
            }
            graph::level_graph::node* node_at(Vector2 position){
                return resolve_graph(position).node_at(position);
            }
            int graph_occupant_at(Vector2 position){
                return resolve_graph(position).occupant_at(position);
            }
            void clear(){
                cafe_.reset();
                footpath_.reset();
            }
            // * the graph is private to this system, so walkability questions come
            // * through here - slot selection needs it in shipped builds, not only
            // * under DOG_DAYS_TESTING

            void create_path();
            void on_cancel_paths_to(const events::cancel_paths_to& event);
            void on_create_path_to_entity_event(const events::create_path_to_entity& event);
            void on_create_path_to_event(const events::create_path_to& event);
            void on_created_entity(const events::create_entity& event);
            void on_destroyed_entity(const events::remove_entity& event);
            void on_moved_entity(const events::move_entity& event);
            void on_picked_up_decoration_event(const events::picked_up_decoration& event);
            void on_placed_down_decoration_event(const events::placed_down_decoration& event);
            void render_graph(Rectangle frame){
                cafe_.render(frame);
                footpath_.render(frame);
            }
            void update(float delta);
            void update_position(size_t id, Vector2 position);
#ifdef DOG_DAYS_TESTING
            size_t graph_occupied_node_count(){
                std::set<std::pair<float, float>> cells;
                for(auto* graph : graphs()){
                    for(auto position : graph->occupied_node_positions()){
                        cells.insert({position.x, position.y});
                    }
                }
                return cells.size();
            }
            int graph_cell_at_index(Vector2 position){
                return resolve_graph(position).cell_at_index(position);
            }
            int graph_nearest_node_index(Vector2 position){
                return resolve_graph(position).nearest_node_index(position);
            }
#endif
        private: // * constructor
            // set a path for an entity
            // queue a path for an entity
            // within update, process movement [can use the existing dog logic]
            // should listen for when an entity is created, moved and destroyed so it can
            // update the graph nodes
            movement_system()
            : cafe_(Rectangle{level_config::cafe_x, level_config::cafe_y, level_config::cafe_width, level_config::cafe_height}, false),
            footpath_(Rectangle{level_config::footpath_x, level_config::footpath_y, level_config::footpath_width, level_config::footpath_height}, false),
            cancel_paths_to_handler_([this](const events::cancel_paths_to& event) -> void {on_cancel_paths_to(event);}),
            create_entity_handler_([this](const events::create_entity& event) -> void {on_created_entity(event);}),
            create_path_to_handler_([this](const events::create_path_to& event) -> void {on_create_path_to_event(event);}),
            create_path_to_entity_handler_([this](const events::create_path_to_entity& event) -> void {on_create_path_to_entity_event(event);}),
            move_entity_handler_([this](const events::move_entity& event) -> void {on_moved_entity(event);}),
            picked_up_decoration_handler_([this](const events::picked_up_decoration& event) -> void {on_picked_up_decoration_event(event);}),

            placed_down_decoration_handler_([this](const events::placed_down_decoration& event) -> void {on_placed_down_decoration_event(event);}),
            remove_entity_handler_([this](const events::remove_entity& event) -> void {on_destroyed_entity(event);}){

                event_interface::subscribe<events::create_entity>(create_entity_handler_);
                event_interface::subscribe<events::move_entity>(move_entity_handler_);
                event_interface::subscribe<events::remove_entity>(remove_entity_handler_);
                event_interface::subscribe<events::create_path_to>(create_path_to_handler_);
                event_interface::subscribe<events::create_path_to_entity>(create_path_to_entity_handler_);
                event_interface::subscribe<events::picked_up_decoration>(picked_up_decoration_handler_);
                event_interface::subscribe<events::placed_down_decoration>(placed_down_decoration_handler_);
                event_interface::subscribe<events::cancel_paths_to>(cancel_paths_to_handler_);
            }
        private: // * methods and fields
            bool build_leg(Vector2 source, Vector2 direction, Vector2 destination,
                size_t target_entity, std::optional<size_t> destination_entity, std::vector<path::path>& legs);
            bool build_legs(Vector2 source, Vector2 direction, Vector2 destination,
                size_t target_entity, std::optional<size_t> destination_entity,
                const std::vector<Vector2>& checkpoints, std::vector<path::path>& legs);
            graph::level_graph& resolve_graph(Vector2 position);
            std::array<graph::level_graph*, 2> graphs();
            std::optional<path::path> create_path(Vector2 source, Vector2 direction, Vector2 destination, size_t target_entity,
                std::optional<size_t> destination_entity = std::nullopt);
            // * planning against a named graph is what lets a leg end in the
            // * overlap band - resolve_graph always answers cafe there, so a
            // * leg that re-derived its graph could never cross out of the footpath
            std::optional<path::path> create_path(graph::level_graph& graph, Vector2 source,
                Vector2 direction, Vector2 destination, size_t target_entity,
                std::optional<size_t> destination_entity = std::nullopt);
            void cancel_paths_to(size_t destination_entity);
            void commit_route(size_t entity_id, components::movement_component& movement,
                components::position_component& position, path::assignment mode,
                std::vector<path::path> legs);
            void create_path_to(size_t entity_id, Vector2 destination,
                const std::vector<Vector2>& checkpoints, path::assignment mode);
            void create_path_to_entity(size_t entity_id, size_t destination_entity,
                const std::vector<Vector2>& checkpoints, path::assignment mode);
            void determine_direction(size_t id, components::movement_component& movement,
                Vector2 position, Vector2 target);
            void pause_paths_to(size_t destination_entity);
            void recalculate_path_to(size_t destination_entity);
            graph::level_graph cafe_;
            graph::level_graph footpath_;
            std::vector<path::path*> active_paths_;

            // * handlers *
            events::event_handler<events::cancel_paths_to> cancel_paths_to_handler_;
            events::event_handler<events::create_entity> create_entity_handler_;
            events::event_handler<events::create_path_to> create_path_to_handler_;
            events::event_handler<events::create_path_to_entity> create_path_to_entity_handler_;
            events::event_handler<events::move_entity> move_entity_handler_;
            events::event_handler<events::picked_up_decoration> picked_up_decoration_handler_;
            events::event_handler<events::placed_down_decoration> placed_down_decoration_handler_;
            events::event_handler<events::remove_entity> remove_entity_handler_;
    };
    class npc_system{
        public: // * constructor and op overloads
        // uses the expediter and the maitre d to orchestrate
        // customer arrivals and departures
        // and waiter serving and clearing
        // comprised of teh following subsystmes
                // * customer arrival - manages the footpath and picking dogs to actually enter the cafe
                // * table_allocation_ - managers assigning customers to tables and general table availability
                // * serving system - manages serving food to customers
                // * clearing system  - managers clearing tables after customers have left
            static npc_system& get_instance(){
                static npc_system instance;
                return instance;
            }
            ~npc_system() = default;
            npc_system(const npc_system& other) = delete;
            npc_system(npc_system&& other) = delete;

            npc_system& operator=(const npc_system& other) = delete;
            npc_system& operator=(npc_system&& other) = delete;
        public: // * methods
            void clear(){
                customer_table_.clear();
                waiter_idling_.clear();
                cooking_.clear();
            }
            void register_customer(size_t id);
            void register_waiter(size_t id);
            void unregister_customer(size_t id);
            void unregister_waiter(size_t id);
            void update(float delta, int frame);
        private: // * constructor
            npc_system() = default;
        private: // * methods and fields
            dbs::cooking_system& cooking_ = dbs::cooking_system::get_instance();
            dbs::customer_table_system& customer_table_ = dbs::customer_table_system::get_instance();
            dbs::waiter_idling_system& waiter_idling_ = dbs::waiter_idling_system::get_instance();
    };
    class rendering_system{
        public: // * constructor and op overloads
        // rendering layers
        // the backdrop
        // and the viewframe
            static rendering_system& get_instance(){
                static rendering_system instance;
                return instance;
            }
            ~rendering_system(){
                event_interface::unsubscribe<events::create_entity>(create_entity_handler_);
                event_interface::unsubscribe<events::remove_entity>(remove_entity_handler_);
            }
            rendering_system(const rendering_system& other) = delete;
            rendering_system(rendering_system&& other) = delete;

            rendering_system& operator=(const rendering_system& other) = delete;
            rendering_system& operator=(rendering_system&& other) = delete;
        public: // * methods
            Camera2D& get_camera();
            Rectangle get_view_frame(){
                return view_frame_;
            }
            Vector2 screen_to_world(Vector2 screen_position);
            void adjust_zoom(float zoom_delta);
            // teardown between test scenarios - the singleton outlives them
            void clear();
            void move_camera(Vector2 move_delta);
            void on_created_entity(const events::create_entity& event);
            void on_destroyed_entity(const events::remove_entity& event);
            void recalibrate_view_frame();
            void render(int frame);
            void render_cursor(int frame);
#ifdef DOG_DAYS_TESTING
            render_layer::ecs_layer& get_layer(size_t layer){
                return render_layers_[layer];
            }
#endif
        private: // * constructor
            // the background is an entity on the background layer now, so nothing
            // here needs raylib running at construction
            rendering_system()
                : camera_{},
                view_frame_(Rectangle{0.0f, 0.0f, level_config::screen_width, level_config::screen_height}),
                render_layers_(),
                create_entity_handler_([this](const events::create_entity& event) -> void {on_created_entity(event);}), remove_entity_handler_([this](const events::remove_entity& event) -> void {on_destroyed_entity(event);}){
                    event_interface::subscribe<events::create_entity>(create_entity_handler_);
                    event_interface::subscribe<events::remove_entity>(remove_entity_handler_);
                    camera_.offset = Vector2 {level_config::screen_width / 2, level_config::screen_height / 2};
                    camera_.target = camera_.offset;
                    camera_.rotation = 0.0f;
                    camera_.zoom = 1.0f;
                    recalibrate_view_frame();
                }
        private: // * methods and fields
            bool is_entity_in_frame(size_t id, Rectangle view_frame);
            void clamp_target();
            Camera2D camera_;
            // the render layer is a 2d list layering the entities  so you can draw in layers
            // refferencing like [j][k] is drawing entity k on layer j

            Rectangle view_frame_;
            render_layer::ecs_layer render_layers_[level_config::draw_layers::size];

            // * handlers *
            events::event_handler<events::create_entity> create_entity_handler_;
            events::event_handler<events::remove_entity> remove_entity_handler_;
    };
    class selection_system{
        public: // * constructor and op overloads
        // owns which entity is currently selected
            static selection_system& get_instance(){
                static selection_system instance;
                return instance;
            }
            ~selection_system(){
                event_interface::unsubscribe<events::remove_entity>(remove_entity_handler_);
            }
            selection_system(const selection_system& other) = delete;
            selection_system(selection_system&& other) = delete;

            selection_system& operator=(const selection_system& other) = delete;
            selection_system& operator=(selection_system&& other) = delete;
        public: // * methods
            int selected() const{
                return selected_;
            }
            // teardown between test scenarios - the singleton outlives them
            void clear(){
                selected_ = game_config::empty_entity;
            }
            void deselect();
            void on_destroyed_entity(const events::remove_entity& event);
            void select(size_t entity_id);
            void update(float delta);
        private: // * constructor
            selection_system()
            : selected_(game_config::empty_entity),
            remove_entity_handler_([this](const events::remove_entity& event) -> void {on_destroyed_entity(event);}){
                event_interface::subscribe<events::remove_entity>(remove_entity_handler_);
            }
        private: // * methods and fields
            int selected_;

            // * handlers *
            events::event_handler<events::remove_entity> remove_entity_handler_;
    };
    class spatial_system{
        public: // * constructor and op overloads
        // has the quadtree, holding entities in a more effiecint spatial system so collision and interaciton
        // checks can be performed at O(n log n) instead of
            static spatial_system& get_instance(){
                static spatial_system instance;
                return instance;
            }
            ~spatial_system(){
                event_interface::unsubscribe<events::create_entity>(create_entity_handler_);
                event_interface::unsubscribe<events::move_entity>(move_entity_handler_);
                event_interface::unsubscribe<events::remove_entity>(remove_entity_handler_);
            }
            spatial_system(const spatial_system& other) = delete;
            spatial_system(spatial_system&& other) = delete;

            spatial_system& operator=(const spatial_system& other) = delete;
            spatial_system& operator=(spatial_system&& other) = delete;
        public: // * methods
            bool can_place_entity(size_t entity_id, size_t cursor, Vector2 position);
            bool is_tracked(size_t entity_id){
                return entities_.contains(entity_id);
            }
            bool node_bounds_of(size_t entity_id, raglib::bounding_box_2& bounds){
                return entities_.node_bounds_of(entity_id, bounds);
            }
            int check_collision_with(size_t id, Vector2 position,
                const std::function<bool(size_t)>& filter = tree::any_entity);
            int check_collision_with(size_t id, Rectangle box,
                const std::function<bool(size_t)>& filter = tree::any_entity);
            int check_interactions_with(size_t id, Rectangle box);
            int node_depth_of(size_t entity_id){
                return entities_.depth_of(entity_id);
            }
            size_t tracked_count(){
                return entities_.size();
            }
            // teardown between test scenarios - the singleton outlives them
            void clear(){
                entities_.clear();
            }
            void on_created_entity(const events::create_entity& event);
            void on_destroyed_entity(const events::remove_entity& event);
            void on_moved_entity(const events::move_entity& event);
            void update(float delta);
        private: // * constructor
            spatial_system(raglib::bounding_box_2 world_bounds = raglib::bounding_box_2{
                Vector2{level_config::graph_x, level_config::graph_y},
                Vector2{level_config::graph_x + level_config::graph_width,
                    level_config::footpath_y + level_config::footpath_height}})
                : entities_(world_bounds),
                create_entity_handler_([this](const events::create_entity& event) -> void {on_created_entity(event);}),
                move_entity_handler_([this](const events::move_entity& event) -> void {on_moved_entity(event);}),
                remove_entity_handler_([this](const events::remove_entity& event) -> void {on_destroyed_entity(event);}){
                    event_interface::subscribe<events::create_entity>(create_entity_handler_);
                    event_interface::subscribe<events::move_entity>(move_entity_handler_);
                    event_interface::subscribe<events::remove_entity>(remove_entity_handler_);
                }
        private: // * methods and fields
            // an entity with no collision component has no bounds and is not indexed
            hitbox::hitbox* bounds_for(size_t entity_id);
            tree::ecs_quadtree entities_;

            // * handlers *
            events::event_handler<events::create_entity> create_entity_handler_;
            events::event_handler<events::move_entity> move_entity_handler_;
            events::event_handler<events::remove_entity> remove_entity_handler_;
    };
}

#endif
