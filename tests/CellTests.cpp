#include <gtest/gtest.h>
#include <optional>

#include "Cell.hpp"

TEST(CellTest, DefaultConstructor){

    Cell cell;

    EXPECT_FALSE(cell.has_point());
    EXPECT_FALSE(cell.is_blocked());

    EXPECT_FALSE(cell.get_point().has_value());

}

TEST(CellTest, FirstPlayerPoint){

    Cell cell(Point(PlayerId::FIRST));

    ASSERT_TRUE(cell.has_point());
    EXPECT_FALSE(cell.is_blocked());

    EXPECT_EQ(cell.get_point()->get_owner(), PlayerId::FIRST);

}

TEST(CellTest, SecondPlayerPoint){

    Cell cell(Point(PlayerId::SECOND));

    ASSERT_TRUE(cell.has_point());
    EXPECT_FALSE(cell.is_blocked());

    EXPECT_EQ(cell.get_point()->get_owner(), PlayerId::SECOND);

}

TEST(CellTest, BlockedEmptyCell){

    Cell cell(std::nullopt, true);

    EXPECT_FALSE(cell.has_point());
    EXPECT_TRUE(cell.is_blocked());

}

TEST(CellTest, BlockedFirstPlayerPoint){

    Cell cell(Point(PlayerId::FIRST), true);

    ASSERT_TRUE(cell.has_point());
    EXPECT_TRUE(cell.is_blocked());

    EXPECT_EQ(cell.get_point()->get_owner(), PlayerId::FIRST);

}

TEST(CellTest, BlockedSecondPlayerPoint){

    Cell cell(Point(PlayerId::SECOND), true);

    ASSERT_TRUE(cell.has_point());
    EXPECT_TRUE(cell.is_blocked());

    EXPECT_EQ(cell.get_point()->get_owner(), PlayerId::SECOND);

}

TEST(CellTest, BlockEmptyCell){

    Cell cell;

    cell.block();

    EXPECT_TRUE(cell.is_blocked());
    EXPECT_FALSE(cell.has_point());

}

TEST(CellTest, BlockOccupiedCell){

    Cell cell(Point(PlayerId::FIRST));

    cell.block();

    EXPECT_TRUE(cell.is_blocked());
    ASSERT_TRUE(cell.has_point());

    EXPECT_EQ(cell.get_point()->get_owner(), PlayerId::FIRST);

}

TEST(CellTest, UnblockEmptyCell){

    Cell cell(std::nullopt, true);

    cell.unblock();

    EXPECT_FALSE(cell.is_blocked());
    EXPECT_FALSE(cell.has_point());

}

TEST(CellTest, UnblockOccupiedCell){

    Cell cell(Point(PlayerId::SECOND), true);

    cell.unblock();

    EXPECT_FALSE(cell.is_blocked());
    ASSERT_TRUE(cell.has_point());

    EXPECT_EQ(cell.get_point()->get_owner(), PlayerId::SECOND);

}

TEST(CellTest, RepeatedBlock){

    Cell cell;

    cell.block();
    cell.block();

    EXPECT_TRUE(cell.is_blocked());

}

TEST(CellTest, RepeatedUnblock){

    Cell cell(std::nullopt, true);

    cell.unblock();
    cell.unblock();

    EXPECT_FALSE(cell.is_blocked());

}

TEST(CellTest, SetPoint){

    Cell cell;

    cell.set_point(Point(PlayerId::FIRST));

    ASSERT_TRUE(cell.has_point());
    EXPECT_FALSE(cell.is_blocked());

    EXPECT_EQ(cell.get_point()->get_owner(), PlayerId::FIRST);

}

TEST(CellTest, SetPointInBlockedCell){

    Cell cell(std::nullopt, true);

    cell.set_point(Point(PlayerId::FIRST));

    ASSERT_TRUE(cell.has_point());
    EXPECT_TRUE(cell.is_blocked());

    EXPECT_EQ(cell.get_point()->get_owner(), PlayerId::FIRST);

}

TEST(CellTest, ReplacePoint){

    Cell cell(Point(PlayerId::FIRST));

    cell.set_point(Point(PlayerId::SECOND));

    ASSERT_TRUE(cell.has_point());

    EXPECT_EQ(cell.get_point()->get_owner(), PlayerId::SECOND);

}

TEST(CellTest, RemovePoint){

    Cell cell(Point(PlayerId::FIRST));

    cell.remove_point();

    EXPECT_FALSE(cell.has_point());
    EXPECT_FALSE(cell.is_blocked());

    EXPECT_FALSE(cell.get_point().has_value());

}

TEST(CellTest, RemovePointFromBlockedCell){

    Cell cell(Point(PlayerId::FIRST), true);

    cell.remove_point();

    EXPECT_FALSE(cell.has_point());
    EXPECT_TRUE(cell.is_blocked());

}

TEST(CellTest, RemovePointFromEmptyCell){

    Cell cell;

    cell.remove_point();

    EXPECT_FALSE(cell.has_point());
    EXPECT_FALSE(cell.is_blocked());

}

TEST(CellTest, CopyConstructor){

    Cell cell(Point(PlayerId::FIRST), true);
    Cell copy(cell);

    ASSERT_TRUE(copy.has_point());
    EXPECT_TRUE(copy.is_blocked());

    EXPECT_EQ(copy.get_point()->get_owner(), PlayerId::FIRST);

    copy.remove_point();
    copy.unblock();

    EXPECT_TRUE(cell.has_point());
    EXPECT_TRUE(cell.is_blocked());

    EXPECT_FALSE(copy.has_point());
    EXPECT_FALSE(copy.is_blocked());

}

TEST(CellTest, CopyAssignment){

    Cell cell(Point(PlayerId::FIRST), true);
    Cell copy(Point(PlayerId::SECOND));

    copy = cell;

    ASSERT_TRUE(copy.has_point());
    EXPECT_TRUE(copy.is_blocked());

    EXPECT_EQ(copy.get_point()->get_owner(), PlayerId::FIRST);

    copy.remove_point();
    copy.unblock();

    EXPECT_TRUE(cell.has_point());
    EXPECT_TRUE(cell.is_blocked());

    EXPECT_FALSE(copy.has_point());
    EXPECT_FALSE(copy.is_blocked());

}

TEST(CellTest, ConstCell){

    const Cell cell(Point(PlayerId::FIRST), true);

    ASSERT_TRUE(cell.has_point());
    EXPECT_TRUE(cell.is_blocked());

    EXPECT_EQ(cell.get_point()->get_owner(), PlayerId::FIRST);

}

TEST(CellTest, StateChanges){

    Cell cell;

    cell.set_point(Point(PlayerId::FIRST));

    EXPECT_TRUE(cell.has_point());
    EXPECT_FALSE(cell.is_blocked());

    cell.block();

    EXPECT_TRUE(cell.has_point());
    EXPECT_TRUE(cell.is_blocked());

    cell.remove_point();

    EXPECT_FALSE(cell.has_point());
    EXPECT_TRUE(cell.is_blocked());

    cell.unblock();

    EXPECT_FALSE(cell.has_point());
    EXPECT_FALSE(cell.is_blocked());

}