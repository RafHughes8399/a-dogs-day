/** events between the ECS systems.
 *
 * everything in here is executed immediately, never queued - a system that
 * hears about an entity has to see it in the same frame it was created, not the
 * next one.
 */
#ifndef SYSTEM_EVENTS_H
#define SYSTEM_EVENTS_H

#include <optional>
#include <vector>

#include "event_core.h"
#include "path.h"
#include "raylib.h"

namespace events{
	// fact: the entity exists and its components are registered
	class create_entity : public event{
		public:
			create_entity(size_t id, size_t layer)
			: event(ids::create), id_(id), layer_(layer){}

			static int get_static_type(){
				return ids::create;
			}
			size_t get_id() const{
				return id_;
			}
			size_t get_layer() const{
				return layer_;
			}
		private:
			const size_t id_;
			const size_t layer_;
	};
	// fact: a cooking station exists and its components are registered
	class cook_station_created : public event{
		public:
			cook_station_created(size_t id)
			: event(ids::cook_station_created_id), id_(id){}

			static int get_static_type(){
				return ids::cook_station_created_id;
			}
			size_t get_id() const{
				return id_;
			}
		private:
			const size_t id_;
	};
	// fact: a cooking station is about to be removed, its components still registered
	class cook_station_destroyed : public event{
		public:
			cook_station_destroyed(size_t id)
			: event(ids::cook_station_destroyed_id), id_(id){}

			static int get_static_type(){
				return ids::cook_station_destroyed_id;
			}
			size_t get_id() const{
				return id_;
			}
		private:
			const size_t id_;
	};
	class counter_created : public event{
		public:
			counter_created(size_t id)
			: event(ids::counter_created_id), id_(id){}

			static int get_static_type(){
				return ids::counter_created_id;
			}
			size_t get_id() const{
				return id_;
			}
		private:
			const size_t id_;
	};
	// fact: a cooking station is about to be removed, its components still registered
	class counter_destroyed : public event{
		public:
			counter_destroyed(size_t id)
			: event(ids::counter_destroyed_id), id_(id){}

			static int get_static_type(){
				return ids::counter_destroyed_id;
			}
			size_t get_id() const{
				return id_;
			}
		private:
			const size_t id_;
	};
    class recipe_completed : public event{
        public:
			recipe_completed(size_t recipe)
			: event(ids::recipe_completed_id), recipe_(recipe){}

			static int get_static_type(){
				return ids::recipe_completed_id;
			}
			size_t get_recipe() const{
				return recipe_;
			}
		private:
			const size_t recipe_;
    };
	class create_path_to : public event{
		public:
			// * checkpoints become legs of their own - src, dst, [c1, c2] queues
			// * src->c1, c1->c2, c2->dst. they are a route the caller wants
			// * taken, not a requirement: a leg that still spans zones splits
			// * again on its own
			create_path_to(size_t id, Vector2 destination,
				path::assignment mode = path::replace,
				std::vector<Vector2> checkpoints = {})
			: event(ids::create_path_to_id), id_(id), destination_(destination),
			mode_(mode), checkpoints_(std::move(checkpoints)){}

			static int get_static_type(){
				return ids::create_path_to_id;
			}
			size_t get_id() const{
				return id_;
			}
			Vector2 get_destination() const{
				return destination_;
			}
			path::assignment get_assignment() const{
				return mode_;
			}
			const std::vector<Vector2>& get_checkpoints() const{
				return checkpoints_;
			}
		private:
			const size_t id_;
			const Vector2 destination_;
			const path::assignment mode_;
			const std::vector<Vector2> checkpoints_;
	};
	// destination is resolved from the target entity's own position (plus its
	// interaction offset, if it has one) at handling time, not carried by the
	// event - a caller here has no reason to know the entity's position itself
	class create_path_to_entity : public event{
		public:
			create_path_to_entity(size_t id, size_t destination_entity,
				path::assignment mode = path::replace,
				std::vector<Vector2> checkpoints = {})
			: event(ids::create_path_to_entity_id), id_(id),
			destination_entity_(destination_entity),
			mode_(mode), checkpoints_(std::move(checkpoints)){}

			static int get_static_type(){
				return ids::create_path_to_entity_id;
			}
			size_t get_id() const{
				return id_;
			}
			size_t get_destination_entity() const{
				return destination_entity_;
			}
			path::assignment get_assignment() const{
				return mode_;
			}
			const std::vector<Vector2>& get_checkpoints() const{
				return checkpoints_;
			}
		private:
			const size_t id_;
			const size_t destination_entity_;
			const path::assignment mode_;
			const std::vector<Vector2> checkpoints_;
	};
}

#endif
