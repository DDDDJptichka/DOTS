#include <gtest/gtest.h>
#include <optional>

#include "Cell.hpp"

TEST(CellTest, DefaultConstructor){

    Cell cell;

    EXPECT_FALSE(cell.has_dot());
    EXPECT_FALSE(cell.is_blocked());

    EXPECT_FALSE(cell.get_dot().has_value());

}

TEST(CellTest, FirstPlayerDot){

    Cell cell(Dot(PlayerId::FIRST));

    ASSERT_TRUE(cell.has_dot());
    EXPECT_FALSE(cell.is_blocked());

    EXPECT_EQ(cell.get_dot()->get_owner(), PlayerId::FIRST);

}

TEST(CellTest, SecondPlayerDot){

    Cell cell(Dot(PlayerId::SECOND));

    ASSERT_TRUE(cell.has_dot());
    EXPECT_FALSE(cell.is_blocked());

    EXPECT_EQ(cell.get_dot()->get_owner(), PlayerId::SECOND);

}

TEST(CellTest, BlockedEmptyCell){

    Cell cell(std::nullopt, true);

    EXPECT_FALSE(cell.has_dot());
    EXPECT_TRUE(cell.is_blocked());

}

TEST(CellTest, BlockedFirstPlayerDot){

    Cell cell(Dot(PlayerId::FIRST), true);

    ASSERT_TRUE(cell.has_dot());
    EXPECT_TRUE(cell.is_blocked());

    EXPECT_EQ(cell.get_dot()->get_owner(), PlayerId::FIRST);

}

TEST(CellTest, BlockedSecondPlayerDot){

    Cell cell(Dot(PlayerId::SECOND), true);

    ASSERT_TRUE(cell.has_dot());
    EXPECT_TRUE(cell.is_blocked());

    EXPECT_EQ(cell.get_dot()->get_owner(), PlayerId::SECOND);

}

TEST(CellTest, BlockEmptyCell){

    Cell cell;

    cell.block();

    EXPECT_TRUE(cell.is_blocked());
    EXPECT_FALSE(cell.has_dot());

}

TEST(CellTest, BlockOccupiedCell){

    Cell cell(Dot(PlayerId::FIRST));

    cell.block();

    EXPECT_TRUE(cell.is_blocked());
    ASSERT_TRUE(cell.has_dot());

    EXPECT_EQ(cell.get_dot()->get_owner(), PlayerId::FIRST);

}

TEST(CellTest, UnblockEmptyCell){

    Cell cell(std::nullopt, true);

    cell.unblock();

    EXPECT_FALSE(cell.is_blocked());
    EXPECT_FALSE(cell.has_dot());

}

TEST(CellTest, UnblockOccupiedCell){

    Cell cell(Dot(PlayerId::SECOND), true);

    cell.unblock();

    EXPECT_FALSE(cell.is_blocked());
    ASSERT_TRUE(cell.has_dot());

    EXPECT_EQ(cell.get_dot()->get_owner(), PlayerId::SECOND);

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

TEST(CellTest, SetDot){

    Cell cell;

    cell.set_dot(Dot(PlayerId::FIRST));

    ASSERT_TRUE(cell.has_dot());
    EXPECT_FALSE(cell.is_blocked());

    EXPECT_EQ(cell.get_dot()->get_owner(), PlayerId::FIRST);

}

TEST(CellTest, SetDotInBlockedCell){

    Cell cell(std::nullopt, true);

    cell.set_dot(Dot(PlayerId::FIRST));

    ASSERT_TRUE(cell.has_dot());
    EXPECT_TRUE(cell.is_blocked());

    EXPECT_EQ(cell.get_dot()->get_owner(), PlayerId::FIRST);

}

TEST(CellTest, ReplaceDot){

    Cell cell(Dot(PlayerId::FIRST));

    cell.set_dot(Dot(PlayerId::SECOND));

    ASSERT_TRUE(cell.has_dot());

    EXPECT_EQ(cell.get_dot()->get_owner(), PlayerId::SECOND);

}

TEST(CellTest, RemoveDot){

    Cell cell(Dot(PlayerId::FIRST));

    cell.remove_dot();

    EXPECT_FALSE(cell.has_dot());
    EXPECT_FALSE(cell.is_blocked());

    EXPECT_FALSE(cell.get_dot().has_value());

}

TEST(CellTest, RemoveDotFromBlockedCell){

    Cell cell(Dot(PlayerId::FIRST), true);

    cell.remove_dot();

    EXPECT_FALSE(cell.has_dot());
    EXPECT_TRUE(cell.is_blocked());

}

TEST(CellTest, RemoveDotFromEmptyCell){

    Cell cell;

    cell.remove_dot();

    EXPECT_FALSE(cell.has_dot());
    EXPECT_FALSE(cell.is_blocked());

}

TEST(CellTest, CopyConstructor){

    Cell cell(Dot(PlayerId::FIRST), true);
    Cell copy(cell);

    ASSERT_TRUE(copy.has_dot());
    EXPECT_TRUE(copy.is_blocked());

    EXPECT_EQ(copy.get_dot()->get_owner(), PlayerId::FIRST);

    copy.remove_dot();
    copy.unblock();

    EXPECT_TRUE(cell.has_dot());
    EXPECT_TRUE(cell.is_blocked());

    EXPECT_FALSE(copy.has_dot());
    EXPECT_FALSE(copy.is_blocked());

}

TEST(CellTest, CopyAssignment){

    Cell cell(Dot(PlayerId::FIRST), true);
    Cell copy(Dot(PlayerId::SECOND));

    copy = cell;

    ASSERT_TRUE(copy.has_dot());
    EXPECT_TRUE(copy.is_blocked());

    EXPECT_EQ(copy.get_dot()->get_owner(), PlayerId::FIRST);

    copy.remove_dot();
    copy.unblock();

    EXPECT_TRUE(cell.has_dot());
    EXPECT_TRUE(cell.is_blocked());

    EXPECT_FALSE(copy.has_dot());
    EXPECT_FALSE(copy.is_blocked());

}

TEST(CellTest, ConstCell){

    const Cell cell(Dot(PlayerId::FIRST), true);

    ASSERT_TRUE(cell.has_dot());
    EXPECT_TRUE(cell.is_blocked());

    EXPECT_EQ(cell.get_dot()->get_owner(), PlayerId::FIRST);

}

TEST(CellTest, StateChanges){

    Cell cell;

    cell.set_dot(Dot(PlayerId::FIRST));

    EXPECT_TRUE(cell.has_dot());
    EXPECT_FALSE(cell.is_blocked());

    cell.block();

    EXPECT_TRUE(cell.has_dot());
    EXPECT_TRUE(cell.is_blocked());

    cell.remove_dot();

    EXPECT_FALSE(cell.has_dot());
    EXPECT_TRUE(cell.is_blocked());

    cell.unblock();

    EXPECT_FALSE(cell.has_dot());
    EXPECT_FALSE(cell.is_blocked());

}