#include "config/config.h"
#include "entity_states.hpp"
#include "state.h"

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
    return std::make_unique<entity_states::interacting_state>(dog_config::player_interacting,
        animation_config::shared::interacting,
        interaction_config::player_dog_interactor);
}

std::unique_ptr<state::state> state_builders::build_customer_walking_state(){
    return std::make_unique<entity_states::walking_state>(dog_config::customer_walking,
        animation_config::shared::walking,
        interaction_config::customer_dog_walking_interactor);
}
std::unique_ptr<state::state> state_builders::build_customer_sitting_state(){
    return std::make_unique<entity_states::sitting_state>(dog_config::customer_sitting,
        animation_config::shared::sitting,
        interaction_config::empty_interactor);
}
std::unique_ptr<state::state> state_builders::build_customer_eating_state(){
    return std::make_unique<entity_states::eating_state>(dog_config::customer_eating,
        animation_config::shared::eating,
        interaction_config::empty_interactor);
}

std::unique_ptr<state::state> state_builders::build_waiter_stationary_state(){
    return std::make_unique<entity_states::stationary_state>(dog_config::waiter_stationary,
        animation_config::shared::idle,
        interaction_config::waiter_dog_free_interactor);
}
std::unique_ptr<state::state> state_builders::build_waiter_idle_state(){
    return std::make_unique<entity_states::idle_state>(dog_config::waiter_idle,
        animation_config::shared::walking,
        interaction_config::waiter_dog_free_interactor);
}
std::unique_ptr<state::state> state_builders::build_waiter_carrying_state(){
    return std::make_unique<entity_states::carrying_state>(dog_config::waiter_carrying,
        animation_config::shared::carrying,
        interaction_config::waiter_dog_carrying_interactor);
}

std::unique_ptr<state::state> state_builders::build_cook_station_idle_state(){
    return std::make_unique<entity_states::idle_state>(state_machine_config::station_idle, animation_config::station::idle,
        interaction_config::empty_interactor);
}
std::unique_ptr<state::state> state_builders::build_cook_station_active_state(){
    return std::make_unique<entity_states::station_active_state>(state_machine_config::station_active, animation_config::station::active);

}