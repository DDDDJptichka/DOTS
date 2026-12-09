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
    Point point(PlayerId::FIRST);

    ASSERT_TRUE(board.make_move(pos, point).has_value());

    EXPECT_FALSE(board.is_free(pos));

    auto cell = board.get_cell(pos);

    ASSERT_TRUE(cell.has_value());
    ASSERT_TRUE(cell->has_point());

    EXPECT_FALSE(cell->is_blocked());
    EXPECT_EQ(cell->get_point().value().get_owner(), PlayerId::FIRST);

}

TEST(BoardTest, MakeMoveSecondPlayer){

    Board board;

    Position pos(1, 1);
    Point point(PlayerId::SECOND);

    ASSERT_TRUE(board.make_move(pos, point).has_value());

    EXPECT_FALSE(board.is_free(pos));

    auto cell = board.get_cell(pos);

    ASSERT_TRUE(cell.has_value());
    ASSERT_TRUE(cell->has_point());

    EXPECT_FALSE(cell->is_blocked());
    EXPECT_EQ(cell->get_point().value().get_owner(), PlayerId::SECOND);

}

TEST(BoardTest, MakeMoveOccupiedPosition){

    Board board;

    Position pos(0, 0);

    ASSERT_TRUE(board.make_move(pos, Point(PlayerId::FIRST)).has_value());

    auto res = board.make_move(pos, Point(PlayerId::SECOND));

    ASSERT_FALSE(res.has_value());
    EXPECT_EQ(res.error(), BoardError::POSITION_NOT_FREE);

    auto cell = board.get_cell(pos);

    ASSERT_TRUE(cell.has_value());
    ASSERT_TRUE(cell->has_point());

    EXPECT_EQ(cell->get_point().value().get_owner(), PlayerId::FIRST);

}

TEST(BoardTest, RepeatedMove){

    Board board;

    Position pos(0, 0);
    Point point(PlayerId::FIRST);

    ASSERT_TRUE(board.make_move(pos, point).has_value());

    auto res = board.make_move(pos, point);

    ASSERT_FALSE(res.has_value());
    EXPECT_EQ(res.error(), BoardError::POSITION_NOT_FREE);

    EXPECT_FALSE(board.is_free(pos));

}

TEST(BoardTest, MultipleMoves){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Point(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 0), Point(PlayerId::SECOND)).has_value());
    ASSERT_TRUE(board.make_move(Position(1, 1), Point(PlayerId::FIRST)).has_value());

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

    ASSERT_TRUE(first->has_point());
    ASSERT_TRUE(second->has_point());
    ASSERT_TRUE(third->has_point());

    EXPECT_EQ(first->get_point().value().get_owner(), PlayerId::FIRST);
    EXPECT_EQ(second->get_point().value().get_owner(), PlayerId::SECOND);
    EXPECT_EQ(third->get_point().value().get_owner(), PlayerId::FIRST);

}

TEST(BoardTest, FreeNeighboursAfterMove){

    Board board;

    ASSERT_TRUE(board.make_move(Position(0, 0), Point(PlayerId::FIRST)).has_value());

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

    ASSERT_TRUE(board.make_move(pos, Point(PlayerId::FIRST)).has_value());

    EXPECT_FALSE(board.is_free(pos));
    EXPECT_TRUE(board.is_free(Position(100, 200)));

    auto cell = board.get_cell(pos);

    ASSERT_TRUE(cell.has_value());
    ASSERT_TRUE(cell->has_point());

    EXPECT_EQ(cell->get_point().value().get_owner(), PlayerId::FIRST);

}

TEST(BoardTest, MoveDistantPositions){

    Board board;

    Position first(10000000000LL, 10000000000LL);
    Position second(-10000000000LL, -10000000000LL);

    ASSERT_TRUE(board.make_move(first, Point(PlayerId::FIRST)).has_value());
    ASSERT_TRUE(board.make_move(second, Point(PlayerId::SECOND)).has_value());

    EXPECT_FALSE(board.is_free(first));
    EXPECT_FALSE(board.is_free(second));

    EXPECT_TRUE(board.is_free(Position(0, 0)));

    auto first_cell = board.get_cell(first);
    auto second_cell = board.get_cell(second);

    ASSERT_TRUE(first_cell.has_value());
    ASSERT_TRUE(second_cell.has_value());

    ASSERT_TRUE(first_cell->has_point());
    ASSERT_TRUE(second_cell->has_point());

    EXPECT_EQ(first_cell->get_point().value().get_owner(), PlayerId::FIRST);
    EXPECT_EQ(second_cell->get_point().value().get_owner(), PlayerId::SECOND);

}

TEST(BoardTest, GetCellIndependence){

    Board board;

    Position pos(0, 0);

    ASSERT_TRUE(board.make_move(pos, Point(PlayerId::FIRST)).has_value());

    auto cell = board.get_cell(pos);

    ASSERT_TRUE(cell.has_value());

    cell->remove_point();
    cell->block();

    auto original = board.get_cell(pos);

    ASSERT_TRUE(original.has_value());
    ASSERT_TRUE(original->has_point());

    EXPECT_FALSE(original->is_blocked());
    EXPECT_EQ(original->get_point().value().get_owner(), PlayerId::FIRST);

}

TEST(BoardTest, ConstBoardAfterMove){

    Board board;

    Position pos(0, 0);

    ASSERT_TRUE(board.make_move(pos, Point(PlayerId::FIRST)).has_value());

    const Board& const_board = board;

    EXPECT_FALSE(const_board.is_free(pos));
    EXPECT_TRUE(const_board.is_free(Position(1, 1)));

    auto cell = const_board.get_cell(pos);

    ASSERT_TRUE(cell.has_value());
    ASSERT_TRUE(cell->has_point());

    EXPECT_EQ(cell->get_point().value().get_owner(), PlayerId::FIRST);

}

TEST(BoardTest, ManyMoves){

    Board board;

    for (int i = 0; i < 1000; ++i){

        ASSERT_TRUE(board.make_move(Position(i, i), Point(PlayerId::FIRST)).has_value());

    }

    for (int i = 0; i < 1000; ++i){

        EXPECT_FALSE(board.is_free(Position(i, i)));

        auto cell = board.get_cell(Position(i, i));

        ASSERT_TRUE(cell.has_value());
        ASSERT_TRUE(cell->has_point());

        EXPECT_EQ(cell->get_point().value().get_owner(), PlayerId::FIRST);

    }

    EXPECT_TRUE(board.is_free(Position(1000, 1000)));

}