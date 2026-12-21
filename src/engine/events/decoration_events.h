/** Level-editor and decoration-placement events. */
#ifndef EVENTS_DECORATION_EVENTS_H
#define EVENTS_DECORATION_EVENTS_H

#include "event_core.h"

namespace events{
	// for when the player finishes holding down the edit button to switch between edit and non-edit mode, the cursor
	// listens to change its state
	class enter_edit_mode : public event{
		public: // * constructor and op overloads
			enter_edit_mode()
			:event(ids::enter_edit){}
		public: // * methods
			static int get_static_type(){
				return ids::enter_edit;
			}
	};
	class exit_edit_mode : public event{
		public: // * constructor and op overloads
			exit_edit_mode()
			:event(ids::exit_edit){}
		public: // * methods
			static int get_static_type(){
				return ids::exit_edit;
			}
	};
	// for when the player holds down the edit key, main listener is the edit wheel hud component
	class edit_hold : public event{
		public: // * constructor and op overloads
			edit_hold(Vector2 position, int frame)
			:event(ids::hold_edit), edit_progress_(frame), position_(position){}
		public: // * methods
			int get_edit_progress() const{
				return edit_progress_;
			}
			static int get_static_type(){
				return ids::hold_edit;
			}
			Vector2 get_position() const{
				return position_;
			}
		private: // * methods and fields
			const int edit_progress_;

			const Vector2 position_;
	};
    class store_item : public event {
    public: // * constructor and op overloads
        store_item(const size_t category, const size_t definition_id)
         :event(ids::store_item_id), category_(category), definition_id_(definition_id){}
    public: // * methods
        static int get_static_type(){
            return ids::store_item_id;
		}
        size_t get_category() const{
            return category_;
        }
        size_t get_definition_id() const{
            return definition_id_;
        }
    private: // * methods and fields
        const size_t category_;
        const size_t definition_id_;

    };
    class sell_decoration : public event {
    public: // * constructor and op overloads
        sell_decoration( const size_t entity_id,  const size_t sell_price)
        :event(ids::sell_decoration_id), entity_id_(entity_id), sell_price_(sell_price){}
    public: // * methods
        static int get_static_type(){
            return ids::sell_decoration_id;
        }
        size_t get_entity_id() const {
            return entity_id_;
        }
        size_t get_sell_price() const {
            return sell_price_;
        }
    private: // * methods and fields
        const size_t entity_id_;
        const size_t sell_price_;
    };
}

#endif
