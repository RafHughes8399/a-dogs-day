#include "graph.h"
#include "config/game_config.h"
bool graph::level_graph::box_in_area(Rectangle box){
    return position_in_area({box.x, box.y}) and position_in_area({box.x + box.width, box.y + box.height});
}

// ----------------------------------------- level graph ----------------------------------------- //
// ---------------- query handlers ----------------
bool graph::level_graph::can_place_decoration(const queries::can_place_decoration& query){
    auto query_rectangle = query.get_decoration_rectangle();
    return  not check_for_decoration(query_rectangle, query.get_decoration_id()); // is there no decoration
}
bool graph::level_graph::is_node_occupied(int node_id, size_t target_entity, std::optional<size_t> destination_entity){
    for(auto occupant : get_node(static_cast<size_t>(node_id))->entities_){
        auto id = static_cast<size_t>(occupant);
        if(id != target_entity and destination_entity != id){ return true; }
    }
    return false;
}

bool graph::level_graph::position_in_area(Vector2 position){
    return area_.x <= position.x and position.x < area_.x + area_.width
    and area_.y <= position.y and position.y < area_.y + area_.height;
}
int graph::level_graph::occupant_at(Vector2 position){
    int node_index = 0;
    if(not cell_at(position, node_index)){ return graph_config::empty_node; }
    auto& occupants = graph_[static_cast<size_t>(node_index)].first.entities_;
    return occupants.empty() ? graph_config::empty_node : *occupants.begin();
}

graph::level_graph::node* graph::level_graph::get_node(size_t node_id){
    // is it just as simple as 
    return &graph_[static_cast<size_t>(node_id)].first;
}
graph::level_graph::node* graph::level_graph::nearest_node_at(Vector2 position){
    int node_index = 0;
    if(not nearest_node(position, node_index)){ return nullptr; }
    return get_node(static_cast<size_t>(node_index));
}
graph::level_graph::node* graph::level_graph::node_at(Vector2 position){
    int node_index = 0;
    if(not cell_at(position, node_index)){ return nullptr; }
    return get_node(static_cast<size_t>(node_index));
}
Rectangle graph::level_graph::get_area() const{
    return area_;
}
size_t graph::level_graph::occupied_node_count(){
    size_t occupied = 0;
    for(auto& entry : graph_){
        if(not entry.first.entities_.empty()){ ++occupied; }
    }
    return occupied;
}

// TODO (25 / 8 / 26) refactor this so i can pathfind on less strict paths. like half multiples of edges. like as long as we remain on
// TODO one axis of change it is ok, but can be more free question mark, perhaps less rigid movement ?
std::vector<Vector2> graph::level_graph::find_path(Vector2 start, Vector2 end, Vector2 direction, size_t target_entity, std::optional<size_t> destination_entity){
    int start_node = 0;
    int end_node = 0;
    if(not path_node_for(start, direction, start_node)){ return {}; }
    if(not nearest_node(end, end_node)){ return {}; }
    
    // * here is where the start and end are clamped, they should be bookended by the raw values */
    auto node_path = bfs(start_node, end_node, target_entity, destination_entity);

    std::vector<Vector2> position_path = {};
    make_position_path(position_path, node_path, static_cast<size_t>(start_node), static_cast<size_t>(end_node));
    if(position_path.empty()){ return {}; }
    position_path.back() = end;
    return position_path;
} 

std::vector<Vector2> graph::level_graph::get_path(const queries::path_query& query){
    return find_path(query.get_source(), query.get_destination(), query.get_direction(),
        static_cast<size_t>(game_config::empty_entity), std::nullopt);
}
void graph::level_graph::insert_edge(int source_num, node& destination, float weight){
    (void) source_num;
    (void) destination;
    (void) weight;
    return;
}
void graph::level_graph::insert_node(int id, Vector2 position){
    // node is built with a number and at position
    graph_.push_back(std::make_pair(node{id, position, {}}, std::vector<edge>{}));
    return;
}
void graph::level_graph::remove_entity(Rectangle rectangle, int id){
    // Same bounds as update_entity - only erase this entity's own claim on a cell,
    // so another occupant registered on the same cell (e.g. a station under a dog
    // passing through) is left untouched.
    auto first_col = area_.x + std::floor((rectangle.x - area_.x) / level_config::edge_weight) * level_config::edge_weight;
    auto first_row = area_.y + std::floor((rectangle.y - area_.y) / level_config::edge_weight) * level_config::edge_weight;
    for(auto col = first_col; col < rectangle.x + rectangle.width; col += level_config::edge_weight){
        for(auto row = first_row; row < rectangle.y + rectangle.height; row += level_config::edge_weight){
            auto position = Vector2{col, row};
            int node_index = 0;
            if(not cell_at(position, node_index)){ continue; }

            graph_[static_cast<size_t>(node_index)].first.entities_.erase(id);
        }
    }
}

// ---------------- debug render ----------------
void graph::level_graph::render(Rectangle frame){
    for(auto x = frame.x; x <= frame.x + frame.width; x += level_config::edge_weight){
        for(auto y = frame.y; y <= frame.y + frame.height; y += level_config::edge_weight){
            int index = 0;
            if(not cell_at(Vector2{x, y}, index)){ continue; }
            auto position = graph_[static_cast<size_t>(index)].first.position_;
            if(graph_[static_cast<size_t>(index)].first.entities_.empty()){
                DrawCircle(static_cast<int>(position.x), static_cast<int>(position.y), 15, DARKGREEN);
            }
            else{
                DrawCircle(static_cast<int>(position.x), static_cast<int>(position.y), 15, RED);
            }
            DrawText(TextFormat("%d", graph_[static_cast<size_t>(index)].first.id_),
                static_cast<int>(position.x), static_cast<int>(position.y), 12, WHITE);
            
            auto edges = graph_[static_cast<size_t>(index)].second;
            for(auto & e : edges){
                DrawLine(static_cast<int>(position.x), static_cast<int>(position.y),
                    static_cast<int>(e.destination_->position_.x), static_cast<int>(e.destination_->position_.y), DARKGREEN);
            }
        }
    }
    return;
}
void graph::level_graph::reset(){
    for(auto& entry : graph_){
        entry.first.entities_.clear();
    }
}
void graph::level_graph::update_entity(Rectangle rectangle, int id){
    // Mark exactly the cells the decoration covers: [x, x+width) x [y, y+height).
    // The bound is exclusive - an inclusive `<=` marks one extra column/row on the
    // +x/+y side, wrongly blocking the cell just past the decoration (e.g. a table's
    // right interaction node), which breaks pathing to it.
    auto first_col = area_.x + std::floor((rectangle.x - area_.x) / level_config::edge_weight) * level_config::edge_weight;
    auto first_row = area_.y + std::floor((rectangle.y - area_.y) / level_config::edge_weight) * level_config::edge_weight;
    for(auto col = first_col; col < rectangle.x + rectangle.width; col += level_config::edge_weight){
        for(auto row = first_row; row < rectangle.y + rectangle.height; row += level_config::edge_weight){
            auto position = Vector2{col, row};
            int node_index = 0;
            if(not cell_at(position, node_index)){ continue; }

            graph_[static_cast<size_t>(node_index)].first.entities_.insert(id);
        }
    }
}

bool graph::level_graph::cell_at(Vector2 position, int& node_index){
    int column = static_cast<int>(std::floor((position.x - area_.x) / level_config::edge_weight));
    int row = static_cast<int>(std::floor((position.y - area_.y) / level_config::edge_weight));
    return to_index(row, column, node_index);
}

// ---------------- occupancy ----------------
// returns true if there is a decoration there, that is not the id one
// returns false otherwise, (to place down, this must be false)
bool graph::level_graph::check_for_decoration(Rectangle rectangle, int id){
    // Exclusive bounds, matching update_entity (see note there).
    auto first_col = area_.x + std::floor((rectangle.x - area_.x) / level_config::edge_weight) * level_config::edge_weight;
    auto first_row = area_.y + std::floor((rectangle.y - area_.y) / level_config::edge_weight) * level_config::edge_weight;
    for(auto col = first_col; col < rectangle.x + rectangle.width; col += level_config::edge_weight){
        for(auto row = first_row; row < rectangle.y + rectangle.height; row += level_config::edge_weight){
            auto position = Vector2{col, row};

            int node_index = 0;
            if(not cell_at(position, node_index)){ return true; }

            if(is_node_occupied(node_index, id) ){
                return true;
            }
        }
    }
    return false;
}

// * walkability is per node, so without this a diagonal slips between two
// * blocked cells that touch only at a corner - through the join of a wall.
// * cardinal steps share a row or a column and are always clear by this test.
bool graph::level_graph::diagonal_step_clear(int source_id, int destination_id, size_t target_entity){
    int source_row = source_id / row_length_;
    int source_column = source_id % row_length_;
    int destination_row = destination_id / row_length_;
    int destination_column = destination_id % row_length_;
    if(source_row == destination_row or source_column == destination_column){ return true; }

    int horizontal_neighbour = 0;
    int vertical_neighbour = 0;
    if(not to_index(source_row, destination_column, horizontal_neighbour)){ return false; }
    if(not to_index(destination_row, source_column, vertical_neighbour)){ return false; }
    return not is_node_occupied(horizontal_neighbour, target_entity, std::nullopt)
        and not is_node_occupied(vertical_neighbour, target_entity, std::nullopt);
}

// ---------------- node predicates and lookup ----------------
bool graph::level_graph::is_node_closer(int current_id, int next_id, int end_id){
    Vector2 current_position = get_node(static_cast<size_t>(current_id))->position_;
    Vector2 next_position = get_node(static_cast<size_t>(next_id))->position_;
    Vector2 end_position = get_node(static_cast<size_t>(end_id))->position_;

    auto current_end_distance = Vector2Distance(current_position, end_position);
    auto next_end_distance = Vector2Distance(next_position, end_position);
    return next_end_distance <= current_end_distance;
}

bool graph::level_graph::is_node_empty(int node_id){
    return get_node(static_cast<size_t>(node_id))->entities_.empty();
}
// true if occupued, false if not, differs from empty by the use case
// empty is used for dog pathfinding, occupied is used for decoration placement
bool graph::level_graph::is_node_occupied(int node_id, int decoration_id){
    auto& occupants = get_node(static_cast<size_t>(node_id))->entities_;
    // occupied if anything other than the querying decoration itself is present
    if(is_node_empty(node_id)) {return false;}
    for(auto occupant : occupants){
        if(occupant != decoration_id){ return true; }
    }
    return false;
}

bool graph::level_graph::is_on_map(Vector2 position){
    return position_in_area(position);
}

bool graph::level_graph::nearest_node(Vector2 position, int& node_index){
    if(not is_on_map(position)){ return false; }

    int column = std::min(static_cast<int>(std::round((position.x - area_.x) / level_config::edge_weight)),
        row_length_ - 1);
    int row = std::min(static_cast<int>(std::round((position.y - area_.y) / level_config::edge_weight)),
        num_rows_ - 1);

    return to_index(row, column, node_index);
}

bool graph::level_graph::path_node_for(Vector2 position, Vector2 heading, int& node_index){
    if(not is_on_map(position)){ return false; }

    float column_f = (position.x - area_.x) / level_config::edge_weight;
    float row_f = (position.y - area_.y) / level_config::edge_weight;

    int column = static_cast<int>(heading.x > 0.0f ? std::ceil(column_f) : std::floor(column_f));
    int row = static_cast<int>(heading.y > 0.0f ? std::ceil(row_f) : std::floor(row_f));

    column = std::min(column, row_length_ - 1);
    row = std::min(row, num_rows_ - 1);

    return to_index(row, column, node_index);
}

bool graph::level_graph::to_index(int row, int column, int& node_index){
    if(column < 0 or column >= row_length_){ return false; }
    if(row < 0 or row >= num_rows_){ return false; }
    node_index = (row * row_length_) + column;
    return true;
}

// ---------------- position and node mapping ----------------
int graph::level_graph::categorise_node(int row, int column){
    bool top_row = row == 0; // or row == max_row;
    bool bottom_row = row == num_rows_ - 1;
    bool first_column = column == 0;
    bool last_column = column == row_length_ - 1;

    bool corner = ((top_row or bottom_row) and first_column) or ((top_row or bottom_row) and last_column);
    bool perimeter = (top_row or bottom_row) or (first_column or last_column);
    if(corner){return nodes::corner;}
    else if(perimeter) {return nodes::perimeter;}
    else {return nodes::interior;}
}

// ---------------- construction ----------------
std::vector<graph::level_graph::edge> graph::level_graph::build_corner_edges(int row, int column){
    // check top or bottom, first or last
    bool top_row = row == 0;
    bool bottom_row = row == num_rows_ -1;
    bool left_column = column == 0;
    bool right_column = column == row_length_ - 1;
    (void) bottom_row;
    (void) right_column;
    std::vector<edge> edges = {};
    int source_index = (row * row_length_) + column; // index of the current node
    int destination_index = source_index;
    auto hypotenuse_weight = std::hypotf(level_config::edge_weight, level_config::edge_weight);

    if(top_row and left_column){ // top left corner
        destination_index = source_index + row_length_;
        auto y_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(y_plus);
        destination_index = source_index + 1;
        auto x_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(x_plus);
        
        destination_index = source_index + row_length_ + 1;
        auto x_plus_y_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
        edges.push_back(x_plus_y_plus);
    } 
    else if(top_row and not left_column){ // top right corner
        destination_index = source_index + row_length_;
        auto y_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(y_plus);
        
        destination_index = source_index - 1;
        auto x_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(x_minus);
        
        destination_index = source_index + row_length_ - 1;
        auto x_minus_y_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
        edges.push_back(x_minus_y_plus);
    }
    else if(not top_row and left_column){ // bottom left corner
        destination_index = source_index - row_length_;
        auto y_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(y_minus);

        destination_index = source_index + 1;
        auto x_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(x_plus);
        
        destination_index = source_index - row_length_ + 1;
        auto x_plus_y_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};      
        edges.push_back(x_plus_y_minus);  
    } 
    else if(not top_row and not left_column){
        destination_index = source_index - row_length_;
        auto y_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(y_minus);
        
        destination_index = source_index - 1;
        auto x_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(x_minus);

        destination_index = source_index - row_length_ - 1;
        auto x_minus_y_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
        edges.push_back(x_minus_y_minus);
    } // bottom right corner
    return edges;
}
std::vector<graph::level_graph::edge> graph::level_graph::build_interior_edges(int row, int column){
    std::vector<edge> edges = {};
    // index = (row * row_length) + column
    int source_index = (row * row_length_) + column; // index of the current node
    int destination_index = source_index;
    
    destination_index = source_index - row_length_;
    auto y_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
    edges.push_back(y_minus);

    destination_index =  source_index + row_length_;
    auto y_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
    edges.push_back(y_plus);
    
    destination_index = source_index - 1;
    auto x_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
    edges.push_back(x_minus);

    destination_index = source_index + 1;
    auto x_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
    edges.push_back(x_plus);
    
    auto hypotenuse_weight = std::hypotf(level_config::edge_weight, level_config::edge_weight);
    
    destination_index = source_index - row_length_ - 1;
    auto x_minus_y_minus =  edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
    edges.push_back(x_minus_y_minus);
    
    destination_index = source_index - row_length_ +  1;
    auto x_plus_y_minus =  edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
    edges.push_back(x_plus_y_minus);
    
    destination_index = source_index + row_length_ - 1;
    auto x_minus_y_plus =  edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
    edges.push_back(x_minus_y_plus);
    
    destination_index = source_index + row_length_ + 1;
    auto x_plus_y_plus =  edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
    edges.push_back(x_plus_y_plus);

    return edges;   
}
std::vector<graph::level_graph::edge> graph::level_graph::build_perimeter_edges(int row, int column){
    bool top_row = row == 0;
    bool bottom_row = row == num_rows_ -1;
    bool left_column = column == 0;
    bool right_column = column == row_length_ - 1;
    
    int source_index = (row * row_length_) + column;
    int destination_index = source_index;
    auto hypotenuse_weight = std::hypotf(level_config::edge_weight, level_config::edge_weight);
    
    std::vector<edge> edges = {};
    if(top_row){
        destination_index = source_index - 1;
        auto x_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(x_minus);

        destination_index = source_index + 1;
        auto x_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(x_plus);

        destination_index = source_index + row_length_;
        auto y_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(y_plus);
        
        destination_index = source_index + row_length_ - 1;
        auto x_minus_y_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
        edges.push_back(x_minus_y_plus);
        
        destination_index = source_index + row_length_ + 1;
        auto x_plus_y_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
        edges.push_back(x_plus_y_plus);
    }
    else if(bottom_row){
        destination_index = source_index - 1;
        auto x_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(x_minus);

        destination_index = source_index + 1;
        auto x_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(x_plus);

        destination_index = source_index - row_length_;
        auto y_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(y_minus);
        
        destination_index = source_index - row_length_ - 1;
        auto x_minus_y_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
        edges.push_back(x_minus_y_minus);
        
        destination_index = source_index - row_length_ + 1;
        auto x_plus_y_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
        edges.push_back(x_plus_y_minus);
    }
    else if(left_column){
        destination_index = source_index - row_length_;
        auto y_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(y_minus);
        destination_index = source_index + row_length_;
        auto y_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(y_plus);
        
        destination_index = source_index + 1;
        auto x_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(x_plus);
        
        destination_index = source_index - row_length_ + 1;
        auto x_plus_y_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
        edges.push_back(x_plus_y_minus);

        destination_index = source_index + row_length_ + 1;
        auto x_plus_y_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
        edges.push_back(x_plus_y_plus);
    }
    else if(right_column){
        destination_index = source_index - row_length_;
        auto y_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(y_minus);
        destination_index = source_index + row_length_;
        auto y_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(y_plus);
        
        destination_index = source_index -1;
        auto x_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, level_config::edge_weight};
        edges.push_back(x_minus);
        
        destination_index = source_index - row_length_ - 1;
        auto x_minus_y_minus = edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
        edges.push_back(x_minus_y_minus);

        destination_index = source_index + row_length_ - 1;
        auto x_minus_y_plus = edge{&graph_[static_cast<size_t>(destination_index)].first, hypotenuse_weight};
        edges.push_back(x_minus_y_plus);
    }
    return edges;
}
// ---------------- pathfinding ----------------
// * a diagonal edge costs hypot(edge_weight, edge_weight), so the frontier has
// * to come off the queue cheapest-first rather than in insertion order - an
// * unweighted sweep would treat a diagonal hop as equal to a cardinal one and
// * hand back a route whose stored weights say otherwise.
std::vector<int> graph::level_graph::bfs(int start_id, int end_id, size_t target_entity, std::optional<size_t> destination_entity){
    size_t visited_size = graph_.size();
    auto visited = std::vector<int>(visited_size, -1);
    auto cheapest = std::vector<float>(visited_size, std::numeric_limits<float>::infinity());

    visited[static_cast<size_t>(start_id)] = start_id;
    cheapest[static_cast<size_t>(start_id)] = 0.0f;

    using frontier_entry = std::pair<float, int>;
    auto nodes = std::priority_queue<frontier_entry, std::vector<frontier_entry>,
        std::greater<frontier_entry>>();
    nodes.emplace(0.0f, start_id);

    while(not nodes.empty()){
        auto [cost, current] = nodes.top();
        nodes.pop();
        if(current == end_id){ return visited; }
        // * a node can sit in the queue more than once - the stale copy is the
        // * one whose cost no longer matches the best known
        if(cost > cheapest[static_cast<size_t>(current)]){ continue; }

        for(auto & edge : graph_[static_cast<size_t>(current)].second){
            auto destination = edge.destination_->id_;
            auto ignored = destination == end_id ? destination_entity : std::nullopt;
            if(is_node_occupied(destination, target_entity, ignored)){ continue; }
            if(not diagonal_step_clear(current, destination, target_entity)){ continue; }

            auto destination_cost = cost + edge.weight_;
            if(destination_cost >= cheapest[static_cast<size_t>(destination)]){ continue; }
            cheapest[static_cast<size_t>(destination)] = destination_cost;
            visited[static_cast<size_t>(destination)] = current;
            nodes.emplace(destination_cost, destination);
        }
    }
    return visited;
}
std::vector<Vector2> graph::level_graph::make_position_path(std::vector<Vector2>& position_path, std::vector<int>& visited, size_t start_id, size_t end_id){
    if(visited[end_id] == -1 and end_id != start_id){
        return {};
    }

    auto path = std::vector<Vector2>{};
    size_t current_id = end_id;
    while(current_id != start_id){
        path.push_back(graph_[current_id].first.position_);
        current_id = static_cast<size_t>(visited[current_id]);
    }
    path.push_back(graph_[start_id].first.position_);
    std::reverse(path.begin(), path.end());
    for(auto & position : path){
        position_path.push_back(position);
    }

    return path;
}

void graph::level_graph::build_edges(){
    // auto is a std::pair<node, std::vector<edge>>
    for(auto & node : graph_){
        auto & n = node.first;
        auto & edges = node.second;
        // determine node, based on its row and its column
        int node_row = static_cast<int>((n.position_.y - area_.y) / level_config::edge_weight);
        int node_column = static_cast<int>((n.position_.x - area_.x) / level_config::edge_weight);
        // enum the node tpyes and do a switch
        auto node_type = categorise_node(node_row, node_column);
        auto node_edges = std::vector<edge>{};
        switch(node_type){
            case nodes::corner:
                // ? exact outgoing edges depends on which corner (i.e top and bottom have different ones)
                node_edges = build_corner_edges(node_row, node_column);
                break; 
                case nodes::perimeter:
                node_edges = build_perimeter_edges(node_row, node_column);
                break;
                case nodes::interior:
                node_edges = build_interior_edges(node_row, node_column);
                break;
        }
        for(edge & e : node_edges){
            edges.push_back(e);
        }
    }
    return;
}
void graph::level_graph::build_nodes(){
    // goes across the row, and then down the column so you. a node can be found by
    // ! (row * row_length) + column
    int num_nodes = 0;
    for(int row = 0; row < num_rows_; ++row){
        for(int column = 0; column < row_length_; ++column){
            Vector2 node_position = Vector2 {
                area_.x + static_cast<float>(column) * level_config::edge_weight,
                area_.y + static_cast<float>(row) * level_config::edge_weight};
            insert_node(num_nodes, node_position);
            num_nodes++;
        }
    }
}
