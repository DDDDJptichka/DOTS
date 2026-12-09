#pragma once

#include <memory>
#include <functional>
#include <boost/container_hash/hash.hpp>

#include "ArraySequence.hpp"
#include "IDictionary.hpp"

template <class TKey, class TElement> class HashTable : public IDictionary<TKey, TElement>{

    private:

        ArraySequence<ArraySequence<std::pair<TKey, TElement>>> buckets;
        size_t count;
        size_t bucket_count;
        size_t (*hash_function)(TKey);

        void rehash(size_t new_bucket_count){

            ArraySequence<ArraySequence<std::pair<TKey, TElement>>> new_buckets(new_bucket_count);

            for (size_t i = 0; i < bucket_count; ++i){

                size_t len = buckets[i].get_length();

                for (size_t j = 0; j < len; ++j){

                    auto &elem = buckets[i][j];
                    size_t index = hash_function(elem.first) % new_bucket_count;
                    new_buckets[index].append(elem);

                }

            }

            buckets = std::move(new_buckets);
            bucket_count = new_bucket_count;

        }

    public:

        HashTable(size_t (*hash_function)(TKey) = [](TKey key){return boost::hash<TKey>{}(key);}, size_t bucket_count = 128){

            if (bucket_count == 0){

                throw invalid_capacity("Invalid Capacity");

            }

            this->bucket_count = bucket_count;
            this->hash_function = hash_function;
            this->count = 0;

            buckets = ArraySequence<ArraySequence<std::pair<TKey, TElement>>>(bucket_count);

        }

        size_t get_count() const override{

            return count;

        }

        size_t get_capacity() const override{

            return bucket_count;

        }

        TElement& get(TKey key) override{

            size_t bucket_index = hash_function(key) % bucket_count;
            size_t bucket_size = buckets[bucket_index].get_length();

            for (size_t i = 0; i < bucket_size; ++i){

                if (buckets[bucket_index][i].first == key){

                    return buckets[bucket_index][i].second;

                }

            }

            throw key_not_found("Key Not Found");

        }

        const TElement& get(TKey key) const override{

            size_t bucket_index = hash_function(key) % bucket_count;
            size_t bucket_size = buckets[bucket_index].get_length();

            for (size_t i = 0; i < bucket_size; ++i){

                if (buckets[bucket_index][i].first == key){

                    return buckets[bucket_index][i].second;

                }

            }

            throw key_not_found("Key Not Found");

        }
        
        bool contains_key(TKey key) const override{

            size_t bucket_index = hash_function(key) % bucket_count;
            size_t bucket_size = buckets[bucket_index].get_length();

            for (size_t i = 0; i < bucket_size; ++i){

                if (buckets[bucket_index][i].first == key){

                    return 1;

                }

            }

            return 0;

        }

        void add(TKey key, TElement element) override{

            if (contains_key(key)){

                throw key_already_exists("Key Already Exists");

            }

            if ((double)(count + 1) / bucket_count > 0.777){

                rehash(bucket_count * 2);

            }

            size_t bucket_index = hash_function(key) % bucket_count;
            buckets[bucket_index].append(std::pair(key, element));
            ++count;

        }

        void remove(TKey key) override{

            size_t bucket_index = hash_function(key) % bucket_count;
            size_t bucket_size = buckets[bucket_index].get_length();

            for (size_t i = 0; i < bucket_size; ++i){

                if (buckets[bucket_index][i].first == key){

                    buckets[bucket_index].remove_at(i);
                    --count;
                    
                    return;

                }

            }

            throw key_not_found("Key Not Found");

        }

        ArraySequence<TKey> get_keys() const override{

            ArraySequence<TKey> keys;

            for (size_t i = 0; i < bucket_count; ++i){

                size_t len = buckets[i].get_length();

                for (size_t j = 0; j < len; ++j){

                    keys.append(buckets[i][j].first);

                }

            }

            return keys;

        }

        void clear() override{

            buckets = ArraySequence<ArraySequence<std::pair<TKey, TElement>>>(bucket_count);
            count = 0;

        }

        TElement& operator[](TKey key) override{

            size_t bucket_index = hash_function(key) % bucket_count;
            size_t bucket_size = buckets[bucket_index].get_length();

            for (size_t i = 0; i < bucket_size; ++i){

                if (buckets[bucket_index][i].first == key){

                    return buckets[bucket_index][i].second;

                }

            }

            if ((double)(count + 1) / bucket_count > 0.777){

                rehash(bucket_count * 2);

                bucket_index = hash_function(key) % bucket_count;
                bucket_size = buckets[bucket_index].get_length();

            }

            buckets[bucket_index].append(std::pair(key, TElement{}));
            ++count;

            return buckets[bucket_index][bucket_size].second;

        }

        const TElement& operator[](TKey key) const override{

            size_t bucket_index = hash_function(key) % bucket_count;
            size_t bucket_size = buckets[bucket_index].get_length();

            for (size_t i = 0; i < bucket_size; ++i){

                if (buckets[bucket_index][i].first == key){

                    return buckets[bucket_index][i].second;

                }

            }

            throw key_not_found("Key Not Found");

        }

};