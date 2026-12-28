#include "animation_events.h"
#include "component_managers.hpp"
#include "entity_systems/entity_systems.hpp"
#include "system.h"
#include <optional>

void systems::animation_system::change_animation(sprite::sprite* sprite_ptr, size_t animation_index){
    if(sprite_ptr == nullptr or animation_index >= sprite_ptr->num_animations() or animation_index == sprite_ptr->get_animation_index()){return;}
    
    sprite_ptr->set_animation(animation_index);
}
void systems::animation_system::clear(){
    current_animations_.clear();
}
void systems::animation_system::on_change_animation(const events::change_animation& event){
    auto entity_renderable_cmp = component_managers::entity_renderable_manager_.get_component(event.get_entity_id());
    auto hud_renderable_cmp = component_managers::hud_renderable_manager_.get_component(event.get_entity_id());
    if(not entity_renderable_cmp and not hud_renderable_cmp) {return;}
    destroy_animations(event.get_entity_id());
    change_animation(event.get_sprite_ptr(), event.get_animation_index());
}
void systems::animation_system::on_destroyed_entity(const events::remove_entity& event){
    destroy_animations(event.get_id());
}
void systems::animation_system::on_pause_animaition(const events::pause_animation& event){
    auto animation = find_animation(event.get_current_animation_id(), event.get_renderable_id());
    if(animation == nullptr) {return;}
    auto sprite_ptr = animation->sprite_ptr_;
    destroy_animation(event.get_current_animation_id(), event.get_renderable_id());
    change_animation(sprite_ptr, event.get_target_animation_id());
}
void systems::animation_system::on_play_animation(const events::play_animation& event){
    auto entity_renderable_cmp = component_managers::entity_renderable_manager_.get_component(event.get_renderable_id());
    auto hud_renderable_cmp = component_managers::hud_renderable_manager_.get_component(event.get_renderable_id());
    if(not entity_renderable_cmp and not hud_renderable_cmp) {return;}
    auto sprite_ptr = event.get_sprite_ptr();
    create_animation(event.get_animation_id(), event.get_renderable_id(), sprite_ptr);
    // switch anim index to target
    // ! odd comment this should be verified 
}

void systems::animation_system::update(float, int frame_n){
    std::vector<animation> finished;
    for(const auto& animation : current_animations_){
        animation.sprite_ptr_->get_animation().advance(frame_n);
        if(not animation.sprite_ptr_->get_animation().playing()){
            finished.push_back(animation);
        }
    }
    for(const auto& animation : finished){
        destroy_animation(animation.animation_id_, animation.renderable_id_);
    }
}
systems::animation_system::animation* systems::animation_system::find_animation(const size_t animation_id, const size_t renderable_id){
    for(auto & animation : current_animations_){
        if(animation.renderable_id_ == renderable_id and animation.animation_id_ == animation_id){return &animation;}
    }
    return nullptr;
}

void systems::animation_system::create_animation(size_t animation_id, size_t renderable_id, sprite::sprite* sprite_ptr){
    // do a lookup on the encylopedia, tbd
    // actually we can lookup on the sprite instead of the animation encuploypedia, 
    // so really instead we must buld out that
    // however i the animation object already has all the data then we needent duplicate it ? 
    auto existing = std::find_if(current_animations_.begin(), current_animations_.end(),
        [sprite_ptr](const auto& animation) -> bool {
            return animation.sprite_ptr_ == sprite_ptr;
        });
    if(existing == current_animations_.end()){
        current_animations_.emplace_back(animation{animation_id, renderable_id, sprite_ptr});
    }
    else{
        existing->animation_id_ = animation_id;
    }
    change_animation(sprite_ptr, animation_id);
    sprite_ptr->get_animation().play();
}
void systems::animation_system::destroy_animation(size_t animation_id, size_t renderable_id){
    std::erase_if(current_animations_, [renderable_id, animation_id](const auto& animation) -> bool {
        return animation.renderable_id_ == renderable_id
        and animation.animation_id_ == animation_id;
    }); 

}
void systems::animation_system::destroy_animations(size_t renderable_id){
    std::erase_if(current_animations_, [renderable_id](const auto& animation) -> bool {
        return animation.renderable_id_ == renderable_id;
    }); 
    // siwtch anim index to prev
}
