#include "config/cafe_config.h"
#include "config/game_config.h"
#include "dog_systems/dog_behavioural_systems.h"
#include "component.h"
#include "component_managers.hpp"
#include "config/config.h"
#include "debug_log_interface.h"
#include "dog_events.h"
#include "entity_systems/entity_systems.hpp"
#include "event_core.h"
#include "events_interface.h"
#include "raglib.h"
#include "system.h"
#include "system_events.h"
#include <algorithm>
#include <memory>
#include <string>

namespace {
    std::string position_of(size_t id){
        auto* position = component_managers::entity_positional_manager_.get_component(id);
        if(position == nullptr){ return "no position component"; }
        return raglib::vector_to_string(position->get_position());
    }
}
bool dbs::customer_table_system::customer_on_footpath(size_t customer){
    auto position = component_managers::entity_positional_manager_.get_component(customer);
    if(not position){ return false; }
    Rectangle footpath{level_config::footpath_x, level_config::footpath_y,
        level_config::footpath_width, level_config::footpath_height};
    return CheckCollisionPointRec(position->get_position(), footpath);
}
bool dbs::customer_table_system::find_table(size_t table_id){
    auto it = std::find_if(tables_.begin(), tables_.end(), [table_id](const auto& table) -> bool {
        return table.id() == table_id;
    });
    return it != tables_.end();
}
bool dbs::customer_table_system::free_tables(){
    return pick_table() != game_config::empty_entity;
}
bool dbs::customer_table_system::holds_reservation(size_t customer_id) const{
    return std::ranges::any_of(tables_, [customer_id](const table& table) -> bool {
        return table.customer() == customer_id;
    });
}             
int dbs::customer_table_system::pick_customer(){
    for(auto customer : customers_){
        if(holds_reservation(customer)){ continue; }
        auto interactor = component_managers::entity_interactor_manager_.get_component(customer);
        if(interactor and not interactor->is_interacting()){
            return static_cast<int>(customer);
        }
    }
    return game_config::empty_entity;
}
int dbs::customer_table_system::pick_table(){
    for(auto table : tables_){
        if(not table.is_available()){ continue; }
        if(component_managers::entity_interactable_manager_.get_component(table.id()) == nullptr){ continue; }
        return static_cast<int>(table.id());
    }
    return game_config::empty_entity;
}
std::optional<size_t> dbs::customer_table_system::customer_at(size_t table_id){
    auto* interactable = component_managers::entity_interactable_manager_.get_component(table_id);
    if(interactable == nullptr){ return std::nullopt; }
    for(auto slot : interactable->get_interactors()){
        if(slot.has_value() and std::ranges::find(customers_, slot.value()) != customers_.end()){
            return slot.value();
        }
    }
    return std::nullopt;
}

void dbs::customer_table_system::create_customer_dog(){
    if(time_since_dog_ >= dog_config::customer_spawn_interval){
        time_since_dog_ = 0.0f;
        auto id = systems::entity_lifespan_system::get_instance().create_customer_dog();
        debug::log("[customer_table_system::create_customer_dog, built customer] id: "
            + std::to_string(id)
            + ", spawn: " + position_of(id)
            + ", tracked customers: " + std::to_string(customers_.size()));
    }
}

void dbs::customer_table_system::customer_cleanup(){
    std::vector<size_t> departed;
    for(auto customer : customers_){
        // * a customer holding a table has arrived somewhere on purpose - an
        // * empty path queue means seated, not finished
        auto interactor = component_managers::entity_interactor_manager_.get_component(customer);
        if(interactor and interactor->is_interacting()){ continue; }
        auto movement = component_managers::entity_movement_manager_.get_component(customer);
        if(movement and movement->get_paths().empty()){
            departed.push_back(customer);
        }
    }
    for(auto id : departed){
        destroy_customer_dog(id);
    }
}
void dbs::customer_table_system::destroy_customer_dog(size_t id){
    // ? would i need a more specific remove, or should the generic be fine ?
    debug::log("[customer_table_system::destroy_customer_dog, removing customer] id: "
        + std::to_string(id)
        + ", last position: " + position_of(id)
        + ", tracked customers: " + std::to_string(customers_.size()));
    systems::entity_lifespan_system::get_instance().destroy_customer_dog(id);
    std::erase_if(customers_,  [id](auto customer) -> bool {return customer == id;});
    release_table_of(id);
}

void dbs::customer_table_system::on_customer_finished_meal(const events::customer_finished_meal& event){
    auto customer = event.get_customer_id();
    send_customer_to_exit(customer);
    release_table_of(customer);
}
void dbs::customer_table_system::on_food_placed(const events::food_placed& event){
    if(not find_table(event.get_station_id())){ return;}
    auto customer = customer_at(event.get_station_id());
    if(not customer.has_value()){ return; }
    // * emit the on order served. the waiter state change already happens from on_food_placed.
    // * this needs to handle the food and the customer transitions
    auto storage_cmp = component_managers::entity_food_storage_manager_.get_component(event.get_station_id());
    if(not storage_cmp) {return;}
    // * by this stage, the food should be on the table. it was placed in the frame prior since this is an event reaction to the interaction behaviour
    auto food_entity_id = storage_cmp->head_entity();
    std::unique_ptr<events::event> order_served = std::make_unique<events::order_served>(customer.value(), food_entity_id, event.get_station_id());
    event_interface::queue_event(order_served);
}
void dbs::customer_table_system::on_table_created(const events::table_created& event){
    register_table(event.get_id());
}
void dbs::customer_table_system::on_table_destroyed(const events::table_destroyed& event){
    unregister_table(event.get_id());
}
void dbs::customer_table_system::register_customer(size_t id){
    customers_.push_back(id);
}
void dbs::customer_table_system::register_table(size_t id){
    tables_.push_back(table(id));
}
void dbs::customer_table_system::release_table_of(size_t customer_id){
    for(auto& table : tables_){
        if(table.customer() == customer_id){ table.release(); }
    }
}
void dbs::customer_table_system::reserve_table(size_t table_id, size_t customer_id){
    for(auto& table : tables_){
        if(table.id() == table_id){ table.reserve_for(customer_id); }
    }
}
void dbs::customer_table_system::send_customer_to_exit(size_t customer_id){
    std::unique_ptr<events::event> create_path_event = std::make_unique<events::create_path_to>(
        customer_id,
        cafe_config::cafe_exit,
        path::replace,
        std::vector<Vector2>{cafe_config::cafe_entrance}
    );
    event_interface::queue_event(create_path_event);
}

void dbs::customer_table_system::send_customer_to_table(){
    auto table = pick_table();
    auto customer = pick_customer();
    if(table == game_config::empty_entity or customer == game_config::empty_entity){ return; }

    auto table_id = static_cast<size_t>(table);
    auto customer_id = static_cast<size_t>(customer);

    reserve_table(table_id, customer_id);

    debug::log("[customer_table_system::send_customer_to_table] customer: "
        + std::to_string(customer_id)
        + ", table: " + std::to_string(table_id)
        + ", via entrance: " + raglib::vector_to_string(cafe_config::cafe_entrance));

    events::create_path_to_entity create_path_event{customer_id, table_id, path::replace,
        std::vector<Vector2>{cafe_config::cafe_entrance}};
    event_interface::execute_event(create_path_event);
}
void dbs::customer_table_system::reroute_customer(size_t customer){
    int table = pick_table();
    if(table == game_config::empty_entity){
        send_customer_to_exit(customer);
    }
    else{
        // maybe not needed to be in the cafe entrace. need a way to check.
        std::vector<Vector2> checkpoints = {};
        if(customer_on_footpath(customer)){
            checkpoints = {cafe_config::cafe_entrance};
        }
        std::unique_ptr<events::event> create_path_to_table = std::make_unique<events::create_path_to_entity>(customer, table, path::replace, checkpoints);
        event_interface::queue_event(create_path_to_table);
    }
}
void dbs::customer_table_system::unregister_customer(size_t id){
    customers_.erase(std::remove(customers_.begin(), customers_.end(), id), customers_.end());
    release_table_of(id);
}
void dbs::customer_table_system::unregister_table(size_t id){
    auto table_it = tables_.end();
    for(auto it = tables_.begin(); it != tables_.end(); ++it){
        if(it->id() == id) {
            table_it = it;
            auto customer = it->customer();
            if(customer.has_value()){reroute_customer(customer.value());}
            break;
        }
    }
    if(table_it != tables_.end()){tables_.erase(table_it);};
    return;
}

void dbs::customer_table_system::update(float delta){
    time_since_dog_ += delta;
    create_customer_dog();
     
    if(not customers_.empty() and not tables_.empty()){
        send_customer_to_table();
    }
    customer_cleanup();

}