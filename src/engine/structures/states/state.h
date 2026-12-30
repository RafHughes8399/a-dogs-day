/**
 *  a state is what an entity is doing right now: the animation it holds while
 *  it does it, the work it does each frame, and the setup and teardown either
 *  side of it. states live in a state_machine, which owns the transitions
 *  between them.
 *
 *  author: raffa, september 2026
 */
#ifndef STATE_H
#define STATE_H

#include <cstddef>
#include <memory>
#include <optional>
#include <vector>
#include "raylib.h"
#include "raymath.h"
namespace state{
    class state{
        public: // * constructor and op overloads
            virtual ~state() = default;
            state(size_t state_id, size_t animation)
            : animation_(animation), state_id_(state_id){}
            state(const state& other) = delete;
            state(state&& other) = delete;

            state& operator=(const state& other) = delete;
            state& operator=(state&& other) = delete;
        public: // * methods
            size_t get_animation() const;
            size_t get_state_id() const;
            virtual void transition_to(size_t entity, std::optional<size_t> payload = std::nullopt);
            virtual void transition_from(size_t entity);
            virtual void update(size_t entity, float delta) = 0;
        protected: // * methods and fields
            const size_t animation_;
            const size_t state_id_;
    };
    
    class interaction_state : public state{
        public: // * constructor and op overloads
            ~interaction_state() override = default;
            interaction_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : state(state_id, animation), interactions_(interactions){}
        public: // * methods
            std::vector<size_t> get_interactions() const;
            void transition_to(size_t entity, std::optional<size_t> payload) override;
        private: // * methods and fields
            const std::vector<size_t> interactions_;
    };
    class button_state : public state{
        public: // * constuctors and op overloads
            ~button_state() override = default;
            button_state(size_t state_id, size_t animation)
            :state(state_id, animation){}
        public: // * methods
            void update(size_t entity, float delta) override;
        private: // * methods and fields
    };
    class food_state : public state{
        public: // * constuctors and op overloads
            ~food_state() override = default;
            food_state(size_t state_id, size_t animation)
            :state(state_id, animation){}
        public: // * methods
            void update(size_t entity, float delta) override;
        private: // * methods and fields      
    };
}
namespace state_builders{
    
    std::unique_ptr<state::state> build_button_enabled_state(size_t action);
    std::unique_ptr<state::state> build_button_disabled_state();
    std::unique_ptr<state::state> build_button_hover_state();
    
    std::unique_ptr<state::state> build_cook_station_active_state();
    std::unique_ptr<state::state> build_cook_station_idle_state();
    
    std::unique_ptr<state::state> build_customer_walking_state();
    std::unique_ptr<state::state> build_customer_sitting_state();
    std::unique_ptr<state::state> build_customer_eating_state();
    
    std::unique_ptr<state::state> build_food_base_state();
    std::unique_ptr<state::state> build_food_being_eaten_state();

    std::unique_ptr<state::state> build_player_idle_state();
    std::unique_ptr<state::state> build_player_walking_state();
    std::unique_ptr<state::state> build_player_interacting_state();
    
    std::unique_ptr<state::state> build_waiter_stationary_state();
    std::unique_ptr<state::state> build_waiter_idle_state();
    std::unique_ptr<state::state> build_waiter_carrying_state();
}
#endif
