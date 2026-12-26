#include "component_helpers.hpp"
#include "config/animation_config.h"
#include "hud_element_builders.hpp"

void text_builders::build_text(size_t id, Vector2 position, std::string text, Font font, float font_size, float spacing, Color tint){
    component_helpers::add_hud_positional_component(id, position);
    component_helpers::add_hud_text_component(id, text, font, font_size, spacing, tint);
}