#include "config/config.h"
#include "config/game_config.h"
#include "events_interface.h"
#include <algorithm>
#include <memory>
#include "config/state_machine_config.h"
#include "dog_events.h"
#include "button_events.hpp"
#include "entity_systems/entity_systems.hpp"
#include "interaction_events.h"
#include "states/button_states.hpp"
#include "system.h"
#include "component_managers.hpp"

void systems::state_machine_system::on_button_disabled(const events::button_disabled& event){
    transition(event.get_button_id(), state_machine_config::button_state_transitions::button_disabled);
}
void systems::state_machine_system::on_button_enabled(const events::button_enabled& event){
    transition(event.get_button_id(), state_machine_config::button_state_transitions::button_enabled);
}
void systems::state_machine_system::on_button_hover(const events::button_hover& event){
    int unhover_button = event.get_unhovered_button_id();
    int hover_button = event.get_hovered_button_id();
    
    // current hover transition it to hover
    if(hover_button != game_config::empty_entity){
        transition(static_cast<size_t>(hover_button), event.get_static_type());
    }
    if(unhover_button != game_config::empty_entity){
        transition(static_cast<size_t>(unhover_button), event.get_static_type());
    }
    return;  
}
void systems::state_machine_system::on_collected_food(const events::waiter_collected_food& event){
    transition(event.get_waiter_id(), dog_config::food_collected, event.get_food_id());
}
void systems::state_machine_system::on_completed_path(const events::dog_completed_path& event){
    transition(event.get_id(), dog_config::path_finished);
}
void systems::state_machine_system::on_created_hud_element(const events::create_hud_element& event){
    auto interactable = component_managers::entity_interactable_manager_.get_component(event.get_owner());
    if(not interactable or not interactable->has_interactor()) {return;}
    std::unique_ptr<events::event> disabled = std::make_unique<events::button_disabled>(event.get_id());
    event_interface::queue_event(disabled);
}
void systems::state_machine_system::on_customer_left(const events::customer_dog_left& event){
    transition(event.get_customer_id(), dog_config::customer_leaving);
}
void systems::state_machine_system::on_finished_meal(const events::customer_finished_meal& event){
    transition(event.get_customer_id(), dog_config::meal_finished);
}
void systems::state_machine_system::on_food_placed(const events::food_placed& event){
    transition(event.get_waiter_id(), dog_config::food_placed);
}
void systems::state_machine_system::on_interaction_finished(const events::interaction_finished& event){
    debug::log("[state_machine_system::on_interaction_finished] CLEANUP - interactor: "
        + std::to_string(event.get_interactor_id())
        + ", interactee: " + std::to_string(event.get_interactee_id()));
    transition(event.get_interactor_id(), dog_config::interaction_finished);
    auto* interactable = component_managers::entity_interactable_manager_.get_component(event.get_interactee_id());
    if(interactable and interactable->has_interactor()){
        debug::log("[state_machine_system::on_interaction_finished] CLEANUP - interactee: "
            + std::to_string(event.get_interactee_id())
            + " still has an interactor, player_disengaged NOT sent");
        return;
    }
    transition(event.get_interactee_id(), state_machine_config::player_disengaged);
    transition_buttons(event.get_interactee_id(), state_machine_config::button_state_transitions::button_enabled);
}
void systems::state_machine_system::on_interaction_started(const events::interaction_started& event){
    transition_buttons(event.get_interactee_id(), state_machine_config::button_state_transitions::button_disabled);
}
void systems::state_machine_system::on_order_served(const events::order_served& event){
    // transition the cusomter and the food 
    transition(event.get_customer_id(), dog_config::order_served);
    transition(event.get_food_id(), dog_config::order_served);

}
void systems::state_machine_system::on_player_work_station(const events::player_work_station& event){
    debug::log("[state_machine_system::on_player_work_station] START - interactor: "
        + std::to_string(event.get_player_dog_id())
        + ", interactee: " + std::to_string(event.get_station_id()));
    transition(event.get_player_dog_id(), dog_config::player_work_station);
    transition(event.get_station_id(), state_machine_config::player_engaged);
}

void systems::state_machine_system::on_started_path(const events::dog_started_path& event){
    transition(event.get_id(), dog_config::path_created);
}

void systems::state_machine_system::transition(size_t entity, int transition,
    std::optional<size_t> payload){
    auto* component = component_managers::entity_state_machine_manager_.get_component(entity);
    if(not component){
        component = component_managers::hud_state_machine_manager_.get_component(entity);
    }
    if(not component){
        debug::log("[state_machine_system::transition] entity: " + std::to_string(entity)
            + ", transition: " + std::to_string(transition)
            + " - NO STATE MACHINE, skipped");
        return;
    }

    auto& machine = component->get_machine();
    if(not machine.can_transition(transition)){
        debug::log("[state_machine_system::transition] entity: " + std::to_string(entity)
            + ", transition: " + std::to_string(transition)
            + " - NO EDGE out of state: " + std::to_string(machine.current()) + ", state unchanged");
        return;
    }

    auto previous = machine.current();
    // *this function handles the transition to and on transition to 
    machine.transition(entity, transition, payload);
    debug::log("[state_machine_system::transition] entity: " + std::to_string(entity)
        + ", transition: " + std::to_string(transition)
        + ", state: " + std::to_string(previous) + " -> " + std::to_string(machine.current()));
}

void systems::state_machine_system::update(float delta){
    for(auto& [entity, component] : component_managers::entity_state_machine_manager_){
        component.get_machine().update(entity, delta);
    }
}


void systems::state_machine_system::transition_buttons(size_t entity, size_t transition_id){
    auto hud_cmp = component_managers::hud_manager_.get_component(entity);
    if(not hud_cmp){return;}
    std::for_each(hud_cmp->get_elements().begin(), hud_cmp->get_elements().end(), [this, transition_id] (auto& hud_element) -> void{
        transition(hud_element, transition_id);
    });
}