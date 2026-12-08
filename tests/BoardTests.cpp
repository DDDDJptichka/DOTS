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