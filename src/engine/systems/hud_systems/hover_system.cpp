#include "animation_events.h"
#include "component_managers.hpp"
#include "config/animation_config.h"
#include "event_core.h"
#include "events.h"
#include "events_interface.h"
#include "config/game_config.h"
#include "hud_systems.hpp"
#include <memory>

void hud_systems::hover_system::hover(size_t id){
    if(static_cast<int>(id) == hovered_element_id_){ return; }
    events::hover_hud_entity hovered{hovered_element_id_, static_cast<int>(id), pre_hover_position};
    if(hovered_element_id_ != game_config::empty_entity){
        events::pause_animation pause_previous{animation_config::hover_row, animation_config::base_row,
            static_cast<size_t>(hovered_element_id_)};
        event_interface::execute_event(pause_previous);
    }
    hovered_element_id_ = static_cast<int>(id);
    auto element = component_managers::hud_positional_manager_.get_component(id);
    if(not element) {return;}
    
    pre_hover_position = element->get_position();

    // here is where the animation changing should occur
    auto renderable_cmp = component_managers::hud_renderable_manager_.get_component(id);
    if(not renderable_cmp) {return;}
    auto sprite_part = renderable_cmp->get_body(0); // TODO clean up magic number, i know its zero but there should be a cleaner way. but that's not so necessary right now
                                                                    // maybe a config setup can specify the indices  for each ty 
    auto sprite_ptr = sprite_part->get_sprite_ptr();
    std::unique_ptr<events::event> play_animation = std::make_unique<events::play_animation>(animation_config::hover_row, id, sprite_ptr);
    
    event_interface::execute_event(hovered);
    event_interface::execute_event(*play_animation);
}
void hud_systems::hover_system::unhover(){
    if(hovered_element_id_ == game_config::empty_entity){ return; }
    events::hover_hud_entity hovered{hovered_element_id_, game_config::empty_entity, pre_hover_position};
    hovered_element_id_ = game_config::empty_entity;
    pre_hover_position = game_config::dead_vector;

    std::unique_ptr<events::event> pause_animation = std::make_unique<events::pause_animation>(animation_config::hover_row, animation_config::base_row,
        static_cast<size_t>(hovered.get_previous_hovered()));
    event_interface::execute_event(hovered);
    event_interface::execute_event(*pause_animation);
    // here is where hte animation changing back should occur 
}
void hud_systems::hover_system::on_removed_hud_element(const events::remove_hud_element& event){
    if(static_cast<int>(event.get_id()) == hovered_element_id_){
        unhover();
    }
}
