#include <gtest/gtest.h>

#include "Point.hpp"

TEST(PointTest, FirstPlayerPoint){

    Point point(PlayerId::FIRST);

    EXPECT_EQ(point.get_owner(), PlayerId::FIRST);

}

TEST(PointTest, SecondPlayerPoint){

    Point point(PlayerId::SECOND);

    EXPECT_EQ(point.get_owner(), PlayerId::SECOND);

}

TEST(PointTest, CopyConstructor){

    Point point(PlayerId::FIRST);
    Point copy(point);

    EXPECT_EQ(copy.get_owner(), point.get_owner());

}

TEST(PointTest, CopyAssignment){

    Point first(PlayerId::FIRST);
    Point second(PlayerId::SECOND);

    first = second;

    EXPECT_EQ(first.get_owner(), PlayerId::SECOND);
    EXPECT_EQ(second.get_owner(), PlayerId::SECOND);

}

TEST(PointTest, ConstPoint){

    const Point point(PlayerId::FIRST);

    EXPECT_EQ(point.get_owner(), PlayerId::FIRST);

}