#ifndef BUTTON_STATES_H
#define BUTTON_STATES_H
#include "config/animation_config.h"
#include "config/state_machine_config.h"
#include "config/type_config.h"
#include "state.h"
namespace button_states{
    class disabled_state : public state::button_state{
            public : // * constructor and op overloads
            ~disabled_state() override = default;
            disabled_state()
            :button_state(state_machine_config::disabled, animation_config::greyscale_row){}
            
            public : // * methods
            void transition_to(size_t entity, std::optional<size_t> payload) override;
        private : // * fields

    };
    class enabled_state : public state::button_state{
        public : // * constructor and op overloads
            ~enabled_state() override = default;
            enabled_state(size_t action, type_config::click_payload payload = {})
            :button_state(state_machine_config::enabled, animation_config::base_row), button_action_(action), click_payload_(payload){}
            
        public : // * methods
            void transition_to(size_t entity, std::optional<size_t> payload) override;
            private : // * fields
                size_t button_action_;
                type_config::click_payload click_payload_;  
    };
    class hover_state : public state::button_state{
        public : // * constructor and op overloads
            ~hover_state() override = default;
            hover_state()
            :button_state(state_machine_config::hover, animation_config::hover_row){}
            
        public : // * methods
            // ! consider the case where you are hovering over a button and then an entity interactions with the station, what happens
            // TODO test this case
            void transition_to(size_t entity, std::optional<size_t> payload) override;
        private : // * fields
    };
}
#endif