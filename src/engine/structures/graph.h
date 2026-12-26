/**
 * level_graph: the walkable node/edge graph backing pathfinding and decoration
 * placement for a level. Split out of level.h; the method definitions live in
 * graph.cpp.
 */
#ifndef GRAPH_H
#define GRAPH_H

#include <cmath>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <set>
#include <utility>
#include <vector>

#include "config/config.h"
#include "events.h"
#include "events_interface.h"
#include "queries.h"
#include "query_interface.h"
#include "raylib.h"

namespace graph{
    class level_graph{
            public: // * types
                // node and edge definitions
                struct node{
                    public: // * constructor and op overloads
                    bool operator==(const node& other) const {
                        return id_ == other.id_;
                    }
                    bool operator<(const node& other) const {
                        return id_ < other.id_;
                    }
                    public: // * methods and fields
                    int id_;
                    Vector2 position_;
                    std::set<int> entities_; // ids of the entities currently occupying this node - empty means unoccupied
                };

                struct edge{
                    public: // * constructor and op overloads
                    bool operator==(const edge& other){
                        return destination_ == other.destination_ and std::fabs(weight_ - other.weight_) <= 0.0001f;
                    }
                    public: // * methods and fields
                    node* destination_;
                    float weight_;
                    int decoration_ = graph_config::empty_node; // -1 means empty, there is no decoration, any other number refers to the id of the decoration stored within
                };
            private: // * types
            // node types
            enum nodes{
                corner = 1,
                perimeter = 2,
                interior = 3
            };
            public: // * constructor and op overloads
            ~level_graph(){
                if(not answers_queries_){ return; }
                query_interface::unsubscribe<queries::can_place_decoration>(can_place_decoration_handler_);
                query_interface::unsubscribe<queries::path_query>(path_query_handler_);
            }
            level_graph(int width, int height)
            : level_graph(Rectangle{0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height)}, true){}

            level_graph(Rectangle area, bool answer_queries)
            : answers_queries_(answer_queries),
            num_rows_(static_cast<int>(std::ceil(area.height / level_config::edge_weight))),
            row_length_(static_cast<int>(std::ceil(area.width / level_config::edge_weight))),
            area_(area),
            graph_({}),
            can_place_decoration_handler_([this](const queries::can_place_decoration& query) -> queries::query_result {return can_place_decoration(query);}),
            path_query_handler_([this](const queries::path_query& query) -> queries::query_result {return get_path(query);}){
                // ! columns is x, rows is y
                build_nodes();
                build_edges();
                if(not answers_queries_){ return; }
                query_interface::subscribe<queries::can_place_decoration>(can_place_decoration_handler_);
                query_interface::subscribe<queries::path_query>(path_query_handler_);
            }

            level_graph(const level_graph& other) = delete;
            level_graph(level_graph&& other) = delete;


            level_graph& operator=(const level_graph& other) = delete;
            level_graph& operator=(level_graph&& other) = delete;
            friend bool operator==(const level_graph& a, const level_graph& b){
                return &a == &b;
            }
            public: // * methods
            bool box_in_area(Rectangle box);
            bool can_place_decoration(const queries::can_place_decoration& query);
            bool is_node_occupied(int node_id, size_t target_entity, std::optional<size_t> destination_entity);
            bool position_in_area(Vector2 position);
            int occupant_at(Vector2 position);
            node* get_node(size_t node_id);
            node* nearest_node_at(Vector2 position);
            node* node_at(Vector2 position);
            Rectangle get_area() const;
            size_t occupied_node_count();
            std::vector<Vector2> find_path(Vector2 start, Vector2 end, Vector2 direction, size_t target_entity, std::optional<size_t> destination_entity);
            std::vector<Vector2> get_path(const queries::path_query& query);
            void insert_edge(int source_num, node& destination, float weight);
            void insert_node(int id, Vector2 position);
            void remove_entity(Rectangle rectangle, int id);
            void render(Rectangle frame);
            void reset();
            void update_entity(Rectangle rectangle, int id);
#ifdef DOG_DAYS_TESTING
            int cell_at_index(Vector2 position){
                int node_index = graph_config::empty_node;
                if(not cell_at(position, node_index)){ return graph_config::empty_node; }
                return node_index;
            }
            int nearest_node_index(Vector2 position){
                int node_index = graph_config::empty_node;
                if(not nearest_node(position, node_index)){ return graph_config::empty_node; }
                return node_index;
            }
            std::vector<Vector2> occupied_node_positions(){
                std::vector<Vector2> positions;
                for(auto& entry : graph_){
                    if(not entry.first.entities_.empty()){ positions.push_back(entry.first.position_); }
                }
                return positions;
            }
#endif
            private: // * methods and fields
            // builder
            bool cell_at(Vector2 position, int& node_index);
            bool check_for_decoration(Rectangle rectangle, int id);
            bool diagonal_step_clear(int source_id, int destination_id, size_t target_entity);
            bool is_node_closer(int current_id, int next_id, int end_id);
            bool is_node_empty(int node_id);
            bool is_node_occupied(int node_id, int decoration_id);
            bool is_on_map(Vector2 position);
            bool nearest_node(Vector2 position, int& node_index);
            bool path_node_for(Vector2 position, Vector2 heading, int& node_index);
            bool to_index(int row, int column, int& node_index);
            int categorise_node(int row, int column);
            std::vector<edge> build_corner_edges(int row, int column);
            std::vector<edge> build_interior_edges(int row, int column);
            std::vector<edge> build_perimeter_edges(int row, int column);
            std::vector<int> bfs(int start_id, int end_id, size_t target_entity, std::optional<size_t> destination_entity);
            std::vector<Vector2> make_position_path(std::vector<Vector2>& position_path, std::vector<int>& visited, size_t start_id, size_t end_id);
            void build_edges();
            void build_nodes();
            bool answers_queries_;
            // fields
            int num_rows_;
            int row_length_;
            Rectangle area_;
            std::vector<std::pair<node, std::vector<edge>>> graph_;

            // * handlers *
            queries::query_handler<queries::can_place_decoration> can_place_decoration_handler_;
            queries::query_handler<queries::path_query> path_query_handler_;
    };
}

#endif
