/**
 *  a state machine is a graph of states: the node at an index holds the state
 *  whose id is that index, and its edges name the transitions out of it. an
 *  edge is an event id, so a fact the game already raises is what moves an
 *  entity from one state to the next.
 *
 *  author: raffa, september 2026
 */
#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

#include "state.h"
#include "entity_states.hpp"
#include "button_states.hpp"
namespace state_machine{
    class edge{
        public: // * constructor and op overloads
            ~edge() = default;
            edge(int transition, size_t destination)
            : transition_(transition), destination_(destination){}
            edge(const edge& other) = default;
            edge(edge&& other) = default;

            edge& operator=(const edge& other) = default;
            edge& operator=(edge&& other) = default;
        public: // * methods
            int get_transition() const;
            size_t get_destination() const;
        private: // * methods and fields
            int transition_;
            size_t destination_;
    };

    class node{
        public: // * constructor and op overloads
            ~node() = default;
            node(std::unique_ptr<state::state> node_state, std::vector<edge> edges)
            : state_(std::move(node_state)), edges_(std::move(edges)){}
            node(const node& other) = delete;
            node(node&& other) = default;

            node& operator=(const node& other) = delete;
            node& operator=(node&& other) = default;
        public: // * methods
            const std::vector<edge>& get_edges() const;
            state::state& get_state();
        private: // * methods and fields
            std::unique_ptr<state::state> state_;
            std::vector<edge> edges_;
    };

    using graph = std::vector<node>;

    class state_machine{
        public: // * constructor and op overloads
            ~state_machine() = default;
            state_machine()
            : graph_(), current_(0){}
            state_machine(graph machine_graph, size_t current)
            : graph_(std::move(machine_graph)), current_(current){}
            state_machine(const state_machine& other) = delete;
            state_machine(state_machine&& other) = default;

            state_machine& operator=(const state_machine& other) = delete;
            state_machine& operator=(state_machine&& other) = default;
        public: // * methods
            bool can_transition(int transition) const;
            size_t current() const;
            size_t num_states() const;
            state::state* get_current_state();
            void transition(size_t entity, int transition,
                std::optional<size_t> payload = std::nullopt);
            void update(size_t entity, float delta);
        private: // * methods and fields
            std::optional<size_t> destination_of(int transition) const;
            graph graph_;
            size_t current_;
    };
}
namespace state_machine_builders{
    state_machine::state_machine build_button_state_machine(size_t button_action);
    state_machine::state_machine build_cooking_station_state_machine();
    state_machine::state_machine build_customer_state_machine();
    state_machine::state_machine build_food_state_machine();
    state_machine::state_machine build_player_state_machine();
    state_machine::state_machine build_waiter_state_machine();
}
#endif
