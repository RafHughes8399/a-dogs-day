#ifndef ITEM_STACK_H
#define ITEM_STACK_H
#include <cstdint>
#include <algorithm>
#include <vector>
// multi purpose item stack, usable for food counters and displaying inventory
// operates like a stack, under the hood uses an array, with a stack limit
#include "items.h"
#define STACK_LIMIT 64 // because [unint8] 
namespace item_stack{
    class item_stack{
        public: // * constructor and op overloads
            ~item_stack() = default;
            item_stack()
            :items_({}) {}
            
            item_stack(std::vector<items::food_item>& items)
            :items_(items){}

            item_stack(std::vector<size_t> item_ids)
            : item_stack(){
                for(size_t& id : item_ids){
                    items_.push_back(items::food_item(id));
                }
            }
            item_stack(const item_stack& other) = default;
            item_stack(item_stack&& other) = default;

            item_stack& operator=(const item_stack& other) = default;
            item_stack& operator=(item_stack&& other) = default;
        public: // * methods
            bool empty() const;
            items::food_item& head();
            // size is the number of item objects - does not consider count 
            size_t size() const;
            // * is a stack so these two only interact with the head of the list
            size_t take();
            // total is the number of total items - does consider count
            size_t total() const;
            void place(size_t item_id);
            void pop();
            void push(size_t item_id);
        private: // * methods and fields
            std::vector<items::food_item> items_;
    };
}
#endif