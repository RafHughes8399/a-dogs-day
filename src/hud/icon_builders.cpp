#include "component_helpers.hpp"
#include "hud_element_builders.hpp"

void icon_builders::build_recipe_icon(size_t id, Vector2 position, components::recipes_component* recipes){
    component_helpers::add_hud_positional_component(id, position);
    component_helpers::add_hud_hidden_component(id);
    component_helpers::add_hud_recipe_icon_component(id, recipes);
}
