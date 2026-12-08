#pragma once

#include "PlayerId.hpp"

class Point{

    private:

        PlayerId owner;
        
    public:

        Point(PlayerId owner) : owner(owner){}

        PlayerId get_owner() const {

            return owner;

        }

        bool operator==(const Point& another){

            return (owner == another.owner);

        }

};