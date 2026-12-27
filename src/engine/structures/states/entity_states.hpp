#ifndef ENTITY_STATES_H
#define ENTITY_STATES_H
#include "state.h"
namespace entity_states{
        class idle_state : public state::interaction_state{
        public: // * constructor and op overloads
            ~idle_state() override = default;
            idle_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : interaction_state(state_id, animation, interactions){}
        public: // * methods
            void update(size_t entity, float delta) override;
    };

    class stationary_state : public state::interaction_state{
        public: // * constructor and op overloads
            ~stationary_state() override = default;
            stationary_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : interaction_state(state_id, animation, interactions){}
        public: // * methods
            void update(size_t entity, float delta) override;
    };

    class walking_state : public state::interaction_state{
        public: // * constructor and op overloads
            ~walking_state() override = default;
            walking_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : interaction_state(state_id, animation, interactions){}
        public: // * methods
            void update(size_t entity, float delta) override;
    };

    class sitting_state : public state::interaction_state{
        public: // * constructor and op overloads
            ~sitting_state() override = default;
            sitting_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : interaction_state(state_id, animation, interactions){}
        public: // * methods
            void update(size_t entity, float delta) override;
    };

    class interacting_state : public state::interaction_state{
        public: // * constructor and op overloads
            ~interacting_state() override = default;
            interacting_state(size_t state_id, size_t animation, const std::vector<size_t>& interactions)
            : interaction_state(state_id, animation, interactions){}
        public: // * methods
            void update(size_t entity, float delta) override;
    };

    class carrying_state : public state::interaction_state{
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

    class eating_state : public state::interaction_state{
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
    class station_active_state : public state::state{
        public: // * constructor and op overloads
            ~station_active_state() override = default;
            station_active_state(size_t state_id, size_t animation)
            : state(state_id, animation){}
        public: // * methods
            void update(size_t entity, float delta) override;
    };
}
#endif