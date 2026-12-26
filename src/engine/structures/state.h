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
            virtual void transition_to(size_t entity, std::optional<size_t> payload);
            virtual void transition_from(size_t entity);
            virtual void update(size_t entity, float delta) = 0;
        private: // * methods and fields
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

    class idle_state : public interaction_state{
        public: // * constructor and op overloads
            ~idle_state() override = default;
            idle_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : interaction_state(state_id, animation, interactions){}
        public: // * methods
            void update(size_t entity, float delta) override;
    };

    class stationary_state : public interaction_state{
        public: // * constructor and op overloads
            ~stationary_state() override = default;
            stationary_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : interaction_state(state_id, animation, interactions){}
        public: // * methods
            void update(size_t entity, float delta) override;
    };

    class walking_state : public interaction_state{
        public: // * constructor and op overloads
            ~walking_state() override = default;
            walking_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : interaction_state(state_id, animation, interactions){}
        public: // * methods
            void update(size_t entity, float delta) override;
    };

    class sitting_state : public interaction_state{
        public: // * constructor and op overloads
            ~sitting_state() override = default;
            sitting_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : interaction_state(state_id, animation, interactions){}
        public: // * methods
            void update(size_t entity, float delta) override;
    };

    class interacting_state : public interaction_state{
        public: // * constructor and op overloads
            ~interacting_state() override = default;
            interacting_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : interaction_state(state_id, animation, interactions){}
        public: // * methods
            void update(size_t entity, float delta) override;
    };

    class carrying_state : public interaction_state{
        public: // * constructor and op overloads
            ~carrying_state() override = default;
            carrying_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : interaction_state(state_id, animation, interactions), carried_item_(std::nullopt), 
            previous_dog_position_(Vector2Zero()){}
        public: // * methods
            std::optional<size_t> get_carried_item() const;
            void transition_to(size_t entity, std::optional<size_t> payload) override;
            void transition_from(size_t entity) override;
            void update(size_t entity, float delta) override;
        private: // * methods and fields
            std::optional<size_t> carried_item_;
            Vector2 previous_dog_position_;
    };

    class eating_state : public interaction_state{
        public: // * constructor and op overloads
            ~eating_state() override = default;
            eating_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : interaction_state(state_id, animation, interactions), elapsed_(0.0f){}
        public: // * methods
            float get_elapsed() const;
            void transition_to(size_t entity, std::optional<size_t> payload) override;
            void update(size_t entity, float delta) override;
        private: // * methods and fields
            float elapsed_;
    };
    class station_active_state : public state{
        public: // * constructor and op overloads
            ~station_active_state() override = default;
            station_active_state(size_t state_id, size_t animation)
            : state(state_id, animation){}
        public: // * methods
            void update(size_t entity, float delta) override;
    };
}
namespace state_builders{
    std::unique_ptr<state::state> build_player_idle_state();
    std::unique_ptr<state::state> build_player_walking_state();
    std::unique_ptr<state::state> build_player_interacting_state();

    std::unique_ptr<state::state> build_customer_walking_state();
    std::unique_ptr<state::state> build_customer_sitting_state();
    std::unique_ptr<state::state> build_customer_eating_state();

    std::unique_ptr<state::state> build_waiter_stationary_state();
    std::unique_ptr<state::state> build_waiter_idle_state();
    std::unique_ptr<state::state> build_waiter_carrying_state();

    std::unique_ptr<state::state> build_cook_station_idle_state();
    std::unique_ptr<state::state> build_cook_station_active_state();
}
#endif
