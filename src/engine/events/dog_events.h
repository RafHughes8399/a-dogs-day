/** Cafe/dog-domain events: customer and waiter dog lifecycle, pathing,
 * and order fulfillment.
 */
#ifndef DOG_EVENTS_H
#define DOG_EVENTS_H

#include <optional>

#include "event_core.h"

namespace events {
// for when a dog is selected, main listener is the player to update the id
class selected_dog : public event {
public: // * constructor and op overloads
  selected_dog(size_t id) : event(ids::select_dog), id_(id) {}
public: // * methods
  static int get_static_type() { return ids::select_dog; }
  size_t get_id() const { return id_; }
private: // * methods and fields
  const size_t id_;
};
class dog_completed_path : public event {
public: // * constructor and op overloads
  dog_completed_path(size_t dog_id, Vector2 destination,
      std::optional<size_t> destination_entity = std::nullopt)
      : event(ids::dog_path_complete), id_(dog_id), destination_entity_(destination_entity),
        destination_(destination) {}
public: // * methods
  static int get_static_type() { return ids::dog_path_complete; }
  size_t get_id() const { return id_; }
  std::optional<size_t> get_destination_entity() const { return destination_entity_; }
  Vector2 get_destination() const { return destination_; }
private: // * methods and fields
  const size_t id_;
  const std::optional<size_t> destination_entity_;
  const Vector2 destination_;
};
class dog_started_path : public event {
public: // * constructor and op overloads
  dog_started_path(size_t dog_id)
      : event(ids::dog_started_path_id), id_(dog_id) {}
public: // * methods
  static int get_static_type() { return ids::dog_started_path_id; }
  size_t get_id() const { return id_; }
private: // * methods and fields
  const size_t id_;
};
// Cafe-domain fact: a customer dog has left the cafe. Carries only the id
// (not a dog object) - the maitre d' uses it both as coarse
// arrival-pressure input and to resolve which table to clear, by
// matching against table::get_assigned_dog_id().
class customer_finished_meal : public event {
public: // * constructor and op overloads
  customer_finished_meal(size_t customer_id)
      : event(ids::customer_finished_meal_id), customer_id_(customer_id) {}
public: // * methods
  static int get_static_type() { return ids::customer_finished_meal_id; }
  size_t get_customer_id() const { return customer_id_; }
private: // * methods and fields
  const size_t customer_id_;
};
class customer_dog_left : public event {
public: // * constructor and op overloads
  customer_dog_left(size_t customer_id)
      : event(ids::customer_left), customer_id_(customer_id) {}
public: // * methods
  static int get_static_type() { return ids::customer_left; }
  size_t get_customer_id() const { return customer_id_; }
private: // * methods and fields
  const size_t customer_id_;
};
// Cafe-domain fact: a waiter has served food for an order.
class order_served : public event {
public: // * constructor and op overloads
  order_served(size_t customer_id, size_t food_id, size_t table_id)
      : event(ids::order_served_id), customer_id_(customer_id), food_id_(food_id), table_id_(table_id) {}
public: // * methods
  static int get_static_type() { return ids::order_served_id; }
  size_t get_customer_id() const {return customer_id_;}
  size_t get_food_id() const {return food_id_;}
  size_t get_table_id() const { return table_id_; }
private: // * methods and fields
  const size_t customer_id_;
  const size_t food_id_;
  const size_t table_id_;
};
class food_placed : public event{
    public: // * constructor and op overloads
    food_placed(size_t waiter_id, size_t station_id)
        : event(ids::food_placed_id), station_id_(station_id), waiter_id_(waiter_id) {}
    public: // * methods
    static int get_static_type() { return ids::food_placed_id; }
    size_t get_station_id() const { return station_id_;}
    size_t get_waiter_id() const { return waiter_id_; }
    private: // * methods and fields
    const size_t station_id_;
    const size_t waiter_id_;
};

// Cafe-domain fact: a waiter has reached the counter and picked up the food.
// The expediter does the actual handoff - the dog can't resolve a counter id.
class waiter_collected_food : public event {
public: // * constructor and op overloads
  waiter_collected_food(size_t waiter_id,
                        std::optional<size_t> food_id = std::nullopt)
      : event(ids::waiter_collected_food_id), waiter_id_(waiter_id),
        food_id_(food_id) {}
public: // * methods
  static int get_static_type() { return ids::waiter_collected_food_id; }
  size_t get_waiter_id() const { return waiter_id_; }
  std::optional<size_t> get_food_id() const { return food_id_; }
private: // * methods and fields
  const size_t waiter_id_;
  const std::optional<size_t> food_id_;
};

class player_engaged : public event {
    public: // * constructor and op overloads
    player_engaged() 
    :event(ids::player_engaged_id){}

};
class player_disengaged : public event {
    public: // * constructor and op overloads
    player_disengaged() 
    :event(ids::player_disengaged_id){}

};
} // namespace events

#endif
