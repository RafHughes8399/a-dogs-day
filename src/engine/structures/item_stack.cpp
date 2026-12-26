#include "item_stack.hpp"
#include "debug_log_interface.h"
#include <string>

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
    if(empty()){
        debug::log("[item_stack::take] stack is empty, nothing to take");
        return 0;
    }
    auto& h = head();
    auto h_id = h.get_id();
    --h;
    debug::log("[item_stack::take] item: " + std::to_string(h_id)
        + ", count now: " + std::to_string(h.get_count()) + ", slots: " + std::to_string(size()));
    if(h.get_count() == 0){
        pop();
        debug::log("[item_stack::take] head emptied and popped, slots: " + std::to_string(size()));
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
bool item_stack::item_stack::place(size_t item_id){
    if(can_place_item()){
        push(item_id);
        return true;
    }
    else{
        debug::log("[item_stack::place] REJECTED item: " + std::to_string(item_id)
            + ", stack full, slots: " + std::to_string(size()) + "/" + std::to_string(capcity_));
        return false;
    }
}void item_stack::item_stack::pop(){
    debug::log("[item_stack::pop] slots before: " + std::to_string(size()));
    if(not empty()){
        items_.pop_back();
    }
}
void item_stack::item_stack::push(size_t item_id){
   if(empty()){
        items_.push_back(items::food_item(item_id));
        debug::log("[item_stack::push] item: " + std::to_string(item_id) + ", new slot on empty stack, slots: " + std::to_string(size()));
   }
   else{
    auto& h = head();
    if(h.get_id() == item_id and h.get_count() < STACK_LIMIT){
        ++h;
        debug::log("[item_stack::push] item: " + std::to_string(item_id) + ", stacked onto head, count now: "
            + std::to_string(h.get_count()) + ", slots: " + std::to_string(size()));
    }
    else{
        items_.push_back(items::food_item(item_id));
        debug::log("[item_stack::push] item: " + std::to_string(item_id) + ", new slot (head is "
            + std::to_string(h.get_id()) + " x" + std::to_string(h.get_count()) + "), slots: " + std::to_string(size()));
    }
   }
}
