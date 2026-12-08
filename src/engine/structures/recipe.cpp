#include "recipe.hpp"
#include <algorithm>
#include "config.h"
#include "factories.hpp"
#include "food_config.h"
void recipe::recipe::cook(float delta){
    elapsed_ += game_config::cook_speed * delta;
    if(elapsed_ >= duration_){materialise();}
}
size_t recipe::recipe::get_food_id() const{
    return food_id_;
}
void recipe::recipe::materialise(){
    // ! need to emit some form of build event / call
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
