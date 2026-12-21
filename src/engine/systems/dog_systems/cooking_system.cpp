#include "dog_systems/dog_behavioural_systems.h"
#include "component_managers.hpp"
#include "debug_log_interface.h"
#include <algorithm>
#include <string>
void dbs::cooking_system::on_cook_station_created(const events::cook_station_created& event){
    register_station(cooking_stations_, event.get_id());
}
void dbs::cooking_system::on_cook_station_destroyed(const events::cook_station_destroyed& event){
    unregister_station(cooking_stations_, event.get_id());
}
void dbs::cooking_system::on_counter_created(const events::counter_created& event){
    register_station(counters_, event.get_id());
}
void dbs::cooking_system::on_counter_destroyed(const events::counter_destroyed& event){
    unregister_station(counters_, event.get_id());
}

void dbs::cooking_system::on_recipe_completed(const events::recipe_completed& event){
    // get the recipe
    size_t recipe = event.get_recipe();
    debug::log("[cooking_system::on_recipe_completed] consumed recipe_completed, food: " + std::to_string(recipe));
    if(counters_.empty()) {
        debug::log("[cooking_system::on_recipe_completed] no counters registered, dropping food: " + std::to_string(recipe));
        return;
    }
    size_t counter = counters_[0];
    auto counter_storage_cmp = component_managers::entity_food_storage_manager_.get_component(counter);
    if(not counter_storage_cmp){
        debug::log("[cooking_system::on_recipe_completed] counter: " + std::to_string(counter) + " has no storage component, dropping food: " + std::to_string(recipe));
        return;
    }
    component_helpers::add_stored_food(counter, entity_config::counter_sprite_slots::counter_food, recipe);
    debug::log("[cooking_system::on_recipe_completed] placed food: " + std::to_string(recipe) + " on counter: " + std::to_string(counter));
}

void dbs::cooking_system::register_station(std::vector<size_t>& stations, size_t id){
    stations.push_back(id);
}
void dbs::cooking_system::unregister_station(std::vector<size_t>& stations, size_t id){
    std::erase_if(stations, [id](auto station) -> bool { return station == id; });
}
void dbs::cooking_system::update(float delta){
    (void) delta;
}