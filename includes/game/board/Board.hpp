#pragma once

#include <boost/container_hash/hash.hpp>

#include "HashTable.hpp"
#include "Position.hpp"
#include "Cell.hpp"

class Board{

    private:

        HashTable<Position, Cell> board;

    public:

        Board() : board([](Position pos) -> size_t{
            
            size_t seed = 0;

            boost::hash_combine(seed, pos.get_x());
            boost::hash_combine(seed, pos.get_y());

            return seed;
        
        }){}

        bool is_free(Position pos) const{

            return !(board.contains_key(pos));

        }

        std::optional<Cell> get_cell(Position pos) const{

            if (board.contains_key(pos)){

                return board.get(pos);

            }

            return std::nullopt;

        }

};