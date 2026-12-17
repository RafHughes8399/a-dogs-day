#include "recipe.hpp"
#include <algorithm>
#include "config/config.h"
#include "debug_log_interface.h"
#include "factories.hpp"
#include "config/food_config.h"
#include <string>
void recipe::recipe::cook(float delta){
    elapsed_ += game_config::cook_speed * delta;
    if(elapsed_ >= duration_){complete();}
}
size_t recipe::recipe::get_food_id() const{
    return food_id_;
}
void recipe::recipe::complete(){
    // ! need to emit some form of build event / call
    debug::log("[recipe::complete] food: " + std::to_string(food_id_) + " - cooking finished, queuing recipe_completed");
    elapsed_ = 0;
    std::unique_ptr<events::event> recipe_complete = std::make_unique<events::recipe_completed>(food_id_);
    event_interface::queue_event(recipe_complete);
    debug::log("[recipe::complete] food: " + std::to_string(food_id_) + " - recipe_completed queued");
}
sprite::sprite& recipe::recipe::get_sprite(){
    return sprite_;
}
std::vector<recipe::recipe> recipe_builders::build_recipes(const std::vector<size_t>& recipe_ids){
    auto recipes = std::vector<recipe::recipe>{};
    for(auto recipe : recipe_ids){
        auto sprite = factories::food_factory::get_instance().build_food_sprite(recipe);
        recipes.emplace_back(recipe, food_config::cook_duration, sprite);
    }
    return recipes;
}
