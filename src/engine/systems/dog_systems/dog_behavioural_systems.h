#ifndef DOG_BEHAVIOURAL_SYSTEMS_H
#define DOG_BEHAVIOURAL_SYSTEMS_H
#include <vector>
#include "config/config.h"
#include "dog_events.h"
#include "event_core.h"
#include "events_interface.h"
#include "raylib.h"
#include "raglib.h"
#include "system_events.h"
#include "component.h"
#include "component_helpers.hpp"
#include "component_managers.hpp"
#include <algorithm>
#include <optional>
#include <random>
namespace dbs {
    enum table_status{
        available = 0,
        reserved,
        occupied
    };
    class registered_table{
        public: // * constructor and op overloads
            ~registered_table() = default;
            registered_table(size_t id, size_t status = table_status::available)
            : id_(id), status_(status), customer_(std::nullopt){}
            registered_table(const registered_table& other) = default;
            registered_table(registered_table&& other) = default;

            registered_table& operator=(const registered_table& other) = default;
            registered_table& operator=(registered_table&& other) = default;
        public: // * methods
            size_t id() const{ return id_; }
            size_t status() const{ return status_; }
            std::optional<size_t> customer() const{ return customer_; }
            void release(){
                status_ = table_status::available;
                customer_ = std::nullopt;
            }
            void reserve_for(size_t customer){
                status_ = table_status::reserved;
                customer_ = customer;
            }
            void set_status(size_t status){ status_ = status; }
        private: // * methods and fields
            size_t id_;
            size_t status_;
            std::optional<size_t> customer_;
    };
    class customer_table_system{
        public: // * constructor and op overloads
            // TODO (25 / 8 / 26) must listen to table construction and deletion, can create a new event for it and update teh builders
            // TODO and destroyers to emit those events
            static customer_table_system& get_instance(){
                static customer_table_system instance;
                return instance;
            }
            ~customer_table_system(){
                event_interface::unsubscribe<events::customer_finished_meal>(customer_finished_meal_handler_);
                event_interface::unsubscribe<events::order_served>(order_served_handler_);
            }
            customer_table_system(const customer_table_system& other) = delete;
            customer_table_system(customer_table_system&& other) = delete;
            customer_table_system& operator=(const customer_table_system& other) = delete;
            customer_table_system& operator=(customer_table_system&& other) = delete;
        public: // * methods
            bool free_tables();
            bool holds_reservation(size_t customer_id) const;
            int pick_customer();
            int pick_table();
            std::optional<size_t> customer_at(size_t table_id);
            // teardown between test scenarios - the singleton outlives them
            void clear(){
                customers_.clear();
                tables_.clear();
                time_since_dog_ = 0.0f;
            }
            void create_customer_dog();
            void customer_cleanup();
            void destroy_customer_dog(size_t id);
            void on_customer_finished_meal(const events::customer_finished_meal& event);
            void on_order_served(const events::order_served& event);
            void register_customer(size_t id);
            void register_table(size_t id);
            void release_table_of(size_t customer_id);
            void reserve_table(size_t table_id, size_t customer_id);
            void send_customer_to_exit(size_t customer_id);
            void send_customer_to_table();
            void unregister_customer(size_t id);
            void unregister_table(size_t id);
            // create_dog
            // destroy_dog
            void update(float delta);
#ifdef DOG_DAYS_TESTING
            const std::vector<size_t>& get_customers() const{
                return customers_;
            }
            const std::vector<registered_table>& get_tables() const{
                return tables_;
            }
#endif
        private: // * constructor
            // check dog enter cafe
            //
            customer_table_system()
            : tables_({}), customers_({}), 
            customer_finished_meal_handler_([this](const events::customer_finished_meal& event) -> void {on_customer_finished_meal(event);}),
            order_served_handler_([this](const events::order_served& event) -> void { on_order_served(event);}){
                event_interface::subscribe<events::customer_finished_meal>(customer_finished_meal_handler_);
                event_interface::subscribe<events::order_served>(order_served_handler_);
            }
        private: // * methods and fields
            // const Rectangle cafe_entrace_;
            float time_since_dog_ = 0.0f;
            std::vector<registered_table> tables_;
            std::vector<size_t> customers_;

            // * handlers *
            events::event_handler<events::customer_finished_meal> customer_finished_meal_handler_; 
            events::event_handler<events::order_served> order_served_handler_; 
    };
    class eating_system{
        public: // * constructor and op overloads
            static eating_system& get_instance(){
                static eating_system instance;
                return instance;
            }
            ~eating_system() = default;
            eating_system(const eating_system& other) = delete;
            eating_system(eating_system&& other) = delete;
            
            eating_system& operator=(const eating_system& other) = delete;
            eating_system& operator=(eating_system&& other) = delete;
        public: // * methods
            
        private: // * constructor
            eating_system() = default;
            
        private: // * methods and fields
    };
    class idle_waiter{
        public: // * constructor and op overloads
            ~idle_waiter() = default;
            idle_waiter(size_t id)
            : id_(id){}
            idle_waiter(const idle_waiter& other) = default;
            idle_waiter(idle_waiter&& other) = default;

            idle_waiter& operator=(const idle_waiter& other) = default;
            idle_waiter& operator=(idle_waiter&& other) = default;
        public: // * methods
            size_t id() const{
                return id_;
            }
        private: // * methods and fields
            size_t id_;
    };
    class waiter_idling_system {
        public: // * constructor and op overloads
            static waiter_idling_system& get_instance(){
                static waiter_idling_system instance;
                return instance;
            }
            ~waiter_idling_system() = default;
            waiter_idling_system(const waiter_idling_system& other) = delete;
            waiter_idling_system(waiter_idling_system&& other) = delete;

            waiter_idling_system& operator=(const waiter_idling_system& other) = delete;
            waiter_idling_system& operator=(waiter_idling_system&& other) = delete;
        public: // * methods
            bool build_paths(size_t waiter, size_t points, Rectangle bounds);
            bool is_idle(size_t waiter);
            std::optional<Rectangle> determine_idle_bounds(size_t waiter);
            std::vector<Vector2> pick_points(const std::vector<Vector2>& candidates, size_t points);
            std::vector<Vector2> walkable_positions(Rectangle bounds);
            void clear();
            void order_points(Vector2 from, std::vector<Vector2>& points);
            void register_waiter(size_t waiter_id);
            void unregister_waiter(size_t waiter_id);
            void update(float delta, int frame);
#ifdef DOG_DAYS_TESTING
            const std::vector<idle_waiter>& get_waiters() const{
                return waiters_;
            }
#endif
        private: // * constructor
            waiter_idling_system()
            : rng_(std::random_device{}()), waiters_(){}
        private: // * methods and fields
            bool roll_wander();
            std::mt19937 rng_;
            std::vector<idle_waiter> waiters_;
    };
    class cooking_system {
        public: // * constructor and op overloads
            static cooking_system& get_instance(){
                static cooking_system instance;
                return instance;
            }
            ~cooking_system(){
                event_interface::unsubscribe<events::cook_station_created>(cook_station_created_handler_);
                event_interface::unsubscribe<events::cook_station_destroyed>(cook_station_destroyed_handler_);
            }
            cooking_system(const cooking_system& other) = delete;
            cooking_system(cooking_system&& other) = delete;
            cooking_system& operator=(const cooking_system& other) = delete;
            cooking_system& operator=(cooking_system&& other) = delete;
        public: // * methods
            void clear(){
                cooking_stations_.clear();
            }
            void on_cook_station_created(const events::cook_station_created& event);
            void on_cook_station_destroyed(const events::cook_station_destroyed& event);
            void on_counter_created(const events::counter_created& event);
            void on_counter_destroyed(const events::counter_destroyed& event);
            void on_recipe_completed(const events::recipe_completed& event);
            void register_station(std::vector<size_t>&, size_t id);
            void unregister_station(std::vector<size_t>&, size_t id);
            void update(float delta);
#ifdef DOG_DAYS_TESTING
            const std::vector<size_t>& get_cooking_stations() const{
                return cooking_stations_;
            }
#endif
        private: // * constructor
            cooking_system()
            : cooking_stations_({}),
            cook_station_created_handler_([this](const events::cook_station_created& event) -> void { on_cook_station_created(event); }),
            cook_station_destroyed_handler_([this](const events::cook_station_destroyed& event) -> void { on_cook_station_destroyed(event); }),
            counter_created_handler_([this](const events::counter_created& event) -> void { on_counter_created(event); }),
            counter_destroyed_handler_([this](const events::counter_destroyed& event) -> void { on_counter_destroyed(event); }),
            recipe_completed_handler_([this](const events::recipe_completed& event) -> void { on_recipe_completed(event); }){
                event_interface::subscribe<events::cook_station_created>(cook_station_created_handler_);
                event_interface::subscribe<events::cook_station_destroyed>(cook_station_destroyed_handler_);
                event_interface::subscribe<events::counter_created>(counter_created_handler_);
                event_interface::subscribe<events::counter_destroyed>(counter_destroyed_handler_);
                event_interface::subscribe<events::recipe_completed>(recipe_completed_handler_);
            }
        private: // * methods and fields
            // there's a choice to make these just store the active ones, could be worthwhile ? its more like adding and removing but less to iterate over ? they could be sets, that would solve the
            // i mean there's not going to be that many so its not super important tbh and this is fine enough
            std::vector<size_t> cooking_stations_;
            std::vector<size_t> counters_;

            // * handlers *
            events::event_handler<events::cook_station_created> cook_station_created_handler_;
            events::event_handler<events::cook_station_destroyed> cook_station_destroyed_handler_;
            events::event_handler<events::counter_created>  counter_created_handler_;
            events::event_handler<events::counter_destroyed>  counter_destroyed_handler_;
            events::event_handler<events::recipe_completed> recipe_completed_handler_;
    };
}

#endif
