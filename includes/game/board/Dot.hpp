#pragma once

#include "PlayerId.hpp"

class Dot{

    private:

        PlayerId owner;
        
    public:

        Dot(PlayerId owner) : owner(owner){}

        PlayerId get_owner() const {

            return owner;

        }

        bool operator==(const Dot& another){

            return (owner == another.owner);

        }

};