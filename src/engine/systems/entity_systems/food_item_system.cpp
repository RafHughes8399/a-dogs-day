#include "component_managers.hpp"
#include "config/game_config.h"
#include "entity_systems/entity_systems.hpp"
#include "system.h"
#include "component_helpers.hpp"

// here we return the item that is then to be used in create_food_from_item to create the food entity
std::optional<size_t> systems::food_item_system::take_item(size_t counter_id){
    auto food = component_helpers::take_stored_food(counter_id,
        entity_config::counter_sprite_slots::counter_food);
    // update the head of the component
    // two paths, if empty destroy the entity, if not, update the renderable cmp
    auto storage_cmp = component_managers::entity_food_storage_manager_.get_component(counter_id)l
    auto renderable_cmp = compoenn
    if(not storage_cmp) {return;}
    if(storage_cmp->empty()){
        auto head_enity = storage_cmp->head_entity();
        entity_lifespan_system::get_instance().destroy_food(head_enity);
        storage_cmp->set_head_entity(game_config::empty_entity);
    }
    else{
        
    }
    return food;
}

void systems::food_item_system::place_item(size_t counter_id, size_t item){
    component_helpers::add_stored_food(counter_id,
        entity_config::counter_sprite_slots::counter_food, item);

    // and update the head of the component, if not there, create an entity, otherwise update the renderable cmp

}
