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
        public:
            ~registered_table() = default;
            registered_table(size_t id, size_t status = table_status::available)
            : id_(id), status_(status), customer_(std::nullopt){}
            registered_table(const registered_table& other) = default;
            registered_table(registered_table&& other) = default;

            registered_table& operator=(const registered_table& other) = default;
            registered_table& operator=(registered_table&& other) = default;

            size_t id() const{ return id_; }
            size_t status() const{ return status_; }
            void set_status(size_t status){ status_ = status; }
            std::optional<size_t> customer() const{ return customer_; }
            void reserve_for(size_t customer){
                status_ = table_status::reserved;
                customer_ = customer;
            }
            void release(){
                status_ = table_status::available;
                customer_ = std::nullopt;
            }
        private:
            size_t id_;
            size_t status_;
            std::optional<size_t> customer_;
    };
    class customer_table_system{
        public:
            // TODO (25 / 8 / 26) must listen to table construction and deletion, can create a new event for it and update teh builders
            // TODO and destroyers to emit those events
            ~customer_table_system(){
                event_interface::unsubscribe<events::customer_finished_meal>(customer_finished_meal_handler_);
                event_interface::unsubscribe<events::order_served>(order_served_handler_);
            }
            customer_table_system()
            : customers_({}), tables_({}), 
            customer_finished_meal_handler_([this](const events::customer_finished_meal& event) -> void {on_customer_finished_meal(event);}),
            order_served_handler_([this](const events::order_served& event) -> void { on_order_served(event);}){
                event_interface::subscribe<events::customer_finished_meal>(customer_finished_meal_handler_);
                event_interface::subscribe<events::order_served>(order_served_handler_);
            }
            customer_table_system(const customer_table_system& other) = delete;
            customer_table_system(customer_table_system&& other) = delete;
            customer_table_system& operator=(const customer_table_system& other) = delete;
            customer_table_system& operator=(customer_table_system&& other) = delete;
                    
                    // create_dog
                    // destroy_dog

            void update(float delta);
            void create_customer_dog();
            void destroy_customer_dog(size_t id);
            void register_customer(size_t id);
            void unregister_customer(size_t id);
            void register_table(size_t id);
            void unregister_table(size_t id);
            void reserve_table(size_t table_id, size_t customer_id);
            void release_table_of(size_t customer_id);
            bool holds_reservation(size_t customer_id) const;
                
                    
            bool free_tables();
            int pick_table();
            int pick_customer();
            void customer_cleanup();
            void send_customer_to_table();
            void send_customer_to_exit(size_t customer_id);
            std::optional<size_t> customer_at(size_t table_id);
            void on_order_served(const events::order_served& event);
            void on_customer_finished_meal(const events::customer_finished_meal& event);

#ifdef DOG_DAYS_TESTING
                    const std::vector<size_t>& get_customers() const{
                        return customers_;
                    }
                    const std::vector<registered_table>& get_tables() const{
                        return tables_;
                    }
#endif
                // teardown between test scenarios - the singleton outlives them
            void clear(){
                customers_.clear();
                tables_.clear();
                time_since_dog_ = 0.0f;
            }
                // check dog enter cafe
                //
        private:
            // const Rectangle cafe_entrace_;
            float time_since_dog_ = 0.0f;
            std::vector<size_t> customers_;
            std::vector<registered_table> tables_;

            events::event_handler<events::customer_finished_meal> customer_finished_meal_handler_; 
            events::event_handler<events::order_served> order_served_handler_; 

    };
    class idle_waiter{
        public:
            ~idle_waiter() = default;
            idle_waiter(size_t id)
            : id_(id){}
            idle_waiter(const idle_waiter& other) = default;
            idle_waiter(idle_waiter&& other) = default;

            idle_waiter& operator=(const idle_waiter& other) = default;
            idle_waiter& operator=(idle_waiter&& other) = default;

            size_t id() const{
                return id_;
            }
        private:
            size_t id_;
    };
    class waiter_idling_system {
        public:
            ~waiter_idling_system() = default;
            waiter_idling_system()
            : waiters_(), rng_(std::random_device{}()){}
            waiter_idling_system(const waiter_idling_system& other) = default;
            waiter_idling_system(waiter_idling_system&& other) = default;

            waiter_idling_system& operator=(const waiter_idling_system& other) = default;
            waiter_idling_system& operator=(waiter_idling_system&& other) = default;

            void register_waiter(size_t waiter_id);
            void unregister_waiter(size_t waiter_id);
            void clear();


            bool is_idle(size_t waiter);
            std::optional<Rectangle> determine_idle_bounds(size_t waiter);
            std::vector<Vector2> walkable_positions(Rectangle bounds);
            std::vector<Vector2> pick_points(const std::vector<Vector2>& candidates, size_t points);
            void order_points(Vector2 from, std::vector<Vector2>& points);
            bool build_paths(size_t waiter, size_t points, Rectangle bounds);
            void update(float delta, int frame);
#ifdef DOG_DAYS_TESTING
            const std::vector<idle_waiter>& get_waiters() const{
                return waiters_;
            }
#endif

        private:
            bool roll_wander();

            std::vector<idle_waiter> waiters_;
            std::mt19937 rng_;
    };
    class cooking_system {
        public:
            ~cooking_system(){
                event_interface::unsubscribe<events::cook_station_created>(cook_station_created_handler_);
                event_interface::unsubscribe<events::cook_station_destroyed>(cook_station_destroyed_handler_);
            }
            cooking_system()
            : cooking_stations_({}),
            counter_created_handler_([this](const events::counter_created& event) -> void { on_counter_created(event); }),
            counter_destroyed_handler_([this](const events::counter_destroyed& event) -> void { on_counter_destroyed(event); }),
            cook_station_created_handler_([this](const events::cook_station_created& event) -> void { on_cook_station_created(event); }),
            cook_station_destroyed_handler_([this](const events::cook_station_destroyed& event) -> void { on_cook_station_destroyed(event); }),
            recipe_completed_handler_([this](const events::recipe_completed& event) -> void { on_recipe_completed(event); }){
                event_interface::subscribe<events::cook_station_created>(cook_station_created_handler_);
                event_interface::subscribe<events::cook_station_destroyed>(cook_station_destroyed_handler_);
                event_interface::subscribe<events::counter_created>(counter_created_handler_);
                event_interface::subscribe<events::counter_destroyed>(counter_destroyed_handler_);
                event_interface::subscribe<events::recipe_completed>(recipe_completed_handler_);
            }
            cooking_system(const cooking_system& other) = delete;
            cooking_system(cooking_system&& other) = delete;
            cooking_system& operator=(const cooking_system& other) = delete;
            cooking_system& operator=(cooking_system&& other) = delete;

            void register_station(std::vector<size_t>&, size_t id);
            void unregister_station(std::vector<size_t>&, size_t id);
            void on_cook_station_created(const events::cook_station_created& event);
            void on_cook_station_destroyed(const events::cook_station_destroyed& event);
            void on_counter_created(const events::counter_created& event);
            void on_counter_destroyed(const events::counter_destroyed& event);

            void on_recipe_completed(const events::recipe_completed& event);
            void update(float delta);

            void clear(){
                cooking_stations_.clear();
            }
#ifdef DOG_DAYS_TESTING
            const std::vector<size_t>& get_cooking_stations() const{
                return cooking_stations_;
            }
#endif
        private:
            // there's a choice to make these just store the active ones, could be worthwhile ? its more like adding and removing but less to iterate over ? they could be sets, that would solve the
            // i mean there's not going to be that many so its not super important tbh and this is fine enough
            std::vector<size_t> cooking_stations_;
            std::vector<size_t> counters_;

            events::event_handler<events::counter_created>  counter_created_handler_;
            events::event_handler<events::counter_destroyed>  counter_destroyed_handler_;
            events::event_handler<events::cook_station_created> cook_station_created_handler_;
            events::event_handler<events::cook_station_destroyed> cook_station_destroyed_handler_;
            events::event_handler<events::recipe_completed> recipe_completed_handler_;
    };
    
    class eating_system{

    };
}

#endif
