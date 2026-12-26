#include "component.h"
#include "config/game_config.h"
#include "debug_log_interface.h"
#include <string>

bool components::food_storage_component::empty() const{
    return items_.empty();
}
items::food_item& components::food_storage_component::head_item(){
    return items_.head();
}
int components::food_storage_component::head_entity(){
    return head_entity_;
}
size_t components::food_storage_component::size() const{
    return items_.size();
}
size_t components::food_storage_component::total() const{
    return items_.total();
}
size_t components::food_storage_component::take(){
    auto& h_item = head_item();
    auto h_id = h_item.get_id();
    --h_item;
    debug::log("[food_storage_component::take] item: " + std::to_string(h_id)
        + ", head count now: " + std::to_string(h_item.get_count()) + ", head entity: " + std::to_string(head_entity_));
    if(h_item.get_count() == 0){
        items_.pop();
        debug::log("[food_storage_component::take] head item exhausted, slots left: " + std::to_string(items_.size()));
    }
    return h_id;
}
Vector2 components::food_storage_component::get_item_position() const{
    return item_position_;
}
void components::food_storage_component::place(size_t food_id){
    debug::log("[food_storage_component::place] item: " + std::to_string(food_id)
        + ", slots before: " + std::to_string(items_.size()) + ", head entity: " + std::to_string(head_entity_));
    items_.push(food_id);
    debug::log("[food_storage_component::place] slots after: " + std::to_string(items_.size()));
}

void components::food_storage_component::set_head_entity(int entity){
    debug::log("[food_storage_component::set_head_entity] " + std::to_string(head_entity_) + " -> " + std::to_string(entity));
    head_entity_ = entity;
}
void components::food_storage_component::update_head(int new_head_food_id){
   head_entity_ = new_head_food_id;
}