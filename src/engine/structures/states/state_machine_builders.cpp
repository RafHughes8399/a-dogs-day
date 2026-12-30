#include "config/config.h"
#include "config/state_machine_config.h"
#include "state.h"
#include "state_machine.h"
#include "states/button_states.hpp"

state_machine::state_machine state_machine_builders::build_button_state_machine(size_t button_action){
    state_machine::graph state_graph;
    state_graph.push_back(state_machine::node(state_builders::build_button_disabled_state(), {
            state_machine::edge(state_machine_config::button_enabled, state_machine_config::enabled)}));
    state_graph.push_back(state_machine::node(state_builders::build_button_enabled_state(button_action), {
            state_machine::edge(state_machine_config::button_disabled, state_machine_config::disabled),
            state_machine::edge(state_machine_config::button_state_transitions::button_hover, state_machine_config::button_states::hover)}));
    state_graph.push_back(state_machine::node(state_builders::build_button_hover_state(), {
        state_machine::edge(state_machine_config::button_state_transitions::button_hover, state_machine_config::button_states::enabled),
        state_machine::edge(state_machine_config::button_state_transitions::button_disabled, state_machine_config::button_states::disabled),
    }));
    return state_machine::state_machine(std::move(state_graph), state_machine_config::enabled);
}
state_machine::state_machine state_machine_builders::build_cooking_station_state_machine(){
    state_machine::graph state_graph;
    state_graph.push_back(state_machine::node(state_builders::build_cook_station_idle_state(), 
    {state_machine::edge(state_machine_config::player_engaged, state_machine_config::station_active)}));
    
    state_graph.push_back(state_machine::node(state_builders::build_cook_station_active_state(), 
    {state_machine::edge(state_machine_config::player_disengaged, state_machine_config::station_idle)}));
    
    return state_machine::state_machine(std::move(state_graph), state_machine_config::station_idle);

}
state_machine::state_machine state_machine_builders::build_customer_state_machine(){
    state_machine::graph state_graph;
    
    state_graph.push_back(state_machine::node(state_builders::build_customer_walking_state(),
    {state_machine::edge(dog_config::player_work_station, dog_config::customer_sitting)}));

    state_graph.push_back(state_machine::node(state_builders::build_customer_sitting_state(),
        {state_machine::edge(dog_config::order_served, dog_config::customer_eating),
            state_machine::edge(dog_config::customer_leaving, dog_config::customer_walking)}));
            
    state_graph.push_back(state_machine::node(state_builders::build_customer_eating_state(),
            {state_machine::edge(dog_config::meal_finished, dog_config::customer_walking)}));
            
    return state_machine::state_machine(std::move(state_graph), dog_config::customer_walking);
}
state_machine::state_machine state_machine_builders::build_food_state_machine(){
    state_machine::graph state_graph;
    state_graph.push_back(state_machine::node(state_builders::build_food_base_state(), {
        state_machine::edge(state_machine_config::food_state_transitions::started_eating, state_machine_config::food_states::being_eaten)
    }));
    state_graph.push_back(state_machine::node(state_builders::build_food_being_eaten_state(), {}));
    
    return state_machine::state_machine(std::move(state_graph), state_machine_config::food_states::base);
}
state_machine::state_machine state_machine_builders::build_player_state_machine(){
    state_machine::graph state_graph;

    state_graph.push_back(state_machine::node(state_builders::build_player_idle_state(),
        {state_machine::edge(dog_config::path_created, dog_config::player_walking),
         state_machine::edge(dog_config::player_work_station, dog_config::player_interacting)}));

    state_graph.push_back(state_machine::node(state_builders::build_player_walking_state(),
        {state_machine::edge(dog_config::path_finished, dog_config::player_idle),
         state_machine::edge(dog_config::player_work_station, dog_config::player_interacting)}));

    state_graph.push_back(state_machine::node(state_builders::build_player_interacting_state(),
        {state_machine::edge(dog_config::path_created, dog_config::player_walking),
         state_machine::edge(dog_config::interaction_finished, dog_config::player_idle)}));

    return state_machine::state_machine(std::move(state_graph), dog_config::player_idle);
}


state_machine::state_machine state_machine_builders::build_waiter_state_machine(){
    state_machine::graph state_graph;

    state_graph.push_back(state_machine::node(state_builders::build_waiter_stationary_state(),
        {state_machine::edge(dog_config::path_created, dog_config::waiter_idle),
         state_machine::edge(dog_config::food_collected, dog_config::waiter_carrying)}));

    state_graph.push_back(state_machine::node(state_builders::build_waiter_idle_state(),
        {state_machine::edge(dog_config::path_finished, dog_config::waiter_stationary),
         state_machine::edge(dog_config::food_collected, dog_config::waiter_carrying)}));

    state_graph.push_back(state_machine::node(state_builders::build_waiter_carrying_state(),
        {state_machine::edge(dog_config::order_served, dog_config::waiter_stationary),
        state_machine::edge(dog_config::food_placed, dog_config::waiter_stationary)
        }));

    return state_machine::state_machine(std::move(state_graph), dog_config::waiter_stationary);
}

