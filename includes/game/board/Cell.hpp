#pragma once

#include <optional>

#include "Dot.hpp"

class Cell{

    private:

        std::optional<Dot> dot;
        bool blocked = false;

    public:

        Cell(const std::optional<Dot>& dot = std::nullopt, bool blocked = false) : dot(dot), blocked(blocked){}

        const std::optional<Dot>& get_dot() const{

            return dot;

        }

        void set_dot(const Dot& p){

            dot = p;

        }

        void remove_dot(){

            dot.reset();

        }

        bool has_dot() const{

            return dot.has_value();

        }

        bool is_blocked() const{

            return blocked;

        }

        void block(){

            blocked = true;

        }

        void unblock(){

            blocked = false;

        }

        bool operator==(const Cell& another){

            return ((dot.value() == another.dot.value()) && (blocked == another.blocked));

        }

};