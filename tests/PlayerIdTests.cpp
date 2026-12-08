#include <gtest/gtest.h>

#include "PlayerId.hpp"

TEST(PlayerIdTest, FirstToSecond){

    PlayerId player = PlayerId::FIRST;

    EXPECT_EQ(!player, PlayerId::SECOND);

}

TEST(PlayerIdTest, SecondToFirst){

    PlayerId player = PlayerId::SECOND;

    EXPECT_EQ(!player, PlayerId::FIRST);

}

TEST(PlayerIdTest, DoubleNegation){

    PlayerId first = PlayerId::FIRST;
    PlayerId second = PlayerId::SECOND;

    EXPECT_EQ(!(!first), first);
    EXPECT_EQ(!(!second), second);

}

TEST(PlayerIdTest, ChangePlayer){

    PlayerId player = PlayerId::FIRST;

    for (int i = 0; i < 100; ++i){

        player = !player;

    }

    EXPECT_EQ(player, PlayerId::FIRST);

    player = !player;

    EXPECT_EQ(player, PlayerId::SECOND);

}