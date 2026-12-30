/** the core of the event system: the shared event id enum, the event base
 * class, generic/sentinel events, and the handler/dispatcher machinery that
 * every category-specific event header builds on.
 *
 * takes advantage of a obsever-listener pattern, enables classes and components within the codebase to
 * queue events with certain information upon something occuring (like an object moving) that are then executed either
 * immediately or after some specified delay
 *
 * classes can subscribe to certain event types and listen for the execution. All listeners to an event type are
 * notified upon the event executing and react based on their handler
 *
 */

#ifndef EVENTS_EVENT_CORE_H
#define EVENTS_EVENT_CORE_H

// std includes
#include <functional>
#include <memory>
#include <vector>
#include <algorithm>
#include <queue>
#include <string>
#include <utility>
#include <optional>
// project includes
#include "raylib.h"

namespace events{
	// an enum ID for event types
	enum ids{
		animation_finished_id = 1,
		button_disabled_id,
		button_enabled_id,
		button_hover_id,
		camera_moved_id,
		cancel_paths_to_id,
		change_animation_id,
		cook_station_created_id,
		cook_station_destroyed_id,
		counter_created_id,
		counter_destroyed_id,
		create,
		create_hud_element_id,
		create_path_to_entity_id,
		create_path_to_id,
		cursor_created_id,
		cursor_moved_id,
		customer_finished_meal_id,
		customer_left,
		debug_log_id,
		dog_path_complete,
		dog_started_path_id,
		empty,
		enter_edit,
		entity_deselected_id,
		entity_selected_id,
		exit_edit,
		food_placed_id,
		hold_edit,
		hover_hud_entity_id,
		interaction_finished_id,
		interaction_started_id,
		item_from_inventory_id,
		lvl_up,
		menu_interact,
		move,
		order_served_id,
		pause_animation_id,
		picked_up_decoration_id,
		placed_down_decoration_id,
		play_animation_id,
		player_disengaged_id,
		player_engaged_id,
		player_work_station_id,
		press_key,
		recipe_completed_id,
		remove,
		remove_hud_element_id,
		select_dog,
		sell_decoration_id,
		store_item_id,
		table_created_id,
		table_destroyed_id,
		waiter_collected_food_id,
		size
	};
	class event{
		public: // * constructor and op overloads
			virtual ~event() = default;
			event(int id, float delay=0.0f)
			: handled_(false), delay_(delay), type_(id){}

			event(event&& other) = default;
			event& operator=(event&& other) = delete;
		public: // * methods
			bool is_handled(){
				return handled_;
			}
			bool update_delay(float delta){
				delay_ = std::max(0.0f, delay_ - delta);
				return delay_ <= 0.0f;
			}
			int get_type() const{
					return type_;
			}
		protected: // * methods and fields
			bool handled_ = false;
			float delay_; // potential execution delay for the event, i.e an event
			// can take palce 10s after another,
			const int type_;
	};

	class empty_event : public event{
		public: // * constructor and op overloads
			empty_event()
			:event(ids::empty){}
		public: // * methods
			static int get_static_type(){
				return ids::empty;
			}
	};
	// when the player levels up, main listeners are shop items to check if the level requirement
	// is met to purhcase
	// and in future to play level up hud animations
	class level_up: public event{
		public: // * constructor and op overloads
			level_up(int new_level)
			:event(ids::lvl_up), new_level_(new_level){}
		public: // * methods
			int get_new_level() const {
				return new_level_;
			}
			static int get_static_type(){
				return ids::lvl_up;
			}
		private: // * methods and fields
			const int new_level_;
	};
	class event_handler_interface{
		public: // * constructor and op overloads
		virtual ~event_handler_interface() = default;
		event_handler_interface() = default;
		event_handler_interface(const event_handler_interface& other) = default;
		event_handler_interface(event_handler_interface&& other) = default;

		event_handler_interface& operator=(const event_handler_interface& other) = delete;
		event_handler_interface& operator=(event_handler_interface&& other) = delete;
		public: // * methods
		virtual int get_type() const = 0;
		// identity, not type - unsubscribing one handler must not take out every
		// other listener for the same event
		virtual size_t get_handler_id() const = 0;
		void execute(const event& e){
			call_event(e);
		}
		private: // * methods and fields
		virtual void call_event(const event& e) = 0;

	};

	template<typename E> // E for event
	class event_handler : public event_handler_interface{
	public: // * constructor and op overloads
		~event_handler() override = default;
		event_handler(std::function<void(const E& e)> handle)
			: handler_type_(E::get_static_type()), handler_id_(next_handler_id_++), handler_(handle){
			}

		event_handler(const event_handler& other) = default;
		event_handler(event_handler&& other) = default;

		event_handler& operator=(const event_handler& other) = delete;
		event_handler& operator=(event_handler&& other) = default;
		bool operator==(const event_handler& other){
			return handler_type_ == other.handler_type_;
		}
	public: // * methods
		int get_type() const override{
			return handler_type_;
		}
		// copies keep the id - subscribe() stores a copy, and unsubscribe has to
		// be able to find that copy from the original
		size_t get_handler_id() const override{
			return handler_id_;
		}
		void call_event(const event& e) override{
			// check if event and handler template match, because you're doing a static
			// cast
			if(e.get_type() == E::get_static_type()){
				// trigger the event stored in the handler
				handler_(static_cast<const E&>(e));
			}
			return;
		}
	private: // * methods and fields
		const int handler_type_; // this should be an id i think
		inline static size_t next_handler_id_ = 0;
		size_t handler_id_;
		std::function<void(const E& e)> handler_;
	};
	// the event
	// the event handler - tempalted for any event, based on an interface
	// the dispatcher manages all the listeners for that
	class event_dispatcher {
	public: // * methods
		void add_delayed_event(std::unique_ptr<event>& event);
		void execute_event(const event& event);
		void process_events(float delta);
		void queue_event(std::unique_ptr<event>& event);
		void subscribe(int event_key, std::unique_ptr<event_handler_interface>& handler_value);
		void unsubscribe(int event_key, size_t handler_id);
	private: // * methods and fields
		// for storing and processing events
		std::queue<std::unique_ptr<event>> event_queue_;
		// pairs an event id with instances of event handlers listening for the event
		std::unordered_map<int, std::vector<std::unique_ptr<event_handler_interface>>> subscriber_map_;
		std::vector<std::unique_ptr<event>> delayed_events_;
	};
	extern event_dispatcher global_dispatcher_;
}

#endif
