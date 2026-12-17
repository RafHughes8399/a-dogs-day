#include "component.h"

bool components::food_storage_component::empty() const{
    return items_.empty();
}
size_t components::food_storage_component::size() const{
    return items_.size();
}
items::food_item& components::food_storage_component::head(){
    return items_.head();
}
size_t components::food_storage_component::take(){
    auto& h = head();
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
