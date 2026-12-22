#include "item_stack.hpp"

bool item_stack::item_stack::can_place_item() const{
    return size() < capcity_;
}
bool item_stack::item_stack::empty() const { 
    return size() == 0;
}
// ? i think you've got these mixed up, they should be accessing the back not the front
items::food_item& item_stack::item_stack::head(){
    return items_.back();
}

size_t item_stack::item_stack::get_capacity(){
    return capcity_;
}

// size is the number of item objects - does not consider count 
size_t item_stack::item_stack::size() const{
    return items_.size();
}
size_t item_stack::item_stack::take(){
    auto& h = head();
    auto h_id = h.get_id();
    --h;
    if(h.get_count() == 0){
        pop();
    }
    return h_id;
}
// total is the number of total items - does consider count
size_t item_stack::item_stack::total() const{
    size_t count = 0;
    for(auto item : items_){
        count += item.get_count();
    }
    return count;
}
void item_stack::item_stack::place(size_t item_id){
    if(can_place_item()){
        push(item_id);
    }
}void item_stack::item_stack::pop(){
    if(not empty()){
        items_.pop_back();
    }
}
void item_stack::item_stack::push(size_t item_id){
   if(empty()){
        items_.push_back(items::food_item(item_id));
   }
   else{
    auto& h = head();
    if(h.get_id() == item_id and h.get_count() < STACK_LIMIT){
        ++h;
    }
    else{
        items_.push_back(items::food_item(item_id));
    }
   }
}
