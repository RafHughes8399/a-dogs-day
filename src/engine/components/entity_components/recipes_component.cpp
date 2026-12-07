#include "component.h"
#include <algorithm>

void components::recipes_component::select_recipe(size_t index){
    if(index < recipes_.size()){
        selected_recipe_ = index;
    }
}
void components::recipes_component::next_recipe(){
    if(recipes_.empty()){ return; }
    selected_recipe_ = (selected_recipe_ + 1) % recipes_.size();
}
void components::recipes_component::previous_recipe(){
    if(recipes_.empty()){ return; }
    selected_recipe_ = (selected_recipe_ + recipes_.size() - 1) % recipes_.size();
}
recipe::recipe* components::recipes_component::find_recipe(size_t food){
    auto found = std::find_if(recipes_.begin(), recipes_.end(),
        [food](const recipe::recipe& candidate) -> bool { return candidate.get_food_id() == food; });
    return found == recipes_.end() ? nullptr : &*found;
}
std::vector<recipe::recipe>& components::recipes_component::get_selected_recipes(){
    return recipes_;
}
recipe::recipe& components::recipes_component::get_selected_recipe(){
    return recipes_[selected_recipe_];
}