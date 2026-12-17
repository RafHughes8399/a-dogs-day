#include "factories.hpp"
void factories::food_factory::build_food(size_t food, size_t entity_id, Vector2 position){
    auto food_builder = food_builders_[food];
    food_builder(entity_id, position);
}

sprite::sprite factories::food_factory::build_food_sprite(size_t food_id, Vector2 offset){
    return food_sprite_builders_[food_id](offset);
}