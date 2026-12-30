#ifndef FOOD_STATES_H
#define FOOD_STATES_H
#include "state.h"
#include "config/state_machine_config.h"
#include "config/animation_config.h"
#include <optional>
namespace food_state{
    class base : public state::food_state{
        public : // * constructor and op overloads
            ~base() override = default;
            base()
            : food_state(state_machine_config::food_states::base, animation_config::base_row){}
        public : // * methods 
        void transition_from(size_t entity) override;
        // ! cannot transition to 
        private : // * fields
    };
    class being_eaten : public state::food_state{
        public: // * constructor and op overloads
            ~being_eaten() override = default;
            being_eaten()
            :food_state(state_machine_config::food_states::being_eaten, animation_config::being_eaten_row){}
        public: // * methods
            void transition_to(size_t entity, std::optional<size_t> payload) override;
            // ! cannot transition from
        private: // * fields
    };
}
#endif