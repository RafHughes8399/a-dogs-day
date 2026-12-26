#ifndef QUERIES_H
#define QUERIES_H

#include <algorithm>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <unordered_map>
#include <variant>
#include <vector>

#include "hitbox.h"
#include "raglib.h"
namespace queries{
    enum ids{
        is_colliding = 0,
        collision,
        place_decoration,
        path,
        create_hud_button,
        create_food_entity_id,
        size
    };
    using query_result = std::variant<std::monostate, bool, size_t, std::vector<Vector2>>;

    class query{
        public: // * constructor and op overloads
            virtual ~query() = default;
            query(int id)
            : type_(id){}

            query(query&& other) = default;
            query& operator=(query&& other) = delete;
        public: // * methods
            int get_type() const{
                return type_;
            }
        protected: // * methods and fields
            const int type_;
    };

    class is_colliding_query : public query{
        public: // * constructor and op overloads
            is_colliding_query(hitbox::hitbox box, int id)
            : query(ids::is_colliding), box_(box), id_(id){}
        public: // * methods
            hitbox::hitbox get_bounds() const{
                return box_;
            }
            int get_id() const{
                return id_;
            }
            static int get_static_type(){
                return ids::is_colliding;
            }
        private: // * methods and fields
            hitbox::hitbox box_;
            int id_;
    };
    class collision_query : public query{
        public: // * constructor and op overloads
            collision_query(hitbox::hitbox box, int id)
            : query(ids::collision), box_(box), id_(id){}
        public: // * methods
            hitbox::hitbox get_bounds() const{
                return box_;
            }
            int get_id() const{
                return id_;
            }
            static int get_static_type(){
                return ids::collision;
            }
        private: // * methods and fields
            hitbox::hitbox box_;
            int id_;
    };
    class can_place_decoration : public query{
        public: // * constructor and op overloads
            can_place_decoration(Rectangle rectangle, int id)
            : query(ids::place_decoration), decoration_id_(id), decoration_rectanlge_(rectangle){}
        public: // * methods
            int get_decoration_id() const {
                return decoration_id_;
            }
            static int get_static_type(){
                return ids::place_decoration;
            }
            Rectangle get_decoration_rectangle() const{
                return decoration_rectanlge_;
            }
        private: // * methods and fields
            int decoration_id_;
            Rectangle decoration_rectanlge_;
    };
    class path_query : public query{
        public: // * constructor and op overloads
            path_query(Vector2 source, Vector2 destination, Vector2 direction)
            : query(ids::path), destination_(destination), direction_(direction), source_(source){}
        public: // * methods
            static int get_static_type(){
                return ids::path;
            }
            Vector2 get_destination() const{
                return destination_;
            }
            Vector2 get_direction() const{
                return direction_;
            }
            Vector2 get_source() const{
                return source_;
            }
        private: // * methods and fields
            Vector2 destination_;
            Vector2 direction_;
            Vector2 source_;
    };
    class create_hud_button_query : public query{
        public: // * constructor and op overloads
            create_hud_button_query(size_t owner, size_t kind, Vector2 position, size_t subject = 0)
            : query(ids::create_hud_button), kind_(kind), owner_(owner), subject_(subject), position_(position){}
        public: // * methods
            static int get_static_type(){
                return ids::create_hud_button;
            }
            size_t get_kind() const{
                return kind_;
            }
            size_t get_owner() const{
                return owner_;
            }
            size_t get_subject() const{
                return subject_;
            }
            Vector2 get_position() const{
                return position_;
            }
        private: // * methods and fields
            size_t kind_;
            size_t owner_;
            size_t subject_;
            Vector2 position_;
    };

    class create_food_entity_query : public query{
        public: // * constructor and op overloads
        create_food_entity_query(size_t food_id, Vector2 position)
        :query(ids::create_food_entity_id), food_id_(food_id), position_(position){}

        public: // * methods
            static int get_static_type(){
                return ids::create_food_entity_id;
            }
            size_t get_food_id() const{
                return food_id_;
            }   
            Vector2 get_position() const{
                return position_;
            }
        private: // * 
            const size_t food_id_;
            const Vector2 position_;
    };

    class query_handler_interface{
        public: // * constructor and op overloads
            virtual ~query_handler_interface() = default;
            query_handler_interface() = default;
            query_handler_interface(const query_handler_interface& other) = default;
            query_handler_interface(query_handler_interface&& other) = default;

            query_handler_interface& operator=(const query_handler_interface& other) = delete;
            query_handler_interface& operator=(query_handler_interface&& other) = delete;
        public: // * methods
            query_result execute(const query& q){
                return call_query(q);
            }
            virtual size_t get_handler_id() const = 0;
        protected: // * methods and fields
            virtual query_result call_query(const query& q) = 0;
    };

    template<typename Q>
    class query_handler : public query_handler_interface{
        public: // * constructor and op overloads
            ~query_handler() override = default;
            query_handler(std::function<query_result(const Q& q)> handle)
            : handler_id_(next_handler_id_++), handler_(handle){}
            query_handler(const query_handler& other) = default;
		    query_handler(query_handler&& other) = default;
		
		    query_handler& operator=(const query_handler& other) = default;
		    query_handler& operator=(query_handler&& other) = default;
        public: // * methods
            size_t get_handler_id() const override{
                return handler_id_;
            }
            query_result call_query(const query& q) override{
                return handler_(static_cast<const Q&>(q));
            }
        private: // * methods and fields
            inline static size_t next_handler_id_ = 0;
            size_t handler_id_;
            std::function<query_result (const Q& q)> handler_;
    };
    class query_executor{
        public: // * methods
            query_result execute_query(const query& query){
                auto handler = subscriber_map_.find(query.get_type());
                if(handler == subscriber_map_.end()){ return std::monostate{}; }
                return handler->second->execute(query);
            }
            void subscribe(int query_key, std::unique_ptr<query_handler_interface> handler){
                subscriber_map_[query_key] = std::move(handler);
            }
            void unsubscribe(int query_key, size_t handler_id){
                auto found = subscriber_map_.find(query_key);
                if(found == subscriber_map_.end() or found->second->get_handler_id() != handler_id){ return; }
                subscriber_map_.erase(found);
            }
        private: // * methods and fields
            std::unordered_map<int, std::unique_ptr<query_handler_interface>> subscriber_map_;
    };
    template<typename T>
    std::optional<T> query_value(const query_result& result){
        if(auto* value = std::get_if<T>(&result)){ return *value; }
        return std::nullopt;
    }
    extern query_executor executor_;
}
#endif
