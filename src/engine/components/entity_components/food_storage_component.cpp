#include "component.h"
#include "config/game_config.h"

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
size_t components::food_storage_component::take(){
    auto& h = head_item();
    auto h_id = h.get_id();
    --h;
    if(h.get_count() == 0){
        items_.pop();
    }

    return h_id;
}
void components::food_storage_component::place(size_t food_id){
    items_.push(food_id);
}

void components::food_storage_component::set_head_entity(int entity){
    head_entity_ = entity;
}
void components::food_storage_component::update_head(int new_head_food_id){
   head_entity_ = new_head_food_id;
}