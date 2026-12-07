#include <gtest/gtest.h>
#include <memory>
#include <string>

#include "ArraySequence.hpp"

TEST(ArraySequenceTest, EmptySequence){

    ArraySequence<int> seq;

    EXPECT_EQ(seq.get_length(), 0);
    EXPECT_EQ(seq.get_capacity(), 0);

    EXPECT_THROW(seq.get_first(), empty_container);
    EXPECT_THROW(seq.get_last(), empty_container);
    EXPECT_THROW(seq.get(0), index_out_of_range);

}

TEST(ArraySequenceTest, Constructor){

    ArraySequence<int> seq(5);

    ASSERT_EQ(seq.get_length(), 5);
    EXPECT_EQ(seq.get_capacity(), 5);

    for (int i = 0; i < 5; ++i){

        EXPECT_EQ(seq[i], 0);

    }

}

TEST(ArraySequenceTest, ConstructorFromItems){

    int items[] = {10, 20, 30};
    ArraySequence<int> seq(items, 3);

    ASSERT_EQ(seq.get_length(), 3);
    EXPECT_EQ(seq.get_capacity(), 3);

    EXPECT_EQ(seq.get_first(), 10);
    EXPECT_EQ(seq.get_last(), 30);
    EXPECT_EQ(seq.get(1), 20);

    items[0] = 100;

    EXPECT_EQ(seq[0], 10);

}

TEST(ArraySequenceTest, ConstructorFromDynamicArray){

    int items[] = {10, 20, 30};

    DynamicArray<int> arr(items, 3);
    ArraySequence<int> seq(arr);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

    arr[0] = 100;

    EXPECT_EQ(seq[0], 10);

}

TEST(ArraySequenceTest, Append){

    ArraySequence<int> seq;

    seq.append(10);
    seq.append(20);
    seq.append(30);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ArraySequenceTest, Prepend){

    ArraySequence<int> seq;

    seq.prepend(10);
    seq.prepend(20);
    seq.prepend(30);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 30);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 10);

}

TEST(ArraySequenceTest, InsertAt){

    ArraySequence<int> seq;

    seq.append(10);
    seq.append(30);

    seq.insert_at(20, 1);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ArraySequenceTest, InsertAtBorders){

    ArraySequence<int> seq;

    seq.insert_at(20, 0);
    seq.insert_at(10, 0);
    seq.insert_at(30, 2);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ArraySequenceTest, CapacityIncrease){

    ArraySequence<int> seq;

    EXPECT_EQ(seq.get_capacity(), 0);

    seq.append(10);

    EXPECT_EQ(seq.get_capacity(), 1);

    seq.append(20);

    EXPECT_EQ(seq.get_capacity(), 2);

    seq.append(30);

    EXPECT_EQ(seq.get_capacity(), 4);

    seq.append(40);

    EXPECT_EQ(seq.get_capacity(), 4);

    seq.append(50);

    EXPECT_EQ(seq.get_capacity(), 8);
    EXPECT_EQ(seq.get_length(), 5);

}

TEST(ArraySequenceTest, GetAndSet){

    ArraySequence<int> seq(3);

    seq.set(0, 10);
    seq.set(1, 20);
    seq[2] = 30;

    EXPECT_EQ(seq.get(0), 10);
    EXPECT_EQ(seq.get(1), 20);
    EXPECT_EQ(seq.get(2), 30);

}

TEST(ArraySequenceTest, GetReference){

    ArraySequence<int> seq(3);

    seq.set(0, 10);

    int& value = seq.get(0);
    value = 100;

    EXPECT_EQ(seq[0], 100);

}

TEST(ArraySequenceTest, RemoveAt){

    int items[] = {10, 20, 30, 40};
    ArraySequence<int> seq(items, 4);

    seq.remove_at(1);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 30);
    EXPECT_EQ(seq[2], 40);

}

TEST(ArraySequenceTest, RemoveAtBorders){

    int items[] = {10, 20, 30};
    ArraySequence<int> seq(items, 3);

    seq.remove_at(0);

    ASSERT_EQ(seq.get_length(), 2);

    EXPECT_EQ(seq[0], 20);
    EXPECT_EQ(seq[1], 30);

    seq.remove_at(1);

    ASSERT_EQ(seq.get_length(), 1);
    EXPECT_EQ(seq[0], 20);

}

TEST(ArraySequenceTest, RemoveAllElements){

    int items[] = {10, 20, 30};
    ArraySequence<int> seq(items, 3);

    seq.remove_at(0);
    seq.remove_at(0);
    seq.remove_at(0);

    EXPECT_EQ(seq.get_length(), 0);

    EXPECT_THROW(seq.get_first(), empty_container);
    EXPECT_THROW(seq.get_last(), empty_container);

    seq.append(100);

    ASSERT_EQ(seq.get_length(), 1);
    EXPECT_EQ(seq[0], 100);

}

TEST(ArraySequenceTest, CopyConstructor){

    int items[] = {10, 20, 30};
    ArraySequence<int> seq(items, 3);

    ArraySequence<int> copy(seq);

    copy[0] = 100;
    copy.append(40);

    EXPECT_EQ(seq.get_length(), 3);
    EXPECT_EQ(copy.get_length(), 4);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(copy[0], 100);

}

TEST(ArraySequenceTest, CopyAssignment){

    int items[] = {10, 20, 30};
    ArraySequence<int> seq(items, 3);

    ArraySequence<int> copy;

    copy.append(100);
    copy = seq;

    ASSERT_EQ(copy.get_length(), 3);

    copy[1] = 100;

    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(copy[1], 100);

}

TEST(ArraySequenceTest, SelfAssignment){

    int items[] = {10, 20, 30};
    ArraySequence<int> seq(items, 3);

    seq = seq;

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ArraySequenceTest, GetSubSequence){

    int items[] = {10, 20, 30, 40, 50};
    ArraySequence<int> seq(items, 5);

    std::unique_ptr<Sequence<int>> res(seq.get_sub_sequence(1, 3));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 3);

    EXPECT_EQ(res->get(0), 20);
    EXPECT_EQ(res->get(1), 30);
    EXPECT_EQ(res->get(2), 40);

}

TEST(ArraySequenceTest, GetReverseSubSequence){

    int items[] = {10, 20, 30, 40, 50};
    ArraySequence<int> seq(items, 5);

    std::unique_ptr<Sequence<int>> res(seq.get_sub_sequence(3, 1));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 3);

    EXPECT_EQ(res->get(0), 40);
    EXPECT_EQ(res->get(1), 30);
    EXPECT_EQ(res->get(2), 20);

}

TEST(ArraySequenceTest, GetSingleElementSubSequence){

    int items[] = {10, 20, 30};
    ArraySequence<int> seq(items, 3);

    std::unique_ptr<Sequence<int>> res(seq.get_sub_sequence(1, 1));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 1);
    EXPECT_EQ(res->get(0), 20);

}

TEST(ArraySequenceTest, Concat){

    int items1[] = {10, 20};
    int items2[] = {30, 40};

    ArraySequence<int> seq1(items1, 2);
    ArraySequence<int> seq2(items2, 2);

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

TEST(ArraySequenceTest, ConcatWithEmpty){

    int items[] = {10, 20};
    ArraySequence<int> seq(items, 2);
    ArraySequence<int> empty;

    std::unique_ptr<Sequence<int>> res(seq.concat(&empty));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 2);

    EXPECT_EQ(res->get(0), 10);
    EXPECT_EQ(res->get(1), 20);

}

TEST(ArraySequenceTest, OperatorPlus){

    int items1[] = {1, 2};
    int items2[] = {3, 4, 5};

    ArraySequence<int> seq1(items1, 2);
    ArraySequence<int> seq2(items2, 3);

    ArraySequence<int> res = seq1 + seq2;

    ASSERT_EQ(res.get_length(), 5);

    for (int i = 0; i < 5; ++i){

        EXPECT_EQ(res[i], i + 1);

    }

}

TEST(ArraySequenceTest, ConstSequence){

    int items[] = {10, 20, 30};
    const ArraySequence<int> seq(items, 3);

    EXPECT_EQ(seq.get_length(), 3);
    EXPECT_EQ(seq.get_first(), 10);
    EXPECT_EQ(seq.get_last(), 30);
    EXPECT_EQ(seq.get(1), 20);
    EXPECT_EQ(seq[1], 20);

}

TEST(ArraySequenceTest, ManyElements){

    ArraySequence<int> seq;

    for (int i = 0; i < 1000; ++i){

        seq.append(i);

    }

    ASSERT_EQ(seq.get_length(), 1000);

    EXPECT_GE(seq.get_capacity(), seq.get_length());

    for (int i = 0; i < 1000; ++i){

        EXPECT_EQ(seq[i], i);

    }

}

TEST(ArraySequenceTest, StringElements){

    ArraySequence<std::string> seq;

    seq.append("red");
    seq.append("blue");
    seq.prepend("green");

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], "green");
    EXPECT_EQ(seq[1], "red");
    EXPECT_EQ(seq[2], "blue");

}

TEST(ArraySequenceTest, NestedSequences){

    ArraySequence<ArraySequence<int>> seq;
    ArraySequence<int> inner;

    inner.append(10);
    inner.append(20);

    seq.append(inner);

    inner[0] = 100;

    seq[0].append(30);

    ASSERT_EQ(seq.get_length(), 1);
    ASSERT_EQ(seq[0].get_length(), 3);

    EXPECT_EQ(seq[0][0], 10);
    EXPECT_EQ(seq[0][1], 20);
    EXPECT_EQ(seq[0][2], 30);

    EXPECT_EQ(inner.get_length(), 2);
    EXPECT_EQ(inner[0], 100);

}

TEST(ArraySequenceTest, SequenceInterface){

    ArraySequence<int> seq;
    Sequence<int>* ptr = &seq;

    ptr->append(10);
    ptr->append(20);
    ptr->prepend(5);

    ASSERT_EQ(ptr->get_length(), 3);

    EXPECT_EQ(ptr->get_first(), 5);
    EXPECT_EQ(ptr->get(1), 10);
    EXPECT_EQ(ptr->get_last(), 20);

}

TEST(ArraySequenceTest, Exceptions){

    ArraySequence<int> seq(3);

    EXPECT_THROW(seq.get(-1), index_out_of_range);
    EXPECT_THROW(seq.get(3), index_out_of_range);

    EXPECT_THROW(seq.set(-1, 10), index_out_of_range);
    EXPECT_THROW(seq.set(3, 10), index_out_of_range);

    EXPECT_THROW(seq.insert_at(10, -1), index_out_of_range);
    EXPECT_THROW(seq.insert_at(10, 4), index_out_of_range);

    EXPECT_THROW(seq.remove_at(-1), index_out_of_range);
    EXPECT_THROW(seq.remove_at(3), index_out_of_range);

    EXPECT_THROW(seq.get_sub_sequence(-1, 2), index_out_of_range);
    EXPECT_THROW(seq.get_sub_sequence(0, 3), index_out_of_range);

    EXPECT_EQ(seq.get_length(), 3);

}