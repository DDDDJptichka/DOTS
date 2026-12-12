#include <gtest/gtest.h>

#include "Dot.hpp"

TEST(DotTest, FirstPlayerDot){

    Dot dot(PlayerId::FIRST);

    EXPECT_EQ(dot.get_owner(), PlayerId::FIRST);

}

TEST(DotTest, SecondPlayerDot){

    Dot dot(PlayerId::SECOND);

    EXPECT_EQ(dot.get_owner(), PlayerId::SECOND);

}

TEST(DotTest, CopyConstructor){

    Dot dot(PlayerId::FIRST);
    Dot copy(dot);

    EXPECT_EQ(copy.get_owner(), dot.get_owner());

}

TEST(DotTest, CopyAssignment){

    Dot first(PlayerId::FIRST);
    Dot second(PlayerId::SECOND);

    first = second;

    EXPECT_EQ(first.get_owner(), PlayerId::SECOND);
    EXPECT_EQ(second.get_owner(), PlayerId::SECOND);

}

TEST(DotTest, ConstDot){

    const Dot dot(PlayerId::FIRST);

    EXPECT_EQ(dot.get_owner(), PlayerId::FIRST);

}