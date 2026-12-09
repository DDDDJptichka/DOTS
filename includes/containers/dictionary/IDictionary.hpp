#pragma once

#include <cstddef>
#include <expected>

#include "DictionaryError.hpp"
#include "ArraySequence.hpp"

template <class TKey, class TElement> class IDictionary{

    public:

        virtual size_t get_count() const = 0;
        virtual size_t get_capacity() const = 0;
        virtual TElement& get(TKey key) = 0;
        virtual const TElement& get(TKey key) const = 0;
        virtual bool contains_key(TKey key) const = 0;
        [[nodiscard]] virtual std::expected<void, DictionaryError> add(TKey key, TElement element) = 0;
        [[nodiscard]] virtual std::expected<void, DictionaryError> remove(TKey key) = 0;
        virtual TElement& operator[](TKey key) = 0;
        virtual const TElement& operator[](TKey key) const = 0;
        virtual ArraySequence<TKey> get_keys() const = 0;
        virtual void clear() = 0;

        virtual ~IDictionary() = default;

};