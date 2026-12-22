#include "component.h"
#include "component_managers.hpp"
#include "config/game_config.h"
#include "entity_systems/entity_systems.hpp"
#include "factories.hpp"
#include "system.h"
#include "component_helpers.hpp"
#include <optional>

std::optional<size_t> systems::food_item_system::take_item(size_t counter_id){
    // * here we return a haed entity of the item that was taken
    // * i suppose some extra explanation is helpful. the component and stack takes give us the item ids

    // * but the interaction system expects an entity id that can be carried, so here we get the head before taking, then take

    // * after taking we recalibrate the head
    // ! pre taking, get the head so we know what entity

    // * 1 component prep
    auto storage_cmp = component_managers::entity_food_storage_manager_.get_component(counter_id);
    auto renderable_cmp = component_managers::entity_renderable_manager_.get_component(counter_id);
    if(not storage_cmp or not renderable_cmp) {
        debug::log("[food_item_system::take_item] head entity update SKIPPED by early return");
        return game_config::empty_entity;
    }
    // * 2 get the head entity
    auto head_entity = storage_cmp->head_entity();
    debug::log("[food_item_system::take_item] counter: " + std::to_string(counter_id));
    auto food_id_opt = component_helpers::take_stored_food(counter_id,
        entity_config::counter_sprite_slots::counter_food);
    // * 2a. check if it exists 
    if(not food_id_opt.has_value() or head_entity == game_config::empty_entity){
        return std::nullopt;
    }
    size_t head = static_cast<size_t>(head_entity);
    debug::log("[food_item_system::take_item] took: " + (food_id_opt.has_value() ? std::to_string(food_id_opt.value()) : std::string("nothing"))
        + ", storage cmp: " + std::string(storage_cmp ? "yes" : "no")
        + ", renderable cmp: " + std::string(renderable_cmp ? "yes" : "no"));
    debug::log("[food_item_system::take_item] head entity: " + std::to_string(head_entity)
        + ", head item: " + std::to_string(food_id_opt.value_or(game_config::empty_entity)) + ", storage empty: " + std::string(storage_cmp->empty() ? "yes" : "no"));
    
    // ! post take check if empty or not empty so we know how to treat the head
    // * 3 if it does, then handle the two cases where the component is empty
    if(storage_cmp->empty()){
        entity_lifespan_system::get_instance().destroy_food(head);
        storage_cmp->set_head_entity(game_config::empty_entity);
    }
    else{
        // ! this is wrong for take, it should create a new entity not a new sprite
        /**
        auto food_sprite = factories::food_factory::get_instance().build_food_sprite(food_id);
        std::vector<std::vector<sprite::sprite>> food_sprites = {
            {food_sprite}
        };
        component_helpers::set_entity_sprites(head_entity, food_sprites);
        */
        // * atp we take the entity so we need to create a new one for the new head
        auto new_head_entity = entity_lifespan_system::get_instance().create_food(food_id_opt.value(), storage_cmp->get_item_position());
        storage_cmp->set_head_entity(new_head_entity);
    }
    return head;
}

void systems::food_item_system::place_item(size_t counter_id, size_t item){
    debug::log("[food_item_system::place_item] counter: " + std::to_string(counter_id) + ", item: " + std::to_string(item));
    component_helpers::add_stored_food(counter_id,
        entity_config::counter_sprite_slots::counter_food, item);

    // and update the head of the component, if not there, create an entity, otherwise update the renderable cmp
    auto storage_cmp = component_managers::entity_food_storage_manager_.get_component(counter_id);
    auto renderable_cmp = component_managers::entity_renderable_manager_.get_component(counter_id);
    debug::log("[food_item_system::place_item] storage cmp: " + std::string(storage_cmp ? "yes" : "no")
        + ", renderable cmp: " + std::string(renderable_cmp ? "yes" : "no"));
    if(not storage_cmp or not renderable_cmp) {
        debug::log("[food_item_system::place_item] head entity update SKIPPED by early return");
        return;
    }
    auto head_entity = storage_cmp->head_entity();
    auto head_food_id = storage_cmp->head_item().get_id();
    debug::log("[food_item_system::place_item] head entity: " + std::to_string(head_entity)
        + ", head item: " + std::to_string(head_food_id));


    // ! don't worry the placed entity is destroyed in the interaction_system leg of this chain 
    if(head_entity == game_config::empty_entity){
        // make a new entity
        auto new_head_entity = entity_lifespan_system::get_instance().create_food(head_food_id, storage_cmp->get_item_position());
        storage_cmp->set_head_entity(new_head_entity);
    }
    else{
        auto food_sprite = factories::food_factory::get_instance().build_food_sprite(head_food_id);
        std::vector<std::vector<sprite::sprite>> food_sprites = {
            {food_sprite}
        };
        component_helpers::set_entity_sprites(head_entity, food_sprites);
    }
}
