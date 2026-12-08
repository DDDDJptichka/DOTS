#pragma once

#include <optional>

#include "Point.hpp"

class Cell{

    private:

        std::optional<Point> point;
        bool blocked = false;

    public:

        Cell(const std::optional<Point>& point = std::nullopt, bool blocked = false) : point(point), blocked(blocked){}

        const std::optional<Point>& get_point() const{

            return point;

        }

        void set_point(const Point& p){

            point = p;

        }

        void remove_point(){

            point.reset();

        }

        bool has_point() const{

            return point.has_value();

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

            return ((point.value() == another.point.value()) && (blocked == another.blocked));

        }

};