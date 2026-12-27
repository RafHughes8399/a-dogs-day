#ifndef ITEM_REF_H
#define ITEM_REF_H

#include <cstddef>

namespace items{
    class item_ref{
        public: // * constructor and op overloads
            ~item_ref() = default;
            item_ref(size_t category, size_t id)
            :category_(category), id_(id){}
            item_ref(const item_ref& other) = default;
            item_ref(item_ref&& other) = default;
            item_ref& operator=(const item_ref& other) = default;
            item_ref& operator=(item_ref&& other) = default;
            bool operator==(const item_ref& other) const = default;
        public: // * methods
            static item_ref unpack(size_t packed);
            size_t get_category() const;
            size_t get_id() const;
            size_t pack() const;
        private: // * methods and fields
            size_t category_;
            size_t id_;
            static const size_t id_bits = 16;
    };
}
#endif
