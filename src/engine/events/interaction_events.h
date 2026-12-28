/** facts raised by the interaction system as a handshake between an interactor
 * and an interactable opens and closes.
 *
 * queued, not executed - a started or finished interaction is a fact the next
 * frame acts on, and queueing lands it in process_events rather than part way
 * through interaction_system's own handling.
 */
#ifndef EVENTS_INTERACTION_EVENTS_H
#define EVENTS_INTERACTION_EVENTS_H

#include "event_core.h"

namespace events{
	class player_work_station : public event{
		public: // * constructor and op overloads
			player_work_station(size_t player_dog_id_, size_t station_id)
			: event(ids::player_work_station_id), player_dog_id_(player_dog_id_),
			station_id_(station_id){}
		public: // * methods
			static int get_static_type(){
				return ids::player_work_station_id;
			}
			size_t get_player_dog_id() const{
				return player_dog_id_;
			}
			size_t get_station_id() const{
				return station_id_;
			}
		private: // * methods and fields
			const size_t player_dog_id_;
			const size_t station_id_;
	};

	class interaction_finished : public event{
		public: // * constructor and op overloads
			interaction_finished(size_t interactor_id, size_t interactee_id)
			: event(ids::interaction_finished_id), interactee_id_(interactee_id),
			interactor_id_(interactor_id){}
		public: // * methods
			static int get_static_type(){
				return ids::interaction_finished_id;
			}
			size_t get_interactee_id() const{
				return interactee_id_;
			}
			size_t get_interactor_id() const{
				return interactor_id_;
			}
		private: // * methods and fields
			const size_t interactee_id_;
			const size_t interactor_id_;
	};
	class interaction_started : public event{
		public: // * constructor and op overloads
			interaction_started(size_t interactor_id, size_t interactee_id)
			: event(ids::interaction_started_id), interactee_id_(interactee_id),
			interactor_id_(interactor_id){}
		public: // * methods
			static int get_static_type(){
				return ids::interaction_started_id;
			}
			size_t get_interactee_id() const{
				return interactee_id_;
			}
			size_t get_interactor_id() const{
				return interactor_id_;
			}
		private: // * methods and fields
			const size_t interactee_id_;
			const size_t interactor_id_;
	};
}
#endif
