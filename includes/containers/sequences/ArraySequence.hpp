#pragma once

#include <initializer_list>

#include "DynamicArray.hpp"
#include "Sequence.hpp"

#include "Exception.hpp"

template <class T> class ArraySequence : public Sequence<T>{

    protected:

        DynamicArray<T> array;
        size_t size = 0;

        void increase_capacity(){

            if (size == array.get_size()){

                array.resize(size == 0 ? 1 : 2 * size);

            }

        }

        void append_internal(T item){

            increase_capacity();

            array.set(size, item);
            ++size;

        }

        void prepend_internal(T item){

            increase_capacity();

            for (int i = size; i > 0; --i){

                array.set(i, array.get(i - 1));

            }

            array.set(0, item);
            ++size;

        }

        void insert_at_internal(T item, int index){

            if ((index < 0) || (index > size)){

                throw index_out_of_range("Index Out Of Range");

            }

            if (index == 0){

                prepend_internal(item);

                return;

            }

            if (index == size){

                append_internal(item);

                return;

            }

            increase_capacity();

            for (int i = size; i > index; --i){

                array.set(i, array.get(i - 1));

            }

            array.set(index, item);
            ++size;

        }

    public:

        ArraySequence() : array(0){}

        ArraySequence(size_t size) : array(size), size(size){}

        ArraySequence(T *items, size_t count) : array(items, count), size(count){}

        ArraySequence(const DynamicArray<T> &arr) : array(arr), size(arr.get_size()){}

        ArraySequence(const ArraySequence<T> &another) : array(another.array), size(another.size){}

        ArraySequence(std::initializer_list<T> items) : array(items.size()), size(items.size()){

            size_t i = 0;

            for (auto& item : items){

                array[i] = item;
                ++i;

            }

        }

        ~ArraySequence() override{}

        void set(int index, T item){

            if ((index < 0) || (index >= size)){

                throw index_out_of_range("Index Out Of Range");

            }

            array.set(index, item);

        }

        T get_first() const override{

            if (size == 0){

                throw empty_container("Array is empty!");

            }

            return array.get(0);

        }

        T get_last() const override{

            if (size == 0){

                throw empty_container("Array is empty");

            }

            return array.get(size - 1);

        }

        T& get(int index) override{

            if ((index < 0) || (index >= size)){

                throw index_out_of_range("Index Out Of Range");

            }

            return array[index];

        }

        const T& get(int index) const override{

            if ((index < 0) || (index >= size)){

                throw index_out_of_range("Index Out Of Range");

            }

            return array[index];

        }

        size_t get_length() const override{

            return size;

        }

        Sequence<T> *append(T item) override{

            append_internal(item);

            return this;

        }

        Sequence<T> *prepend(T item) override{

            prepend_internal(item);

            return this;

        }

        Sequence<T> *insert_at(T item, int index) override{

            insert_at_internal(item, index);

            return this;

        }

        void remove_at(int index) override{

            if ((index < 0) || (index >= size)){

                throw index_out_of_range("Index Out Of Range");

            }

            for (size_t i = index; i + 1 < size; ++i){

                array[i] = array[i + 1];

            }

            array[size - 1] = T{};
            --size;

        }

        Sequence<T> *get_sub_sequence(int start_index, int end_index) const override{

            if ((start_index < 0) || (end_index < 0) || (start_index >= size) || (end_index >= size)){

                throw index_out_of_range("Index Out Of Range");

            }

            ArraySequence<T> items(abs(start_index - end_index) + 1);

            if (start_index <= end_index){

                for (size_t i = start_index; i <= end_index; ++i){

                    items.set(i - start_index, array.get(i));

                }

            }
            else{

                for (int i = start_index; i >= end_index; --i){

                    items.set(abs(start_index - i), array.get(i));

                }

            }

            Sequence<T> *sub_sequence = new ArraySequence<T>(items);

            return sub_sequence;

        }

        Sequence<T> *concat(Sequence<T> *sequence) const override{

            if (sequence == nullptr){

                Sequence<T> *res_sequence = new ArraySequence<T>(array);

                return res_sequence;

            }

            size_t seq_size = sequence->get_length();
            ArraySequence<T> *res_sequence = new ArraySequence<T>(size + seq_size);

            for (size_t i = 0; i < size; ++i){

                res_sequence->set(i, array[i]);

            }

            for (size_t i = 0; i < seq_size; ++i){

                res_sequence->set(i + size, sequence->get(i));

            }

            return res_sequence;

        }

        ArraySequence<T> &operator=(const ArraySequence<T> &other){

            if (this == &other){

                return *this;

            }
            
            array = other.array;
            size = other.size;

            return *this;

        }

        ArraySequence<T>& operator=(ArraySequence<T>&& other) noexcept{

            if (this == &other){

                return *this;

            }

            array = std::move(other.array);
            size = other.size;

            other.size = 0;

            return *this;

        }

        ArraySequence<T> operator+(const ArraySequence<T> &other) const{

            ArraySequence<T> new_seq(size + other.size);

            for (size_t i = 0; i < size; ++i){

                new_seq[i] = array[i];

            }

            for (size_t i = 0; i < other.size; ++i){

                new_seq[size + i] = other.array[i];

            }

            return new_seq;

        }

        T& operator[](int index){

            return get(index);

        }

        const T& operator[](int index) const{

            return get(index);

        }

        size_t get_capacity() const{

            return array.get_size();

        }

        bool operator==(const ArraySequence<T>& another) const{

            if (size != another.size){

                return false;

            }

            for (size_t i = 0; i < size; ++i){

                if (array[i] != another.array[i]){

                    return false;

                }

            }

            return true;

        }

};