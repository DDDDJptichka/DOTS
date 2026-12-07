#include <gtest/gtest.h>

#include "Position.hpp"

TEST(PositionTests, DefaultConstructor){

    Position p;

    EXPECT_EQ(p.get_x(), 0);
    EXPECT_EQ(p.get_y(), 0);

}

TEST(PositionTests, ParameterizedConstructor){

    Position p(3, 5);

    EXPECT_EQ(p.get_x(), 3);
    EXPECT_EQ(p.get_y(), 5);

}

TEST(PositionTests, NegativeCoordinates){

    Position p(-3, -5);

    EXPECT_EQ(p.get_x(), -3);
    EXPECT_EQ(p.get_y(), -5);

}

TEST(PositionTests, CopyConstructor){

    Position p1(3, 5);
    Position p2(p1);

    EXPECT_EQ(p2.get_x(), 3);
    EXPECT_EQ(p2.get_y(), 5);

}

TEST(PositionTests, CopyAssignment){

    Position p1(3, 5);
    Position p2(1, 2);

    p2 = p1;

    EXPECT_EQ(p2.get_x(), 3);
    EXPECT_EQ(p2.get_y(), 5);

}

TEST(PositionTests, Equality){

    Position p1(3, 5);
    Position p2(3, 5);

    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 != p2);

}

TEST(PositionTests, Inequality){

    Position p1(3, 5);
    Position p2(3, 4);
    Position p3(2, 5);
    Position p4(5, 3);

    EXPECT_TRUE(p1 != p2);
    EXPECT_TRUE(p1 != p3);
    EXPECT_TRUE(p1 != p4);

    EXPECT_FALSE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
    EXPECT_FALSE(p1 == p4);

}

TEST(PositionTests, Addition){

    Position p1(3, 5);
    Position p2(2, -7);

    Position result = p1 + p2;

    EXPECT_EQ(result.get_x(), 5);
    EXPECT_EQ(result.get_y(), -2);

}

TEST(PositionTests, AdditionWithZero){

    Position p1(3, -5);
    Position p2(0, 0);

    EXPECT_EQ(p1 + p2, p1);

}

TEST(PositionTests, Subtraction){

    Position p1(3, 5);
    Position p2(7, -2);

    Position result = p1 - p2;

    EXPECT_EQ(result.get_x(), -4);
    EXPECT_EQ(result.get_y(), 7);

}

TEST(PositionTests, SubtractionFromItself){

    Position p(3, -5);

    EXPECT_EQ(p - p, Position(0, 0));

}

TEST(PositionTests, MultiplicationByPositiveScalar){

    Position p(3, -5);

    EXPECT_EQ(p * 2, Position(6, -10));

}

TEST(PositionTests, MultiplicationByNegativeScalar){

    Position p(3, -5);

    EXPECT_EQ(p * -2, Position(-6, 10));

}

TEST(PositionTests, MultiplicationByZero){

    Position p(3, -5);

    EXPECT_EQ(p * 0, Position(0, 0));

}

TEST(PositionTests, MultiplicationByOne){

    Position p(3, -5);

    EXPECT_EQ(p * 1, p);

}

TEST(PositionTests, ArithmeticDoesNotModifyOperands){

    Position p1(3, 5);
    Position p2(2, 4);

    Position sum = p1 + p2;
    Position difference = p1 - p2;
    Position product = p1 * 3;

    EXPECT_EQ(p1, Position(3, 5));
    EXPECT_EQ(p2, Position(2, 4));

}

TEST(PositionTests, ConstPosition){

    const Position p1(3, 5);
    const Position p2(2, 4);

    EXPECT_EQ(p1.get_x(), 3);
    EXPECT_EQ(p1.get_y(), 5);

    EXPECT_TRUE(p1 != p2);
    EXPECT_TRUE(p1 == Position(3, 5));

    EXPECT_EQ(p1 + p2, Position(5, 9));
    EXPECT_EQ(p1 - p2, Position(1, 1));
    EXPECT_EQ(p1 * 2, Position(6, 10));

}