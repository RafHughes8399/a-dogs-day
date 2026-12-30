#include "state.h"
#include "component_helpers.hpp"
#include "component_managers.hpp"
#include "config/animation_config.h"
#include "config/hud_config.h"
#include "debug_log_interface.h"
#include "debug_logger.h"
#include "config/config.h"
#include "event_core.h"
#include "events.h"
#include "events_interface.h"
#include <memory>
#include <string>
#include "entity_states.hpp"
#include "button_states.hpp"
#include "food_states.hpp"
#include "animation_events.h"
#include "hud_systems/hud_systems.hpp"
// * ----------------- parent state implementation --------------------- * //
size_t state::state::get_animation() const{
    return animation_;
}

size_t state::state::get_state_id() const{
    return state_id_;
}
void state::state::transition_to(size_t entity, std::optional<size_t> payload){
    (void) entity;
    (void) payload;
}
void state::state::transition_from(size_t entity){
    (void) entity;
}


std::vector<size_t> state::interaction_state::get_interactions() const{
    return interactions_;
}
void state::interaction_state::transition_to(size_t entity, std::optional<size_t> payload){
    (void) payload;
    auto interactor = component_managers::entity_interactor_manager_.get_component(entity);
    if(interactor){ interactor->set_interactions(interactions_); }
}

// * --------------------- entity state implementation --------------------------------/
void entity_states::idle_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
}

void entity_states::stationary_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
}

void entity_states::walking_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
}

void entity_states::sitting_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
}

void entity_states::interacting_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
}
std::optional<size_t> entity_states::carrying_state::get_carried_item() const{
    return carried_item_;
}
void entity_states::carrying_state::transition_to(size_t entity, std::optional<size_t> payload){
    interaction_state::transition_to(entity, payload);
    // pplay the waiter dog pickup animation
    // start carrying the food
    // i need the previous position too

    carried_item_ = payload;
}
void entity_states::carrying_state::transition_from(size_t entity){
    (void) entity;
    carried_item_ = std::nullopt;
}

void entity_states::carrying_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
    // need some way to track the previous position
    // 

}
float entity_states::eating_state::get_elapsed() const{
    return elapsed_;
}
void entity_states::eating_state::transition_to(size_t entity, std::optional<size_t> payload){
    interaction_state::transition_to(entity, payload);
    elapsed_ = 0.0f;
}

void entity_states::eating_state::update(size_t entity, float delta){
    if(elapsed_ >= dog_config::eating_duration_s){ return; }

    elapsed_ += delta;
    debug::log("[dog eating state update] : eating elapsed : " + std::to_string(elapsed_) 
    + " duration cap: " + std::to_string(dog_config::eating_duration_s));
    if(elapsed_ >= dog_config::eating_duration_s){
        std::unique_ptr<events::event> event = std::make_unique<events::customer_finished_meal>(entity);
        event_interface::queue_event(event);
    }
}
void entity_states::station_active_state::update(size_t entity, float delta){
    auto recipes = component_managers::entity_recipes_manager_.get_component(entity);
    if(not recipes or recipes->get_recipes().empty()){
        debug::log("[station_active_state::update] station: " + std::to_string(entity) + " - no recipes component, nothing to cook");
        return;
    }
    recipes->get_selected_recipe().cook(delta);
}


// * --------------------------- button state implementaiton ----------------------------  *//
void state::button_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
}
void button_states::enabled_state::transition_to(size_t entity, std::optional<size_t> payload){
    (void) payload;
    // figure out exactly the mecanics of this before we go ahead and implement
    // * transitioning to this state means registering the components agian if they do not exist
    // * i think these should call the hoverable system to clean it up in case it is being hovered 
    if(not component_managers::hud_hoverable_manager_.get_component(entity)){
        component_helpers::add_hud_hoverable_component(entity, hud_config::button_hover_scale);
    }
    if(not component_managers::hud_clickable_manager_.get_component(entity)){
        component_helpers::add_hud_clickable_component(entity, button_action_, click_payload_);
    }
    auto hud_renderable_cmp = component_managers::hud_renderable_manager_.get_component(entity);
    if(not hud_renderable_cmp) {return;}
    auto sprite_part = hud_renderable_cmp->get_body(0); // TODO clean up magic number, i know its zero but there should be a cleaner way. but that's not so necessary right now
                                                                    // maybe a config setup can specify the indices  for each ty 
    auto sprite_ptr = sprite_part->get_sprite_ptr();
    std::unique_ptr<events::event> change_animation = std::make_unique<events::change_animation>(entity, animation_, sprite_ptr);
    event_interface::queue_event(change_animation);
    // and set the animation, not necessarily playing an animation, just setting one
    
    // like we need to distinguish between playing and pausin. but that can come later with the art i suppose, focus on this for now
}

void button_states::disabled_state::transition_to(size_t entity, std::optional<size_t> payload){
    (void) payload;
    // figure out exactly the mechanics before we go ahead and implement
    // * transitioning to this state means unregsitering the clickable and hoverable components
    component_helpers::unregister_hud_clickable_component(entity);
    hud_systems::hover_system::get_instance().unregister_hover_component(entity);
    // * and change the animation
    auto hud_renderable_cmp = component_managers::hud_renderable_manager_.get_component(entity);
    if(not hud_renderable_cmp) {return;}
    auto sprite_part = hud_renderable_cmp->get_body(0); // TODO clean up magic number, i know its zero but there should be a cleaner way. but that's not so necessary right now
                                                                    // maybe a config setup can specify the indices  for each ty 
    auto sprite_ptr = sprite_part->get_sprite_ptr();
    std::unique_ptr<events::event> change_animation = std::make_unique<events::change_animation>(entity, animation_, sprite_ptr);
    event_interface::queue_event(change_animation);
}

void button_states::hover_state::transition_to(size_t entity, std::optional<size_t> payload){
    auto hud_renderable_cmp = component_managers::hud_renderable_manager_.get_component(entity);
    if(not hud_renderable_cmp) {return;}
    auto sprite_part = hud_renderable_cmp->get_body(0); // TODO clean up magic number, i know its zero but there should be a cleaner way. but that's not so necessary right now
                                                                    // maybe a config setup can specify the indices  for each ty 
    auto sprite_ptr = sprite_part->get_sprite_ptr();
    std::unique_ptr<events::event> change_animation = std::make_unique<events::change_animation>(entity, animation_, sprite_ptr);
    event_interface::queue_event(change_animation);
}

void state::food_state::update(size_t entity, float delta){
    (void) entity;
    (void) delta;
    return;
}

void food_state::base::transition_from(size_t entity){
    (void) entity;
}

void food_state::being_eaten::transition_to(size_t entity, std::optional<size_t> payload){
    (void) payload;
    // ! animation event
    auto renderable_cmp = component_managers::hud_renderable_manager_.get_component(entity);
    if(not renderable_cmp) {return;}
    auto sprite_part = renderable_cmp->get_body(0); // TODO clean up magic number, i know its zero but there should be a cleaner way. but that's not so necessary right now
                                                                    // maybe a config setup can specify the indices  for each ty 
    auto sprite_ptr = sprite_part->get_sprite_ptr();
    std::unique_ptr<events::event> play_animation = std::make_unique<events::play_animation>(animation_config::being_eaten_row, entity, sprite_ptr);
    event_interface::queue_event(play_animation);
}