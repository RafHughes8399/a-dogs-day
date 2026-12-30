#ifndef BUTTON_EVENTS_H
#define BUTTON_EVENTS_H
#include "event_core.h"
namespace events{
    class button_enabled : public event{
        public: // * constructor and op overloads
            button_enabled(const size_t id)
			: event(ids::button_enabled_id), button_id_(id){}
        public : // * methods
            static int get_static_type(){
			    return ids::button_enabled_id;
		    }
            size_t get_button_id() const{
                return button_id_;
            }
        private : // * fields
            const size_t button_id_;
    };
    class button_disabled : public event{
        public: // * constructor and op overloads
            button_disabled(const size_t id)
			: event(ids::button_disabled_id), button_id_(id){}
        public : // * methods
            static int get_static_type(){
			    return ids::button_disabled_id;
		    }
            size_t get_button_id() const{
                return button_id_;
            }
        private : // * fields
            const size_t button_id_;
    };
    class button_hover : public event{
        public: // * constructor
            button_hover(int hovered_button_id, int unhovered_button_id, Vector2 previous_hover_position)
            : event(ids::button_hover_id), hovered_button_id_(hovered_button_id), unhovered_button_id_(unhovered_button_id), previous_hover_position_(previous_hover_position){}
        public: // * methods
            static int get_static_type(){
                return ids::button_hover_id;
            }
            int get_hovered_button_id() const{ return hovered_button_id_;}
            int get_unhovered_button_id() const{return unhovered_button_id_;}
            Vector2 get_previous_hover_position() const{return previous_hover_position_;}
        private: // * fields
            const int hovered_button_id_;
            const int unhovered_button_id_;
            const Vector2 previous_hover_position_;
    };
}
#endif