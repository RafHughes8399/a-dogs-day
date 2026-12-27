/** events raised by the animation system.
 *
 * queued, not executed - a finished animation is a fact the next frame acts on,
 * and queueing lands it in process_events before any system ticks rather than
 * part way through animation_system::update.
 */
#ifndef EVENTS_ANIMATION_EVENTS_H
#define EVENTS_ANIMATION_EVENTS_H

#include "event_core.h"
#include "sprite.h"

namespace events{
	// fact: a non-repeating animation played out its last frame. repeating
	// animations never raise this - they end when whoever started them calls stop
	class animation_finished : public event{
		public: // * constructor and op overloads
			animation_finished(size_t id, size_t sprite_slot, size_t animation_index)
			: event(ids::animation_finished_id), animation_index_(animation_index), id_(id),
			sprite_slot_(sprite_slot){}
		public: // * methods
			static int get_static_type(){
				return ids::animation_finished_id;
			}
			size_t get_animation_index() const{
				return animation_index_;
			}
			size_t get_id() const{
				return id_;
			}
			size_t get_sprite_slot() const{
				return sprite_slot_;
			}
		private: // * methods and fields
			const size_t animation_index_;
			const size_t id_;
			const size_t sprite_slot_;
	};
	class play_animation : public event{
		public: // * constructor and op overloads
			play_animation(const size_t animation_id, const size_t renderable_id, sprite::sprite* sprite_ptr)
			:event(ids::play_animation_id), animation_id_(animation_id), renderable_id_(renderable_id),
			sprite_ptr_(sprite_ptr){}
		public: // * methods
			static int get_static_type(){
				return ids::play_animation_id;
			}
			size_t get_animation_id() const{
				return animation_id_;
			}
			size_t get_renderable_id() const{
				return renderable_id_;
			}
			sprite::sprite* get_sprite_ptr() const{
				return sprite_ptr_;
			}
		private: // * methods and fields
			const size_t animation_id_;
			const size_t renderable_id_;
			sprite::sprite* sprite_ptr_;
	};
	// i think this event should carry the anim id to switch back to, then the pause can also call change and it doesn't need
	// to be called separately
	class pause_animation : public event{
		public: // * constructor and op overloads
			pause_animation(const size_t current_animation_id, const size_t target_animation_id, const size_t renderable_id)
			:event(ids::pause_animation_id), current_animation_id_(current_animation_id), renderable_id_(renderable_id),target_animation_id_(target_animation_id){}
		public: // * methods
			static int get_static_type(){
				return ids::pause_animation_id;
			}
			size_t get_current_animation_id() const{
				return current_animation_id_;
			}
			size_t get_renderable_id() const{
				return renderable_id_;
			}
			size_t get_target_animation_id() const{
				return target_animation_id_;
			}
		private: // * methods and fields
		const size_t current_animation_id_;
		const size_t renderable_id_;
		const size_t target_animation_id_;
	};
	class change_animation : public event{
		public: // * constructor and op overloads
			change_animation(size_t entity, size_t animation_index, sprite::sprite* sprite_ptr)
			: event(ids::change_animation_id), entity_id_(entity), animation_index_(animation_index), sprite_ptr_(sprite_ptr){}
		public: // * methods
		static int get_static_type(){
			return ids::change_animation_id;
		}
		size_t get_entity_id() const{
			return entity_id_;
		}
		size_t get_animation_index() const{
			return animation_index_;
		}
		sprite::sprite* get_sprite_ptr() const{
			return sprite_ptr_;
		}
		private: // *  fields
			const size_t entity_id_;
			const size_t animation_index_;
			sprite::sprite* sprite_ptr_;
	};

}
#endif
