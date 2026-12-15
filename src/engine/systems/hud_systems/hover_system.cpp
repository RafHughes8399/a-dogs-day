#include "events.h"
#include "events_interface.h"
#include "config/game_config.h"
#include "hud_systems.hpp"

void hud_systems::hover_system::hover(size_t id){
    if(static_cast<int>(id) == hovered_element_id_){ return; }
    events::hover_hud_entity hovered{hovered_element_id_, static_cast<int>(id), pre_hover_position};
    hovered_element_id_ = static_cast<int>(id);
    auto element = component_managers::hud_positional_manager_.get_component(id);
    if(not element) {return;}
    
    pre_hover_position = element->get_position();


    event_interface::execute_event(hovered);
}
void hud_systems::hover_system::unhover(){
    if(hovered_element_id_ == game_config::empty_entity){ return; }
    events::hover_hud_entity hovered{hovered_element_id_, game_config::empty_entity, pre_hover_position};
    hovered_element_id_ = game_config::empty_entity;
    pre_hover_position = game_config::dead_vector;
    event_interface::execute_event(hovered);
}
void hud_systems::hover_system::on_removed_hud_element(const events::remove_hud_element& event){
    if(static_cast<int>(event.get_id()) == hovered_element_id_){
        unhover();
    }
}
