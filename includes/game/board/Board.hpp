#pragma once

#include <boost/container_hash/hash.hpp>
#include <expected>

#include "HashTable.hpp"
#include "Position.hpp"
#include "Cell.hpp"
#include "BoardError.hpp"

class Board{

    private:

        using NeighbourCount = size_t;

        std::unique_ptr<IDictionary<Position, Cell>> board;
        std::unique_ptr<IDictionary<Position, NeighbourCount>> possible_moves;

        static size_t position_hash(Position pos){

            size_t seed = 0;

            boost::hash_combine(seed, pos.get_x());
            boost::hash_combine(seed, pos.get_y());

            return seed;

        }

        Board(std::unique_ptr<IDictionary<Position, Cell>> b, std::unique_ptr<IDictionary<Position, NeighbourCount>> psb_mvs) :
            board(std::move(b)), possible_moves(std::move(psb_mvs)){}

    public:

        Board() : Board(std::make_unique<HashTable<Position, Cell>>(position_hash),
            std::make_unique<HashTable<Position, NeighbourCount>>(position_hash)){}

        template <template <typename Key, typename Value> class Dict> static Board from_any_dict(){

            return Board(std::make_unique<Dict<Position, Cell>>(), std::make_unique<Dict<Position, NeighbourCount>>());

        }

        bool is_free(Position pos) const{

            return !(board->contains_key(pos));

        }

        std::optional<Cell> get_cell(Position pos) const{

            if (board->contains_key(pos)){

                return board->get(pos);

            }

            return std::nullopt;

        }

        [[nodiscard]] std::expected<void, BoardError> make_move(const Position& pos, const Dot& Dot){

            auto res = board->add(pos, Cell(Dot));

            if (!res.has_value()){

                return std::unexpected(BoardError::POSITION_NOT_FREE);

            }

            (void)possible_moves->remove(pos);

            int dirs[8][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};

            for(auto &dir : dirs){

                Position possib_pos = pos + Position(dir[0], dir[1]);

                if (is_free(possib_pos)){

                    ++(*possible_moves)[possib_pos];

                }

            }

            return {};

        }

        std::optional<NeighbourCount> get_adjacent_dot_count(const Position& pos) const{

            if (!possible_moves->contains_key(pos)){

                return std::nullopt;

            }

            return possible_moves->get(pos);

        }

        ArraySequence<Position> get_possible_moves() const{

            return possible_moves->get_keys();

        }

        bool has_dot(const Position& pos) const{

            return (board->contains_key(pos) && board->get(pos).has_dot());

        }

        bool is_blocked(const Position& pos) const{

            return (board->contains_key(pos) && board->get(pos).is_blocked());

        }

};