/** Generic entity lifecycle/movement events. */
#ifndef EVENTS_ENTITY_EVENTS_H
#define EVENTS_ENTITY_EVENTS_H

#include "event_core.h"
#include "hitbox.h"
namespace events{
	// when an entity moves, main listener is the quad tree to move entities into the correct node
	class move_entity : public event{
		public: // * constructor and op overloads
		move_entity(size_t id, Rectangle pre_move = Rectangle{}, Rectangle post_move = Rectangle{})
			: event(ids::move), post_move_(post_move), pre_move_(pre_move), id_(id){}
		public: // * methods
		static int get_static_type(){
			return ids::move;
		}
		Rectangle get_post_move() const{
			return post_move_;
		}
		Rectangle get_pre_move() const{
			return pre_move_;
		}
		size_t get_id() const{
			return id_;
		}
		private: // * methods and fields
		const Rectangle post_move_;
		const Rectangle pre_move_;
		const size_t id_;
	};
	// for when an entity need be removed from the level, main listener is the quad tree
	class remove_entity : public event{
		public: // * constructor and op overloads
			remove_entity(size_t id)
			: event(ids::remove), id_(id){}
		public: // * methods
			static int get_static_type(){
				return ids::remove;
			}
			size_t get_id() const{
				return id_;
			}
		private: // * methods and fields
			const size_t id_;

	};
	class create_hud_element : public event{
		public: // * constructor and op overloads
			create_hud_element(size_t id, size_t owner)
			: event(ids::create_hud_element_id), id_(id), owner_(owner){}
		public: // * methods
			static int get_static_type(){
				return ids::create_hud_element_id;
			}
			size_t get_id() const{
				return id_;
			}
			size_t get_owner() const{
				return owner_;
			}
		private: // * methods and fields
			const size_t id_;
			const size_t owner_;
	};
	class remove_hud_element : public event{
		public: // * constructor and op overloads
			remove_hud_element(size_t id, size_t owner)
			: event(ids::remove_hud_element_id), id_(id), owner_(owner){}
		public: // * methods
			static int get_static_type(){
				return ids::remove_hud_element_id;
			}
			size_t get_id() const{
				return id_;
			}
			size_t get_owner() const{
				return owner_;
			}
		private: // * methods and fields
			const size_t id_;
			const size_t owner_;
	};
	class entity_selected : public event{
		public: // * constructor and op overloads
			entity_selected(size_t id)
			: event(ids::entity_selected_id), id_(id){}
		public: // * methods
			static int get_static_type(){
				return ids::entity_selected_id;
			}
			size_t get_id() const{
				return id_;
			}
		private: // * methods and fields
			const size_t id_;
	};
	class entity_deselected : public event{
		public: // * constructor and op overloads
			entity_deselected(size_t id)
			: event(ids::entity_deselected_id), id_(id){}
		public: // * methods
			static int get_static_type(){
				return ids::entity_deselected_id;
			}
			size_t get_id() const{
				return id_;
			}
		private: // * methods and fields
			const size_t id_;
	};
	class picked_up_decoration : public event{
		public: // * constructor and op overloads
			picked_up_decoration(size_t id)
			: event(ids::picked_up_decoration_id), id_(id){}
		public: // * methods
			static int get_static_type(){
				return ids::picked_up_decoration_id;
			}
			size_t get_id() const{
				return id_;
			}
		private: // * methods and fields
			const size_t id_;
	};
	class placed_down_decoration : public event{
		public: // * constructor and op overloads
			placed_down_decoration(size_t id)
			: event(ids::placed_down_decoration_id), id_(id){}
		public: // * methods
			static int get_static_type(){
				return ids::placed_down_decoration_id;
			}
			size_t get_id() const{
				return id_;
			}
		private: // * methods and fields
			const size_t id_;
	};
	class cancel_paths_to : public event{
		public: // * constructor and op overloads
			cancel_paths_to(size_t id)
			: event(ids::cancel_paths_to_id), id_(id){}
		public: // * methods
			static int get_static_type(){
				return ids::cancel_paths_to_id;
			}
			size_t get_id() const{
				return id_;
			}
		private: // * methods and fields
			const size_t id_;
	};
}

#endif
