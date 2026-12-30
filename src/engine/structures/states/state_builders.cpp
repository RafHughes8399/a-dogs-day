#include "config/animation_config.h"
#include "config/config.h"
#include "config/state_machine_config.h"
#include "entity_states.hpp"
#include "state.h"
#include "states/button_states.hpp"
#include "states/food_states.hpp"

std::unique_ptr<state::state> state_builders::build_button_enabled_state(size_t action){
    return std::make_unique<button_states::enabled_state>(action);
}
std::unique_ptr<state::state> state_builders::build_button_disabled_state(){
    return std::make_unique<button_states::disabled_state>();
}
std::unique_ptr<state::state> state_builders::build_button_hover_state(){
    return std::make_unique<button_states::hover_state>();
}
std::unique_ptr<state::state> state_builders::build_cook_station_idle_state(){
    return std::make_unique<entity_states::idle_state>(state_machine_config::station_idle, animation_config::station::idle,
        interaction_config::empty_interactor);
}
std::unique_ptr<state::state> state_builders::build_cook_station_active_state(){
    return std::make_unique<entity_states::station_active_state>();
}

std::unique_ptr<state::state> state_builders::build_customer_walking_state(){
    return std::make_unique<entity_states::walking_state>(dog_config::customer_walking,
        animation_config::shared::walking,
        interaction_config::customer_dog_walking_interactor);
}
std::unique_ptr<state::state> state_builders::build_customer_sitting_state(){
    return std::make_unique<entity_states::sitting_state>(interaction_config::empty_interactor);
}
std::unique_ptr<state::state> state_builders::build_customer_eating_state(){
    return std::make_unique<entity_states::eating_state>(interaction_config::empty_interactor);
}

std::unique_ptr<state::state> state_builders::build_food_base_state(){
    return std::make_unique<food_state::base>();
}
std::unique_ptr<state::state> state_builders::build_food_being_eaten_state(){
    return std::make_unique<food_state::being_eaten>();
}

std::unique_ptr<state::state> state_builders::build_player_idle_state(){
    return std::make_unique<entity_states::idle_state>(dog_config::player_idle,
        animation_config::shared::idle,
        interaction_config::player_dog_interactor);
}
std::unique_ptr<state::state> state_builders::build_player_walking_state(){
    return std::make_unique<entity_states::walking_state>(dog_config::player_walking,
        animation_config::shared::walking,
        interaction_config::player_dog_interactor);
}
std::unique_ptr<state::state> state_builders::build_player_interacting_state(){
    return std::make_unique<entity_states::interacting_state>(interaction_config::player_dog_interactor);
}

std::unique_ptr<state::state> state_builders::build_waiter_stationary_state(){
    return std::make_unique<entity_states::stationary_state>(interaction_config::waiter_dog_free_interactor);
}
std::unique_ptr<state::state> state_builders::build_waiter_idle_state(){
    return std::make_unique<entity_states::idle_state>(dog_config::waiter_idle,
        animation_config::shared::walking,
        interaction_config::waiter_dog_free_interactor);
}
std::unique_ptr<state::state> state_builders::build_waiter_carrying_state(){
    return std::make_unique<entity_states::carrying_state>(interaction_config::waiter_dog_carrying_interactor);
}

