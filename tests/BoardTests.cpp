#include <gtest/gtest.h>

#include "Board.hpp"

TEST(BoardTest, EmptyBoard){

    Board board;

    EXPECT_TRUE(board.is_free(Position(0, 0)));
    EXPECT_TRUE(board.is_free(Position(1, 1)));
    EXPECT_TRUE(board.is_free(Position(-1, -1)));

}

TEST(BoardTest, GetEmptyCell){

    Board board;

    EXPECT_FALSE(board.get_cell(Position(0, 0)).has_value());
    EXPECT_FALSE(board.get_cell(Position(1, 1)).has_value());
    EXPECT_FALSE(board.get_cell(Position(-1, -1)).has_value());

}

TEST(BoardTest, DistantPositions){

    Board board;

    EXPECT_TRUE(board.is_free(Position(100000, 100000)));
    EXPECT_TRUE(board.is_free(Position(-100000, -100000)));

    EXPECT_FALSE(board.get_cell(Position(100000, 100000)).has_value());
    EXPECT_FALSE(board.get_cell(Position(-100000, -100000)).has_value());

}

TEST(BoardTest, RepeatedGetCell){

    Board board;

    Position pos(5, 5);

    board.get_cell(pos);
    board.get_cell(pos);

    EXPECT_TRUE(board.is_free(pos));
    EXPECT_FALSE(board.get_cell(pos).has_value());

}

TEST(BoardTest, ConstBoard){

    const Board board;

    EXPECT_TRUE(board.is_free(Position(0, 0)));
    EXPECT_FALSE(board.get_cell(Position(0, 0)).has_value());

}

TEST(BoardTest, MakeMove){

    Board board;

    Position pos(0, 0);
    Dot dot(PlayerId::FIRST);

    ASSERT_TRUE(board.make_move(pos, dot).has_value());

    EXPECT_FALSE(board.is_free(pos));

    auto cell = board.get_cell(pos);

    ASSERT_TRUE(cell.has_value());
    ASSERT_TRUE(cell->has_dot());

    EXPECT_FALSE(cell->is_blocked());
    EXPECT_EQ(cell->get_dot().value().get_owner(), PlayerId::FIRST);

}

TEST(BoardTest, MakeMoveSecondPlayer){

    Board board;

    Position pos(1, 1);
    Dot dot(PlayerId::SECOND);

    ASSERT_TRUE(board.make_move(pos, dot).has_value());

    EXPECT_FALSE(board.is_free(pos));

    auto cell = board.get_cell(pos);

    ASSERT_TRUE(cell.has_value());
    ASSERT_TRUE(cell->has_dot());

    EXPECT_FALSE(cell->is_blocked());
    EXPECT_EQ(cell->get_dot().value().get_owner(), PlayerId::SECOND);

}

TEST(BoardTest, MakeMoveOccupiedPosition){

    Board board;

    Position pos(0, 0);

    ASSERT_TRUE(board.make_move(pos, Dot(PlayerId::FIRST)).has_value());

    auto res = board.make_move(pos, Dot(PlayerId::SECOND));

    ASSERT_FALSE(res.has_value());
    EXPECT_EQ(res.error(), BoardError::POSITION_NOT_FREE);

    auto cell = board.get_cell(pos);

    ASSERT_TRUE(cell.has_value());
    ASSERT_TRUE(cell->has_dot());

    EXPECT_EQ(cell->get_dot().value().get_owner(), PlayerId::FIRST);

}

TEST(BoardTest, RepeatedMove){

    Board board;

    Position pos(0, 0);
    Dot dot(PlayerId::FIRST);

    ASSERT_TRUE(board.make_move(pos, dot).has_value());

    auto res = board.make_move(pos, dot);

    ASSERT_FALSE(res.has_value());
    EXPECT_EQ(res.error(), BoardError::POSITION_NOT_FREE);

    EXPECT_FALSE(board.is_free(pos));

}

TEST(BoardTest, MultipleMoves){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 0), Dot(PlayerId::SECOND)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 1), Dot(PlayerId::FIRST)).has_value());

    EXPECT_FALSE(board.is_free(Position(0, 0)));
    EXPECT_FALSE(board.is_free(Position(1, 0)));
    EXPECT_FALSE(board.is_free(Position(1, 1)));

    EXPECT_TRUE(board.is_free(Position(0, 1)));

    auto first = board.get_cell(Position(0, 0));
    auto second = board.get_cell(Position(1, 0));
    auto third = board.get_cell(Position(1, 1));

    ASSERT_TRUE(first.has_value());
    ASSERT_TRUE(second.has_value());
    ASSERT_TRUE(third.has_value());

    ASSERT_TRUE(first->has_dot());
    ASSERT_TRUE(second->has_dot());
    ASSERT_TRUE(third->has_dot());

    EXPECT_EQ(first->get_dot().value().get_owner(), PlayerId::FIRST);
    EXPECT_EQ(second->get_dot().value().get_owner(), PlayerId::SECOND);
    EXPECT_EQ(third->get_dot().value().get_owner(), PlayerId::FIRST);

}

TEST(BoardTest, FreeNeighboursAfterMove){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    int dirs[8][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};

    for (const auto& dir : dirs){

        Position pos(dir[0], dir[1]);

        EXPECT_TRUE(board.is_free(pos));
        EXPECT_FALSE(board.get_cell(pos).has_value());

    }

}

TEST(BoardTest, MoveNegativePosition){

    Board board;

    Position pos(-100, -200);

    ASSERT_TRUE(board.make_move(pos, Dot(PlayerId::FIRST)).has_value());

    EXPECT_FALSE(board.is_free(pos));
    EXPECT_TRUE(board.is_free(Position(100, 200)));

    auto cell = board.get_cell(pos);

    ASSERT_TRUE(cell.has_value());
    ASSERT_TRUE(cell->has_dot());

    EXPECT_EQ(cell->get_dot().value().get_owner(), PlayerId::FIRST);

}

TEST(BoardTest, MoveDistantPositions){

    Board board;

    Position first(10000000000LL, 10000000000LL);
    Position second(-10000000000LL, -10000000000LL);

    ASSERT_TRUE(board.make_move(first, Dot(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(second, Dot(PlayerId::SECOND)).has_value());

    EXPECT_FALSE(board.is_free(first));
    EXPECT_FALSE(board.is_free(second));

    EXPECT_TRUE(board.is_free(Position(0, 0)));

    auto first_cell = board.get_cell(first);
    auto second_cell = board.get_cell(second);

    ASSERT_TRUE(first_cell.has_value());
    ASSERT_TRUE(second_cell.has_value());

    ASSERT_TRUE(first_cell->has_dot());
    ASSERT_TRUE(second_cell->has_dot());

    EXPECT_EQ(first_cell->get_dot().value().get_owner(), PlayerId::FIRST);
    EXPECT_EQ(second_cell->get_dot().value().get_owner(), PlayerId::SECOND);

}

TEST(BoardTest, GetCellIndependence){

    Board board;

    Position pos(0, 0);

    ASSERT_TRUE(board.make_move(pos, Dot(PlayerId::FIRST)).has_value());

    auto cell = board.get_cell(pos);

    ASSERT_TRUE(cell.has_value());

    cell->remove_dot();
    cell->block();

    auto original = board.get_cell(pos);

    ASSERT_TRUE(original.has_value());
    ASSERT_TRUE(original->has_dot());

    EXPECT_FALSE(original->is_blocked());
    EXPECT_EQ(original->get_dot().value().get_owner(), PlayerId::FIRST);

}

TEST(BoardTest, ConstBoardAfterMove){

    Board board;

    Position pos(0, 0);

    ASSERT_TRUE(board.make_move(pos, Dot(PlayerId::FIRST)).has_value());

    const Board& const_board = board;

    EXPECT_FALSE(const_board.is_free(pos));
    EXPECT_TRUE(const_board.is_free(Position(1, 1)));

    auto cell = const_board.get_cell(pos);

    ASSERT_TRUE(cell.has_value());
    ASSERT_TRUE(cell->has_dot());

    EXPECT_EQ(cell->get_dot().value().get_owner(), PlayerId::FIRST);

}

TEST(BoardTest, ManyMoves){

    Board board;

    for (int i = 0; i < 1000; ++i){

        ASSERT_TRUE(board.make_move(Position(i, i), Dot(PlayerId::FIRST)).has_value());

    }

    for (int i = 0; i < 1000; ++i){

        EXPECT_FALSE(board.is_free(Position(i, i)));

        auto cell = board.get_cell(Position(i, i));

        ASSERT_TRUE(cell.has_value());
        ASSERT_TRUE(cell->has_dot());

        EXPECT_EQ(cell->get_dot().value().get_owner(), PlayerId::FIRST);

    }

    EXPECT_TRUE(board.is_free(Position(1000, 1000)));

}

TEST(BoardTest, AdjancentCountOfEmptyBoard){

    Board board;

    EXPECT_FALSE(board.get_adjacent_dot_count(Position(0, 0)).has_value());

}

TEST(BoardTest, AdjancentCountOfOneNeighbour){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    EXPECT_EQ(board.get_adjacent_dot_count(Position(0, 1)).value(), 1);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(0, -1)).value(), 1);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(1, 0)).value(), 1);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(-1, 0)).value(), 1);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(1, 1)).value(), 1);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(1, -1)).value(), 1);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(-1, 1)).value(), 1);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(-1, -1)).value(), 1);

    EXPECT_FALSE(board.get_adjacent_dot_count(Position(0, 0)).has_value());

}

TEST(BoardTest, AdjacentCountOfTwoNeighbours){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 0), Dot(PlayerId::SECOND)).has_value());

    EXPECT_EQ(board.get_adjacent_dot_count(Position(0, 1)).value(), 2);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(1, 1)).value(), 2);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(0, -1)).value(), 2);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(1, -1)).value(), 2);

    EXPECT_EQ(board.get_adjacent_dot_count(Position(-1, 0)).value(), 1);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(2, 0)).value(), 1);

    EXPECT_FALSE(board.get_adjacent_dot_count(Position(0, 0)).has_value());
    EXPECT_FALSE(board.get_adjacent_dot_count(Position(1, 0)).has_value());

}

TEST(BoardTest, AdjacentCountOfThreeNeighbours){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 0), Dot(PlayerId::SECOND)).has_value());
    ASSERT_TRUE(board.make_move(Position(0, 1), Dot(PlayerId::FIRST)).has_value());

    EXPECT_EQ(board.get_adjacent_dot_count(Position(1, 1)).value(), 3);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(-1, 0)).value(), 2);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(2, 0)).value(), 1);

}

TEST(BoardTest, AdjacentCountOfEightNeighbours){

    Board board;

    int dirs[8][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};

    for (const auto& dir : dirs){

        ASSERT_TRUE(board.make_move(Position(dir[0], dir[1]), Dot(PlayerId::FIRST)).has_value());

    }

    EXPECT_EQ(board.get_adjacent_dot_count(Position(0, 0)).value(), 8);

}

TEST(BoardTest, AdjacentCountAfterOccupation){

    Board board;

    ASSERT_TRUE(board.make_move(Position(-1, 0), Dot(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 0), Dot(PlayerId::SECOND)).has_value());

    EXPECT_EQ(board.get_adjacent_dot_count(Position(0, 0)).value(), 2);

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    EXPECT_FALSE(board.get_adjacent_dot_count(Position(0, 0)).has_value());

    EXPECT_EQ(board.get_adjacent_dot_count(Position(0, 1)).value(), 3);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(0, -1)).value(), 3);

}

TEST(BoardTest, AdjacentCountOfDistantPosition){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    EXPECT_FALSE(board.get_adjacent_dot_count(Position(2, 0)).has_value());
    EXPECT_FALSE(board.get_adjacent_dot_count(Position(0, 2)).has_value());
    EXPECT_FALSE(board.get_adjacent_dot_count(Position(2, 2)).has_value());

    EXPECT_FALSE(board.get_adjacent_dot_count(Position(100, 100)).has_value());

}

TEST(BoardTest, AdjacentCountOfDistantDots){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(Position(100, 100), Dot(PlayerId::SECOND)).has_value());

    EXPECT_EQ(board.get_adjacent_dot_count(Position(0, 1)).value(), 1);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(1, 1)).value(), 1);

    EXPECT_EQ(board.get_adjacent_dot_count(Position(100, 101)).value(), 1);
    EXPECT_EQ(board.get_adjacent_dot_count(Position(101, 101)).value(), 1);

    EXPECT_FALSE(board.get_adjacent_dot_count(Position(50, 50)).has_value());

}

TEST(BoardTest, AdjacentCountAfterInvalidMove){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    auto res = board.make_move(Position(0, 0), Dot(PlayerId::SECOND));

    ASSERT_FALSE(res.has_value());
    EXPECT_EQ(res.error(), BoardError::POSITION_NOT_FREE);

    int dirs[8][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};

    for (const auto& dir : dirs){

        EXPECT_EQ(board.get_adjacent_dot_count(Position(dir[0], dir[1])).value(), 1);

    }

    EXPECT_FALSE(board.get_adjacent_dot_count(Position(0, 0)).has_value());

}

TEST(BoardTest, AdjacentCountOfOccupiedNeighbours){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 0), Dot(PlayerId::SECOND)).has_value());
    ASSERT_TRUE(board.make_move(Position(0, 1), Dot(PlayerId::FIRST)).has_value());

    EXPECT_FALSE(board.get_adjacent_dot_count(Position(0, 0)).has_value());
    EXPECT_FALSE(board.get_adjacent_dot_count(Position(1, 0)).has_value());
    EXPECT_FALSE(board.get_adjacent_dot_count(Position(0, 1)).has_value());

}

TEST(BoardTest, AdjacentCountConstBoard){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    const Board& const_board = board;

    EXPECT_EQ(const_board.get_adjacent_dot_count(Position(1, 1)).value(), 1);

    EXPECT_FALSE(const_board.get_adjacent_dot_count(Position(0, 0)).has_value());
    EXPECT_FALSE(const_board.get_adjacent_dot_count(Position(5, 5)).has_value());

}

TEST(BoardTest, PossibleMovesOfEmptyBoard){

    Board board;

    EXPECT_EQ(board.get_possible_moves().get_length(), 0);

}

TEST(BoardTest, PossibleMovesAfterOneMove){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    ArraySequence<Position> moves = board.get_possible_moves();

    EXPECT_EQ(moves.get_length(), 8);

    for (size_t i = 0; i < moves.get_length(); ++i){

        EXPECT_TRUE(board.is_free(moves[i]));
        EXPECT_EQ(board.get_adjacent_dot_count(moves[i]).value_or(0), 1);

    }

}

TEST(BoardTest, PossibleMovesAfterTwoAdjacentMoves){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 0), Dot(PlayerId::SECOND)).has_value());

    ArraySequence<Position> moves = board.get_possible_moves();

    EXPECT_EQ(moves.get_length(), 10);

    for (size_t i = 0; i < moves.get_length(); ++i){

        EXPECT_TRUE(board.is_free(moves[i]));

    }

}

TEST(BoardTest, PossibleMovesAfterTwoDistantMoves){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(Position(100, 100), Dot(PlayerId::SECOND)).has_value());

    EXPECT_EQ(board.get_possible_moves().get_length(), 16);

}

TEST(BoardTest, PossibleMovesWithoutDuplicates){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 0), Dot(PlayerId::SECOND)).has_value());

    ArraySequence<Position> moves = board.get_possible_moves();

    for (size_t i = 0; i < moves.get_length(); ++i){

        for (size_t j = i + 1; j < moves.get_length(); ++j){

            EXPECT_FALSE(moves[i] == moves[j]);

        }

    }

}

TEST(BoardTest, PossibleMovesAfterInvalidMove){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    auto res = board.make_move(Position(0, 0), Dot(PlayerId::SECOND));

    ASSERT_FALSE(res.has_value());
    EXPECT_EQ(res.error(), BoardError::POSITION_NOT_FREE);

    EXPECT_EQ(board.get_possible_moves().get_length(), 8);

}

TEST(BoardTest, PossibleMovesIndependence){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    ArraySequence<Position> moves = board.get_possible_moves();

    moves.append(Position(100, 100));
    moves.remove_at(0);

    EXPECT_EQ(board.get_possible_moves().get_length(), 8);
    EXPECT_FALSE(board.get_adjacent_dot_count(Position(100, 100)).has_value());

    ArraySequence<Position> original = board.get_possible_moves();

    for (size_t i = 0; i < original.get_length(); ++i){

        EXPECT_FALSE(original[i] == Position(100, 100));

    }

}

TEST(BoardTest, PossibleMovesContainsAllNeighbours){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    ArraySequence<Position> moves = board.get_possible_moves();

    int dirs[8][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};

    ASSERT_EQ(moves.get_length(), 8);

    for (const auto& dir : dirs){

        bool found = false;

        for (size_t i = 0; i < moves.get_length(); ++i){

            if (moves[i] == Position(dir[0], dir[1])){

                found = true;
                break;

            }

        }

        EXPECT_TRUE(found);

    }

}

TEST(BoardTest, HasDotOnEmptyBoard){

    Board board;

    EXPECT_FALSE(board.has_dot(Position(0, 0)));
    EXPECT_FALSE(board.has_dot(Position(1, 1)));
    EXPECT_FALSE(board.has_dot(Position(-1, -1)));

}

TEST(BoardTest, HasDotAfterMove){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    EXPECT_TRUE(board.has_dot(Position(0, 0)));

    EXPECT_FALSE(board.has_dot(Position(0, 1)));
    EXPECT_FALSE(board.has_dot(Position(1, 0)));
    EXPECT_FALSE(board.has_dot(Position(1, 1)));

}

TEST(BoardTest, HasDotsOfDifferentPlayers){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 1), Dot(PlayerId::SECOND)).has_value());

    EXPECT_TRUE(board.has_dot(Position(0, 0)));
    EXPECT_TRUE(board.has_dot(Position(1, 1)));

    EXPECT_FALSE(board.has_dot(Position(0, 1)));
    EXPECT_FALSE(board.has_dot(Position(1, 0)));

}

TEST(BoardTest, HasDotOnNegativePosition){

    Board board;

    ASSERT_TRUE(board.make_move(Position(-10, -20), Dot(PlayerId::FIRST)).has_value());

    EXPECT_TRUE(board.has_dot(Position(-10, -20)));
    EXPECT_FALSE(board.has_dot(Position(10, 20)));

}

TEST(BoardTest, HasDotAfterInvalidMove){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    auto res = board.make_move(Position(0, 0), Dot(PlayerId::SECOND));

    ASSERT_FALSE(res.has_value());

    EXPECT_TRUE(board.has_dot(Position(0, 0)));

}

TEST(BoardTest, HasDotConstBoard){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    const Board& const_board = board;

    EXPECT_TRUE(const_board.has_dot(Position(0, 0)));
    EXPECT_FALSE(const_board.has_dot(Position(1, 1)));

}

TEST(BoardTest, IsBlockedOnEmptyBoard){

    Board board;

    EXPECT_FALSE(board.is_blocked(Position(0, 0)));
    EXPECT_FALSE(board.is_blocked(Position(1, 1)));
    EXPECT_FALSE(board.is_blocked(Position(-1, -1)));

}

TEST(BoardTest, IsBlockedAfterMove){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    EXPECT_FALSE(board.is_blocked(Position(0, 0)));

    EXPECT_FALSE(board.is_blocked(Position(0, 1)));
    EXPECT_FALSE(board.is_blocked(Position(1, 0)));

}

TEST(BoardTest, IsBlockedAfterMultipleMoves){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 0), Dot(PlayerId::SECOND)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 1), Dot(PlayerId::FIRST)).has_value());

    EXPECT_FALSE(board.is_blocked(Position(0, 0)));
    EXPECT_FALSE(board.is_blocked(Position(1, 0)));
    EXPECT_FALSE(board.is_blocked(Position(1, 1)));

}

TEST(BoardTest, IsBlockedConstBoard){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Dot(PlayerId::FIRST)).has_value());

    const Board& const_board = board;

    EXPECT_FALSE(const_board.is_blocked(Position(0, 0)));
    EXPECT_FALSE(const_board.is_blocked(Position(1, 1)));

}