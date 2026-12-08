#pragma once

#include "HashTable.hpp"
#include "Position.hpp"
#include "Cell.hpp"

class Board{

    private:

        HashTable<Position, Cell> board;

    public:

        Board() : board([](Position pos) -> size_t{
            
            return std::hash<long long int>{}(pos.get_x()) * 17 + std::hash<long long int>{}(pos.get_y());
        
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