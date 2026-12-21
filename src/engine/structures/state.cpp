#include "state.h"
#include "component_managers.hpp"
#include "debug_log_interface.h"
#include "debug_logger.h"
#include "config/config.h"
#include "events.h"
#include "events_interface.h"
#include <string>
size_t state::state::get_animation() const{
    return animation_;
}

size_t state::state::get_state_id() const{
    return state_id_;
}
void state::state::on_transitioned_to(size_t entity, std::optional<size_t> payload){
    (void) entity;
    (void) payload;
}
void state::state::transitioning_to(size_t entity){
    (void) entity;
}

void state::idle_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
}

void state::stationary_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
}

void state::walking_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
}

void state::sitting_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
}

void state::interacting_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
}
std::optional<size_t> state::carrying_state::get_carried_item() const{
    return carried_item_;
}
void state::carrying_state::on_transitioned_to(size_t entity, std::optional<size_t> payload){
    (void) entity;
    // pplay the waiter dog pickup animation
    // start carrying the food
    // i need the previous position too

    carried_item_ = payload;
}
void state::carrying_state::transitioning_to(size_t entity){
    (void) entity;
    carried_item_ = std::nullopt;
}

void state::carrying_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
    // need some way to track the previous position
    // 

}
int state::eating_state::get_elapsed() const{
    return elapsed_;
}
void state::eating_state::on_transitioned_to(size_t entity, std::optional<size_t> payload){
    (void) entity;
    (void) payload;
    elapsed_ = 0;
}

void state::eating_state::update(size_t entity, float delta){
    (void) delta;
    if(elapsed_ >= dog_config::eating_duration){ return; }

    elapsed_++;
    debug::log("[dog eating state update] : eating elapsed : " + std::to_string(elapsed_) 
    + " duration cap: " + std::to_string(dog_config::eating_duration));
    if(elapsed_ >= dog_config::eating_duration){
        std::unique_ptr<events::event> event = std::make_unique<events::customer_finished_meal>(entity);
        event_interface::queue_event(event);
    }
}
void state::station_active_state::on_transitioned_to(size_t entity, std::optional<size_t> payload){
    (void) entity;
    (void) payload;
}void state::station_active_state::update(size_t entity, float delta){
    auto* recipes = component_managers::entity_recipes_manager_.get_component(entity);
    if(not recipes or recipes->get_recipes().empty()){
        debug::log("[station_active_state::update] station: " + std::to_string(entity) + " - no recipes component, nothing to cook");
        return;
    }
    recipes->get_selected_recipe().cook(delta);
}
