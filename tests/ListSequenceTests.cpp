#include <gtest/gtest.h>
#include <memory>
#include <string>

#include "ListSequence.hpp"

TEST(ListSequenceTest, EmptySequence){

    ListSequence<int> seq;

    EXPECT_EQ(seq.get_length(), 0);

    EXPECT_THROW(seq.get_first(), empty_container);
    EXPECT_THROW(seq.get_last(), empty_container);
    EXPECT_THROW(seq.get(0), index_out_of_range);

}

TEST(ListSequenceTest, ConstructorFromItems){

    int items[] = {10, 20, 30};
    ListSequence<int> seq(items, 3);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq.get_first(), 10);
    EXPECT_EQ(seq.get_last(), 30);
    EXPECT_EQ(seq.get(1), 20);

    items[0] = 100;

    EXPECT_EQ(seq[0], 10);

}

TEST(ListSequenceTest, ConstructorFromLinkedList){

    int items[] = {10, 20, 30};

    LinkedList<int> list(items, 3);
    ListSequence<int> seq(list);

    list[0] = 100;

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ListSequenceTest, Append){

    ListSequence<int> seq;

    seq.append(10);
    seq.append(20);
    seq.append(30);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ListSequenceTest, Prepend){

    ListSequence<int> seq;

    seq.prepend(10);
    seq.prepend(20);
    seq.prepend(30);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 30);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 10);

}

TEST(ListSequenceTest, InsertAt){

    ListSequence<int> seq;

    seq.append(10);
    seq.append(30);

    seq.insert_at(20, 1);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ListSequenceTest, InsertAtBorders){

    ListSequence<int> seq;

    seq.insert_at(20, 0);
    seq.insert_at(10, 0);
    seq.insert_at(30, 2);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ListSequenceTest, GetAndSet){

    int items[] = {10, 20, 30};
    ListSequence<int> seq(items, 3);

    seq.set(0, 100);
    seq.set(1, 200);
    seq[2] = 300;

    EXPECT_EQ(seq.get(0), 100);
    EXPECT_EQ(seq.get(1), 200);
    EXPECT_EQ(seq.get(2), 300);

}

TEST(ListSequenceTest, GetReference){

    int items[] = {10, 20, 30};
    ListSequence<int> seq(items, 3);

    int& value = seq.get(1);
    value = 100;

    EXPECT_EQ(seq[1], 100);

}

TEST(ListSequenceTest, CopyConstructor){

    int items[] = {10, 20, 30};
    ListSequence<int> seq(items, 3);

    ListSequence<int> copy(seq);

    copy[0] = 100;
    copy.append(40);

    EXPECT_EQ(seq.get_length(), 3);
    EXPECT_EQ(copy.get_length(), 4);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(copy[0], 100);

}

TEST(ListSequenceTest, CopyAssignment){

    int items[] = {10, 20, 30};
    ListSequence<int> seq(items, 3);

    ListSequence<int> copy;

    copy.append(100);
    copy = seq;

    ASSERT_EQ(copy.get_length(), 3);

    copy[1] = 100;

    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(copy[1], 100);

}

TEST(ListSequenceTest, SelfAssignment){

    int items[] = {10, 20, 30};
    ListSequence<int> seq(items, 3);

    seq = seq;

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ListSequenceTest, GetSubSequence){

    int items[] = {10, 20, 30, 40, 50};
    ListSequence<int> seq(items, 5);

    std::unique_ptr<Sequence<int>> res(seq.get_sub_sequence(1, 3));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 3);

    EXPECT_EQ(res->get(0), 20);
    EXPECT_EQ(res->get(1), 30);
    EXPECT_EQ(res->get(2), 40);

}

TEST(ListSequenceTest, GetReverseSubSequence){

    int items[] = {10, 20, 30, 40, 50};
    ListSequence<int> seq(items, 5);

    std::unique_ptr<Sequence<int>> res(seq.get_sub_sequence(3, 1));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 3);

    EXPECT_EQ(res->get(0), 40);
    EXPECT_EQ(res->get(1), 30);
    EXPECT_EQ(res->get(2), 20);

}

TEST(ListSequenceTest, GetSingleElementSubSequence){

    int items[] = {10, 20, 30};
    ListSequence<int> seq(items, 3);

    std::unique_ptr<Sequence<int>> res(seq.get_sub_sequence(1, 1));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 1);
    EXPECT_EQ(res->get(0), 20);

}

TEST(ListSequenceTest, Concat){

    int items1[] = {10, 20};
    int items2[] = {30, 40};

    ListSequence<int> seq1(items1, 2);
    ListSequence<int> seq2(items2, 2);

    std::unique_ptr<Sequence<int>> res(seq1.concat(&seq2));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 4);

    EXPECT_EQ(res->get(0), 10);
    EXPECT_EQ(res->get(1), 20);
    EXPECT_EQ(res->get(2), 30);
    EXPECT_EQ(res->get(3), 40);

    EXPECT_EQ(seq1.get_length(), 2);
    EXPECT_EQ(seq2.get_length(), 2);

}

TEST(ListSequenceTest, ConcatWithEmpty){

    int items[] = {10, 20};
    ListSequence<int> seq(items, 2);
    ListSequence<int> empty;

    std::unique_ptr<Sequence<int>> res(seq.concat(&empty));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 2);

    EXPECT_EQ(res->get(0), 10);
    EXPECT_EQ(res->get(1), 20);

}

TEST(ListSequenceTest, OperatorPlus){

    int items1[] = {1, 2};
    int items2[] = {3, 4, 5};

    ListSequence<int> seq1(items1, 2);
    ListSequence<int> seq2(items2, 3);

    ListSequence<int> res = seq1 + seq2;

    ASSERT_EQ(res.get_length(), 5);

    for (int i = 0; i < 5; ++i){

        EXPECT_EQ(res[i], i + 1);

    }

}

TEST(ListSequenceTest, ConstSequence){

    int items[] = {10, 20, 30};
    const ListSequence<int> seq(items, 3);

    EXPECT_EQ(seq.get_length(), 3);
    EXPECT_EQ(seq.get_first(), 10);
    EXPECT_EQ(seq.get_last(), 30);
    EXPECT_EQ(seq.get(1), 20);
    EXPECT_EQ(seq[1], 20);

}

TEST(ListSequenceTest, ManyElements){

    ListSequence<int> seq;

    for (int i = 0; i < 100; ++i){

        seq.append(i);

    }

    ASSERT_EQ(seq.get_length(), 100);

    for (int i = 0; i < 100; ++i){

        EXPECT_EQ(seq[i], i);

    }

}

TEST(ListSequenceTest, StringElements){

    ListSequence<std::string> seq;

    seq.append("red");
    seq.append("blue");
    seq.prepend("green");

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], "green");
    EXPECT_EQ(seq[1], "red");
    EXPECT_EQ(seq[2], "blue");

}

TEST(ListSequenceTest, SequenceInterface){

    ListSequence<int> seq;
    Sequence<int>* ptr = &seq;

    ptr->append(10);
    ptr->append(20);
    ptr->prepend(5);

    ASSERT_EQ(ptr->get_length(), 3);

    EXPECT_EQ(ptr->get_first(), 5);
    EXPECT_EQ(ptr->get(1), 10);
    EXPECT_EQ(ptr->get_last(), 20);

}

TEST(ListSequenceTest, Exceptions){

    ListSequence<int> seq;

    seq.append(10);
    seq.append(20);

    EXPECT_THROW(seq.get(-1), index_out_of_range);
    EXPECT_THROW(seq.get(2), index_out_of_range);

    EXPECT_THROW(seq.set(-1, 10), index_out_of_range);
    EXPECT_THROW(seq.set(2, 10), index_out_of_range);

    EXPECT_THROW(seq.insert_at(10, -1), index_out_of_range);
    EXPECT_THROW(seq.insert_at(10, 3), index_out_of_range);

    EXPECT_THROW(seq.get_sub_sequence(-1, 1), index_out_of_range);
    EXPECT_THROW(seq.get_sub_sequence(0, 2), index_out_of_range);

    EXPECT_EQ(seq.get_length(), 2);

}