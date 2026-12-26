#ifndef COMPONENT_H
#define COMPONENT_H

#include <array>
#include <algorithm>
#include <concepts>
#include <optional>
#include <queue>
#include <stddef.h>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

#include "queries.h"
#include "query_interface.h"
#include "config/config.h"
#include "config/game_config.h"
#include "events.h"
#include "events_interface.h"
#include "hitbox.h"
#include "item_stack.hpp"
#include "items.h"
#include "path.h"
#include "queries.h"
#include "raylib.h"
#include "raymath.h"
#include "recipe.hpp"
#include "sprite.h"
#include "state_machine.h"
#include "text.hpp"


/**
    header file to define components that make up entities within the game
    currently defines the following components and the usage 
    the collision component - holds the entity hitbox for spatial collision checking
    the storage component - enables an entity to hold items
    the interactor and interactable component - used in conjunction to support interactions between two entities, an interactor can only interact with interactables
    the movement component - supports entity pathfinding
    the position component - gives entities a position in the world
    the renderable component - gives entities a sprite and animation capabilities
    the state machine component - manages the state of an entity for behaivoural and animation purposes
    the key input component - manages 

    components are individually stored by their associated manager which uses a map to 
    tie them to an entity id. hence, the managers act is pseudo parallel arrays where for entity 2
    the postion_mananger[2] and rednerable_manger[2] gives that entity's sprite and position

    @author raffa, september 2026
*/
namespace components {


class carrier_component {
public: // * constructor and op overloads
    ~carrier_component() = default;
    carrier_component(Vector2 previous_position, Vector2* current_position, Vector2 offset, std::optional<size_t> carried_entity = std::nullopt)
    : carried_entity_(carried_entity), offset_(offset), previous_position_(previous_position), current_position_(current_position){}
    carrier_component(const carrier_component& other) = default;
    carrier_component(carrier_component&& other) = default;

    carrier_component& operator=(const carrier_component& other) = default;
    carrier_component& operator=(carrier_component&& other) = default;
public: // * methods
    bool is_carrying() const;
    std::optional<size_t> get_carried_entity() const;
    Vector2 get_offset() const;
    Vector2 get_previous_position() const;
    Vector2* get_current_position() const;
    void drop();
    void mirror_offset(float span);
    void set_carried_entity(std::optional<size_t> entity_id);
    void set_current_position(Vector2* position);
    void set_previous_position(Vector2 position);
private: // * methods and fields
    std::optional<size_t> carried_entity_;
    Vector2 offset_;
    Vector2 previous_position_;
    Vector2* current_position_;
};
class recipe_choice{
    public: // * constructor and op overloads
        explicit recipe_choice(size_t food_id)
        : food_id_(food_id){}
    public: // * methods
        size_t get_food_id() const;
    private: // * methods and fields
        size_t food_id_;
};
class page_turn{
    public: // * constructor and op overloads
        explicit page_turn(int direction)
        : direction_(direction){}
    public: // * methods
        int get_direction() const;
    private: // * methods and fields
        int direction_;
};
class category_choice{
    public: // * constructor and op overloads
        explicit category_choice(size_t category)
        : category_(category){}
    public: // * methods
        size_t get_category() const;
    private: // * methods and fields
        size_t category_;
};
class item_choice{
    public: // * constructor and op overloads
        explicit item_choice(items::item_ref ref)
        : ref_(ref){}
    public: // * methods
        const items::item_ref& get_ref() const;
    private: // * methods and fields
        items::item_ref ref_;
};
using click_payload = std::variant<std::monostate, recipe_choice, page_turn, item_choice, category_choice>;
class clickable_component{
    public: // * constructor and op overloads
        ~clickable_component() = default;
        clickable_component(size_t action, click_payload payload = {})
        : payload_(payload), action_(action){}
        clickable_component(const clickable_component& other) = default;
        clickable_component(clickable_component&& other) = default;

        clickable_component& operator=(const clickable_component& other) = default;
        clickable_component& operator=(clickable_component&& other) = default;
    public: // * methods
        const click_payload& get_payload() const;
        size_t get_action() const;
    private: // * methods and fields
        click_payload payload_;
        size_t action_;
};
class hoverable_component{
    public: // * constructor and op overloads
        ~hoverable_component() = default;
        hoverable_component(Vector2 scale = Vector2One())
        : scale_(scale){}
        hoverable_component(const hoverable_component& other) = default;
        hoverable_component(hoverable_component&& other) = default;

        hoverable_component& operator=(const hoverable_component& other) = default;
        hoverable_component& operator=(hoverable_component&& other) = default;
    public: // * methods
        Vector2 get_scale() const;
    private: // * methods and fields
        Vector2 scale_;
};
class hidden_component{
    public: // * constructor and op overloads
        ~hidden_component() = default;
        hidden_component(bool hidden = false)
        : hidden_(hidden){}
        hidden_component(const hidden_component& other) = default;
        hidden_component(hidden_component&& other) = default;

        hidden_component& operator=(const hidden_component& other) = default;
        hidden_component& operator=(hidden_component&& other) = default;
    public: // * methods
        bool is_hidden() const;
        void hide();
        void show();
    private: // * methods and fields
        bool hidden_;
};
class collision_component {
public: // * types
  class hitbox_component {
  public: // * constructor and op overloads
    ~hitbox_component() = default;
    hitbox_component(std::vector<hitbox::hitbox>& hitboxes, size_t index = 0)
        : hitbox_index_(index), hitboxes_(hitboxes) {}
    hitbox_component(const hitbox_component& other) = default;
    hitbox_component(hitbox_component&& other) = default;

    hitbox_component& operator=(const hitbox_component& other) = default;
    hitbox_component& operator=(hitbox_component&& other) = default;
  public: // * methods
    hitbox::hitbox& get_hitbox();
    size_t get_hitbox_index() const;
    size_t num_hitboxes() const;
    std::vector<hitbox::hitbox>& get_hitboxes();
    void set_index(size_t index);
  private: // * methods and fields
    size_t hitbox_index_;
    std::vector<hitbox::hitbox> hitboxes_;
  };
public: // * constructor and op overloads
  ~collision_component() = default;
  collision_component(hitbox_component hitbox)
      : hitbox_component_(std::move(hitbox)) {}
  collision_component(const collision_component& other) = default;
  collision_component(collision_component&& other) = default;

  collision_component& operator=(const collision_component& other) = default;
  collision_component& operator=(collision_component&& other) = default;
public: // * methods
  hitbox_component& get_hitbox_component();
private: // * methods and fields
  hitbox_component hitbox_component_;
};

class food_component {
public: // * constructor and op overloads
    ~food_component() = default;
    food_component(size_t item_id)
    : item_id_(item_id){}
    food_component(const food_component& other) = default;
    food_component(food_component&& other) = default;

    food_component& operator=(const food_component& other) = default;
    food_component& operator=(food_component&& other) = default;
public: // * methods
    size_t get_item_id() const;
private: // * methods and fields
    size_t item_id_;
};

class hud_component {
public: // * types
    class panel {
    public: // * constructor and op overloads
        ~panel() = default;
        panel(sprite::nine_sprite& base, Vector2 offset)
        : base_(base), offset_(offset){}
        panel(const panel& other) = default;
        panel(panel&& other) = default;

        panel& operator=(const panel& other) = delete;
        panel& operator=(panel&& other) = delete;
    public: // * methods
        sprite::nine_sprite& get_base();
        Vector2 get_offset() const;
    private: // * methods and fields
        sprite::nine_sprite base_;
        Vector2 offset_;
    };
public: // * constructor and op overloads
    ~hud_component() = default;
    hud_component(sprite::nine_sprite& base, Vector2 offset = Vector2Zero())
    : active_(false), panels_(), elements_(){
        panels_.emplace_back(base, offset);
    }
    hud_component(const hud_component& other) = default;
    hud_component(hud_component&& other) = default;

    hud_component& operator=(const hud_component& other) = delete;
    hud_component& operator=(hud_component&& other) = delete;
public: // * methods
    bool is_active() const;
    const std::vector<size_t>& get_elements() const;
    std::vector<panel>& get_panels();
    void add_element(size_t hud_id);
    void add_panel(sprite::nine_sprite& base, Vector2 offset);
    void remove_element(size_t hud_id);
    void set_active(bool active);
private: // * methods and fields
    bool active_;
    std::vector<panel> panels_;
    std::vector<size_t> elements_;
};

class interactable_component {
public: // * constructor and op overloads
    ~interactable_component() = default;
    interactable_component(float reach, std::array<std::optional<Vector2>, DIRECTIONS> positions, std::vector<size_t> interactions = {})
    : reach_(reach), interactors_(), positions_(positions), interactions_(interactions){
        
    }
    interactable_component(const interactable_component& other) = default;
    interactable_component(interactable_component&& other) = default;
    
    interactable_component& operator=(const interactable_component& other) = default;
    interactable_component& operator=(interactable_component&& other) = default;
public: // * methods
    bool can_accept_interactor() const;
    bool claim(size_t interactor_id);
    bool has_interactor() const;
    const std::array<std::optional<size_t>, DIRECTIONS>& get_interactors() const;
    Rectangle get_interaction_box(Rectangle box) const;
    std::optional<Vector2> get_interaction_offset(Vector2 source, Vector2 own_position,
                size_t target_entity, size_t destination_entity) const;
    std::vector<size_t> get_interactions();
    void release(size_t interactor_id);
#ifdef DOG_DAYS_TESTING
    std::optional<Vector2> get_slot_offset(size_t direction) const{
        return positions_[direction];
    }
#endif
private: // * methods and fields
    float reach_;
    // parallel to positions_ - interactors_[i] holds whoever claimed slot i
    std::array<std::optional<size_t>, DIRECTIONS> interactors_;
    // order is as defined in the config enum
    // * 0. left
    // * 1. right
    // * 2. up
    // * 3. down
    std::array<std::optional<Vector2>, DIRECTIONS> positions_;
    std::vector<size_t> interactions_;
};

// components::interactor_component  - actors do interaction
class interactor_component {
    public: // * constructor and op overloads
    ~interactor_component() = default;
    interactor_component(float reach, std::optional<size_t> entity_id = std::nullopt, std::vector<size_t> interactions = {})
    : reach_(reach), target_(entity_id), interactions_(interactions){}
    interactor_component(const interactor_component& other) = default;
    interactor_component(interactor_component&& other) = default;
    
    interactor_component& operator=(const interactor_component& other) = default;
    interactor_component& operator=(interactor_component&& other) = default;
    public: // * methods
    bool is_interacting() const { return target_.has_value(); }
    Rectangle get_interaction_box(Rectangle box) const;
    std::optional<size_t> get_target() const;
    std::vector<size_t> get_interactions();
    void interact_with(size_t entity_id);
    void set_interactions(const std::vector<size_t>& interactions);
    void stop_interacting();
    private: // * methods and fields
        float reach_;
        std::optional<size_t> target_;
        std::vector<size_t> interactions_;
};

class item_component {
public: // * constructor and op overloads
    ~item_component() = default;
    item_component(const items::item_ref ref)
    : ref_(ref){}
    item_component(const item_component& other) = default;
    item_component(item_component&& other) = default;

    item_component& operator=(const item_component& other) = delete;
    item_component& operator=(item_component&& other) = delete;
public: // * methods
    const items::item_ref& get_ref() const;
private: // * methods and fields
    const items::item_ref ref_;
};


// * player control input component - keyboard bindings only. Mouse input is
// * mouse_input_component; see the note there for why they are not one type.
class key_input_component{
    public: // * constructor and op overloads
    ~key_input_component() = default;
    key_input_component(std::vector<game_config::input> controls)
    :controls_(controls){}
    key_input_component(const key_input_component& other) = default;
        key_input_component(key_input_component&& other) = default;

        key_input_component& operator=(const key_input_component& other) = default;
        key_input_component& operator=(key_input_component&& other) = default;
    public: // * methods
        std::vector<game_config::input>& get_inputs();
    private: // * methods and fields
        std::vector<game_config::input> controls_;
};

class mouse_input_component{
    public: // * constructor and op overloads
        ~mouse_input_component() = default;
        mouse_input_component(std::vector<game_config::input> inputs)
        :inputs_(inputs){}
        mouse_input_component(const mouse_input_component& other) = default;
        mouse_input_component(mouse_input_component&& other) = default;

        mouse_input_component& operator=(const mouse_input_component& other) = default;
        mouse_input_component& operator=(mouse_input_component&& other) = default;
    public: // * methods
        std::vector<game_config::input>& get_inputs();
    private: // * methods and fields
        std::vector<game_config::input> inputs_;
};

class movement_component {
public: // * constructor and op overloads
    ~movement_component() = default;
    // direction defaults to facing right - it is recomputed from
    // position -> next waypoint as soon as there is a path to walk, so the
    // initial value only shows before the entity is given one
    movement_component(Vector2 move_speed,
        Vector2 direction_scalar = level_config::direction_scalars[level_config::directions::right],
        std::queue<path::path> paths = {})
        : paths_(paths), direction_scalar_(direction_scalar), move_speed_(move_speed) {}
    movement_component(const movement_component& other) = default;
    movement_component(movement_component&& other) = default;

    movement_component& operator=(const movement_component& other) = default;
    movement_component& operator=(movement_component&& other) = default;
public: // * methods
    bool has_reached_position(Vector2 position);
    path::path& get_current_path();
    std::queue<path::path>& get_paths();
    Vector2 get_direction_scalar();
    Vector2 get_move_speed();
    void append_path(path::path path);
    void clear_paths();
    void finish_path();
    void set_direction_scalar(Vector2 direction_scalar);
    void set_path(path::path path);
private: // * methods and fields
    std::queue<path::path> paths_;
    Vector2 direction_scalar_;
    Vector2 move_speed_;
};

class owner_component {
public: // * constructor and op overloads
    ~owner_component() = default;
    owner_component(size_t owner)
    : owner_(owner){}
    owner_component(const owner_component& other) = default;
    owner_component(owner_component&& other) = default;

    owner_component& operator=(const owner_component& other) = default;
    owner_component& operator=(owner_component&& other) = default;
public: // * methods
    size_t get_owner() const;
private: // * methods and fields
    size_t owner_;
};

// * where a thing is, and nothing else. every system asks this - spatial,
// * collision, rendering - including entities that never move, so it stays the
// * cheapest possible component.
class position_component {
public: // * constructor and op overloads
    ~position_component() = default;
    position_component(Vector2 position)
        : position_(position) {}
    position_component(const position_component& other) = default;
    position_component(position_component&& other) = default;

    position_component& operator=(const position_component& other) = default;
    position_component& operator=(position_component&& other) = default;
public: // * methods
    Vector2 get_position();
    Vector2* get_position_pointer();
    // only movement_system::update_position should call this - it is what keeps
    // the hitbox and the spatial index in step with the position
    void set_position(Vector2 position);
private: // * methods and fields
    Vector2 position_;
};

class recipes_component{
    public: // * constructor and op overloads
        ~recipes_component() = default;
        recipes_component(std::vector<recipe::recipe>& recipes, size_t selected_recipe = 0)
        :selected_recipe_(selected_recipe), recipes_(recipes){}
        
        recipes_component(const recipes_component& other) = default;
        recipes_component(recipes_component&& other) = default;

        recipes_component& operator=(const recipes_component& other) = default;
        recipes_component& operator=(recipes_component&& other) = default;
    public: // * methods
        recipe::recipe& get_selected_recipe();
        recipe::recipe* find_recipe(size_t food);
        std::vector<recipe::recipe>& get_recipes();
        void next_recipe();
        void previous_recipe();
        void select_recipe(size_t index);
    private: // * methods and fields
        size_t selected_recipe_;
        std::vector<recipe::recipe> recipes_;
};
class recipe_icon_component{
    public: // * constructor and op overloads
        ~recipe_icon_component() = default;
        recipe_icon_component(recipes_component* recipes)
        : recipes_(recipes){}
        recipe_icon_component(const recipe_icon_component& other) = default;
        recipe_icon_component(recipe_icon_component&& other) = default;

        recipe_icon_component& operator=(const recipe_icon_component& other) = default;
        recipe_icon_component& operator=(recipe_icon_component&& other) = default;
    public: // * methods
        sprite::sprite& get_sprite(){ return recipes_->get_selected_recipe().get_sprite(); }
    private: // * methods and fields
        recipes_component* recipes_;
};

class renderable_component {
public: // * types
  class sprite_part {
  public: // * constructor and op overloads
    ~sprite_part() = default;
    // TODO (25 / 8 / 26) fix magic number what is 0
    sprite_part(const std::vector<sprite::sprite> &sprites, size_t index = 0,
        Vector2 scale = Vector2One(), Vector2 offset = Vector2Zero())
        : active_index_(index), sprites_(sprites), base_scale_(scale), offset_(offset), scale_(scale) {}
    sprite_part(const sprite_part& other) = default;
    sprite_part(sprite_part&& other) = default;

    sprite_part& operator=(const sprite_part& other) = default;
    sprite_part& operator=(sprite_part&& other) = default;
  public: // * methods
    size_t get_active_index() const;
    size_t num_sprites() const;
    sprite::sprite& get_active_sprite();
    sprite::sprite* get_sprite_ptr();
    std::vector<sprite::sprite>& get_sprites();
    Vector2 get_offset() const;
    Vector2 get_scale() const;
    void reset_scale();
    void scale_by(Vector2 factor);
    void set_index(size_t index);
    void set_sprites(const std::vector<sprite::sprite>& sprites);
  private: // * methods and fields
    size_t active_index_;
    // * this handles directions, so each part has its own direction
    std::vector<sprite::sprite> sprites_;
    Vector2 base_scale_;
    Vector2 offset_;
    Vector2 scale_;
  };
public: // * constructor and op overloads
  ~renderable_component() = default;
  renderable_component(std::vector<sprite_part> layers = {})
      : sprite_(std::move(layers)) {}
  renderable_component(const renderable_component& other) = default;
  renderable_component(renderable_component&& other) = default;

  renderable_component& operator=(const renderable_component& other) = default;
  renderable_component& operator=(renderable_component&& other) = default;
public: // * methods
  size_t num_bodies() const;
  sprite_part* get_body(size_t index);
  std::vector<sprite_part>& get_layers();
  void add_body(sprite_part layer);
  void remove_body(size_t index);
  void reset_scale();
  void scale_by(Vector2 factor);
  void set_body(size_t index, sprite_part layer);
private: // * methods and fields
  // * body as in the parts
  std::vector<sprite_part> sprite_;

};

class selectable_component {
public: // * constructor and op overloads
    ~selectable_component() = default;
    selectable_component(size_t kind)
    : is_selected_(false), kind_(kind){}
    selectable_component(const selectable_component& other) = default;
    selectable_component(selectable_component&& other) = default;

    selectable_component& operator=(const selectable_component& other) = default;
    selectable_component& operator=(selectable_component&& other) = default;
public: // * methods
    bool is_selected() const;
    size_t get_kind() const;
    void select();
    void unselect();
private: // * methods and fields
    bool is_selected_;
    size_t kind_;
};

class state_machine_component{
public: // * constructor and op overloads
    ~state_machine_component() = default;
    state_machine_component() = default;
    state_machine_component(state_machine::state_machine machine)
    : machine_(std::move(machine)){}
    state_machine_component(const state_machine_component& other) = delete;
    state_machine_component(state_machine_component&& other) = default;

    state_machine_component& operator=(const state_machine_component& other) = delete;
    state_machine_component& operator=(state_machine_component&& other) = default;
public: // * methods
    state_machine::state_machine& get_machine();
private: // * methods and fields
    state_machine::state_machine machine_;
};

class inventory_storage_component{
    private: // * types
        class placement{
            public: // * constructor and op overloads
                placement(size_t definition_id, Rectangle box)
                : box_(box), button_(static_cast<size_t>(game_config::empty_entity)), definition_id_(definition_id), item_frame_(sprite_builders::build_inventory_item_frame(box)){}
            public: // * methods
                size_t get_button() const{ return button_; }
                sprite::nine_sprite& get_frame(){ return item_frame_; }
                Vector2 get_position() {return {box_.x, box_.y};}
                void set_button(size_t button){ button_ = button; }
            private: // * methods and fields
                Rectangle box_;
                size_t button_;
                [[maybe_unused]] size_t definition_id_;
                sprite::nine_sprite item_frame_;
        };
    public: // * constructor and op overloads
        ~inventory_storage_component() = default;
        inventory_storage_component()
        :cursor_x_(hud_config::page_nav_button_buffer),
        row_height_(0.0f),
        row_y_(hud_config::page_nav_button_buffer),
         freed_slots_(),
         slots_({}),
         next_free_slot_(Vector2Zero()){
            init_empty_slots(hud_config::inventory_slots_row_start, hud_config::inventory_slots_row_end,
                hud_config::inventory_slots_column_start, hud_config::inventory_slots_column_end);
         }

        inventory_storage_component(const inventory_storage_component& other) = default;
        inventory_storage_component(inventory_storage_component&& other) = default;

        inventory_storage_component& operator=(const inventory_storage_component& other) = default;
        inventory_storage_component& operator=(inventory_storage_component&& other) = default;
    public: // * methods
        bool can_place();
        bool empty() const;
        bool take_item(size_t button);
        size_t size() const;
        Vector2 place_at(const items::item_ref& item_reference);
        void attach_button(size_t button);
        void init_empty_slots(float row_start, float row_end, float column_start, float column_end);
        void render_frames(Vector2 page_position, int frame);
    private: // * methods and fields
        [[maybe_unused]] float cursor_x_;
        [[maybe_unused]] float row_height_;
        [[maybe_unused]] float row_y_;
        std::queue<Vector2> freed_slots_;
        std::vector<std::vector<placement>> slots_;
        Vector2 last_placed_ = Vector2{0.0f, 0.0f};
        Vector2 next_free_slot_;
};
// for the table, the waiter, and the counter and the kitchen station
// RENAME FOR CLARITY
class food_storage_component {
  public: // * constructor and op overloads
  // ? current idea for the storage component is for stations to store food,
  // ? tables to store foood
  // ? and dishwasher to store plates
    ~food_storage_component() = default;
    food_storage_component(item_stack::item_stack items, Vector2 item_position)
    :items_(items), item_position_(item_position){
        if(items.empty()) {head_entity_ = game_config::empty_entity;}
        else{
            // build the head entity
            queries::create_food_entity_query query = {items.head().get_id(), item_position_};
            head_entity_ = static_cast<int>(queries::query_value<size_t>(query_interface::execute_query(query)).value_or(game_config::empty_entity));
        }
    }
    food_storage_component(const food_storage_component& other) = default;
    food_storage_component(food_storage_component&& other) = default;

    food_storage_component& operator=(const food_storage_component& other) = default;
    food_storage_component& operator=(food_storage_component&& other) = default;
  public: // * methods
    bool empty() const;
    items::food_item& head_item();
    int head_entity();
    size_t size() const;
    size_t total() const;
    size_t take();
    Vector2 get_item_position() const;
    void set_head_entity(int entity);
    void place(size_t item_id);
    
  private: // * methods and fields
    void update_head(int new_head);
    item_stack::item_stack items_;
    int head_entity_;
    Vector2 item_position_;
};
class hud_text_component{
    public: // * constructors and op overloads
        ~hud_text_component() = default;
        hud_text_component(std::string& text, float font_size, float spacing)
        :text_(text), font_size_(font_size), spacing_(spacing){}
        hud_text_component(char * text)
        :text_(text){}
        hud_text_component(text::text text)
        :text_(text){}

    hud_text_component(const hud_text_component& other) = default;
    hud_text_component(hud_text_component&& other) = default;

    hud_text_component& operator=(const hud_text_component& other) = default;
    hud_text_component& operator=(hud_text_component&& other) = default;

    public: // * methods
        Color& get_tint();
        float get_font_size();
        float get_spacing(); 
        Font& get_font();
        size_t length();
        text::text& get_text();

        void render(Vector2 position);
        void set_text(std::string& text);

    private: // * methods and fields
        text::text text_;
        Font font_ = GetFontDefault(); // ! load font with a ttf file, for now just use get font default
        float font_size_;
        float spacing_;
        Color tint_ = WHITE;
};

} // namespace components

namespace component_builders{
    components::position_component build_entity_positional_component(Vector2 position);
    components::movement_component build_entity_movement_component(Vector2 move_speed,
        Vector2 direction_scalar = level_config::direction_scalars[level_config::directions::right],
        std::queue<path::path> paths = {});
    components::renderable_component::sprite_part build_entity_sprite_part(const std::vector<sprite::sprite>& sprites, size_t index);
    components::renderable_component build_entity_renderable_component(
        std::vector<components::renderable_component::sprite_part>& bodies);

    components::collision_component::hitbox_component build_entity_hitbox_component(std::vector<hitbox::hitbox>& hitboxes, size_t index);
    components::collision_component build_entity_collision_component(
        components::collision_component::hitbox_component hitbox);

    components::interactor_component build_entity_interactor_component(float reach, std::optional<size_t> entity_id = std::nullopt, std::vector<size_t> interactions = {});
    components::interactable_component build_entity_interactable_component(float reach,
        const std::array<std::optional<Vector2>, DIRECTIONS>& slot_offsets, std::vector<size_t> interactions = {});
    components::key_input_component build_entity_key_input_component(std::vector<game_config::input>& controls);
    components::mouse_input_component build_entity_mouse_input_component(std::vector<game_config::input>& inputs);
    components::state_machine_component build_entity_state_machine_component(state_machine::state_machine machine);
    components::selectable_component build_entity_selectable_component(size_t kind);
    components::food_storage_component build_entity_food_storage_component(size_t capacity, Vector2 position);
    components::inventory_storage_component build_hud_inventory_storage_component();
    components::food_component build_entity_food_component(size_t item_id);
    components::item_component build_entity_item_component(items::item_ref ref);
    components::carrier_component build_entity_carrier_component(Vector2 previous_position, Vector2* current_position, Vector2 offset, std::optional<size_t> carried_entity = std::nullopt);
    components::recipes_component build_entity_recipes_component(std::vector<recipe::recipe>& recipes);
    components::hud_component build_hud_component(sprite::nine_sprite& base, Vector2 offset = Vector2Zero());

    components::position_component build_hud_positional_component(Vector2 position);
    components::renderable_component::sprite_part build_hud_body(std::vector<sprite::sprite>& sprites, size_t index,
        Vector2 scale = Vector2One(), Vector2 offset = Vector2Zero());
    components::renderable_component build_hud_renderable_component(
        std::vector<components::renderable_component::sprite_part>& bodies);
    components::collision_component::hitbox_component build_hud_hitbox_component(std::vector<hitbox::hitbox>& hitboxes, size_t index);
    components::collision_component build_hud_collision_component(
        components::collision_component::hitbox_component hitbox);
    components::state_machine_component build_hud_state_machine_component(state_machine::state_machine machine);
    components::clickable_component build_hud_clickable_component(size_t action, components::click_payload payload = {});
    components::owner_component build_hud_owner_component(size_t owner);
    components::hoverable_component build_hud_hoverable_component(Vector2 scale);
    components::hidden_component build_hud_hidden_component(bool hidden);

    components::hud_text_component build_hud_text_component(std::string& text, float font_size, float spacing);
}

#endif
