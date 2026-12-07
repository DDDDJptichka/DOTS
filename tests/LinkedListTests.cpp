#include <gtest/gtest.h>
#include <memory>
#include <string>

#include "LinkedList.hpp"

TEST(LinkedListTest, EmptyList){

    LinkedList<int> list;

    EXPECT_EQ(list.get_length(), 0);

    EXPECT_THROW(list.get_first(), empty_container);
    EXPECT_THROW(list.get_last(), empty_container);
    EXPECT_THROW(list.get(0), index_out_of_range);

}

TEST(LinkedListTest, ConstructorFromItems){

    int items[] = {10, 20, 30};
    LinkedList<int> list(items, 3);

    ASSERT_EQ(list.get_length(), 3);

    EXPECT_EQ(list.get_first(), 10);
    EXPECT_EQ(list.get_last(), 30);
    EXPECT_EQ(list.get(1), 20);

    items[0] = 100;

    EXPECT_EQ(list.get_first(), 10);

}

TEST(LinkedListTest, Append){

    LinkedList<int> list;

    list.append(10);
    list.append(20);
    list.append(30);

    ASSERT_EQ(list.get_length(), 3);

    EXPECT_EQ(list.get(0), 10);
    EXPECT_EQ(list.get(1), 20);
    EXPECT_EQ(list.get(2), 30);

    EXPECT_EQ(list.get_first(), 10);
    EXPECT_EQ(list.get_last(), 30);

}

TEST(LinkedListTest, Prepend){

    LinkedList<int> list;

    list.prepend(10);
    list.prepend(20);
    list.prepend(30);

    ASSERT_EQ(list.get_length(), 3);

    EXPECT_EQ(list.get(0), 30);
    EXPECT_EQ(list.get(1), 20);
    EXPECT_EQ(list.get(2), 10);

    EXPECT_EQ(list.get_first(), 30);
    EXPECT_EQ(list.get_last(), 10);

}

TEST(LinkedListTest, InsertAt){

    LinkedList<int> list;

    list.append(10);
    list.append(30);

    list.insert_at(20, 1);

    ASSERT_EQ(list.get_length(), 3);

    EXPECT_EQ(list[0], 10);
    EXPECT_EQ(list[1], 20);
    EXPECT_EQ(list[2], 30);

}

TEST(LinkedListTest, InsertAtBorders){

    LinkedList<int> list;

    list.insert_at(20, 0);
    list.insert_at(10, 0);
    list.insert_at(30, 2);

    ASSERT_EQ(list.get_length(), 3);

    EXPECT_EQ(list[0], 10);
    EXPECT_EQ(list[1], 20);
    EXPECT_EQ(list[2], 30);

}

TEST(LinkedListTest, GetAndSet){

    int items[] = {10, 20, 30};
    LinkedList<int> list(items, 3);

    list.set(0, 100);
    list.set(1, 200);
    list[2] = 300;

    EXPECT_EQ(list.get(0), 100);
    EXPECT_EQ(list.get(1), 200);
    EXPECT_EQ(list.get(2), 300);

}

TEST(LinkedListTest, GetReference){

    int items[] = {10, 20, 30};
    LinkedList<int> list(items, 3);

    int& value = list.get(1);
    value = 100;

    EXPECT_EQ(list[1], 100);

}

TEST(LinkedListTest, CopyConstructor){

    int items[] = {10, 20, 30};
    LinkedList<int> list(items, 3);

    LinkedList<int> copy(list);

    copy[0] = 100;
    copy.append(40);

    EXPECT_EQ(list.get_length(), 3);
    EXPECT_EQ(copy.get_length(), 4);

    EXPECT_EQ(list[0], 10);
    EXPECT_EQ(copy[0], 100);

}

TEST(LinkedListTest, CopyAssignment){

    int items[] = {10, 20, 30};
    LinkedList<int> list(items, 3);

    LinkedList<int> copy;

    copy.append(100);
    copy = list;

    ASSERT_EQ(copy.get_length(), 3);

    copy[1] = 100;

    EXPECT_EQ(list[1], 20);
    EXPECT_EQ(copy[1], 100);

}

TEST(LinkedListTest, SelfAssignment){

    int items[] = {10, 20, 30};
    LinkedList<int> list(items, 3);

    list = list;

    ASSERT_EQ(list.get_length(), 3);

    EXPECT_EQ(list[0], 10);
    EXPECT_EQ(list[1], 20);
    EXPECT_EQ(list[2], 30);

}

TEST(LinkedListTest, GetSubList){

    int items[] = {10, 20, 30, 40, 50};
    LinkedList<int> list(items, 5);

    std::unique_ptr<LinkedList<int>> res(list.get_sub_list(1, 3));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 3);

    EXPECT_EQ(res->get(0), 20);
    EXPECT_EQ(res->get(1), 30);
    EXPECT_EQ(res->get(2), 40);

}

TEST(LinkedListTest, GetReverseSubList){

    int items[] = {10, 20, 30, 40, 50};
    LinkedList<int> list(items, 5);

    std::unique_ptr<LinkedList<int>> res(list.get_sub_list(3, 1));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 3);

    EXPECT_EQ(res->get(0), 40);
    EXPECT_EQ(res->get(1), 30);
    EXPECT_EQ(res->get(2), 20);

}

TEST(LinkedListTest, GetSingleElementSubList){

    int items[] = {10, 20, 30};
    LinkedList<int> list(items, 3);

    std::unique_ptr<LinkedList<int>> res(list.get_sub_list(1, 1));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 1);
    EXPECT_EQ(res->get(0), 20);

}

TEST(LinkedListTest, Concat){

    int items1[] = {10, 20};
    int items2[] = {30, 40};

    LinkedList<int> list1(items1, 2);
    LinkedList<int> list2(items2, 2);

    std::unique_ptr<LinkedList<int>> res(list1.concat(&list2));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 4);

    EXPECT_EQ(res->get(0), 10);
    EXPECT_EQ(res->get(1), 20);
    EXPECT_EQ(res->get(2), 30);
    EXPECT_EQ(res->get(3), 40);

    EXPECT_EQ(list1.get_length(), 2);
    EXPECT_EQ(list2.get_length(), 2);

}

TEST(LinkedListTest, ConcatWithEmpty){

    int items[] = {10, 20};
    LinkedList<int> list(items, 2);
    LinkedList<int> empty;

    std::unique_ptr<LinkedList<int>> res(list.concat(&empty));

    ASSERT_NE(res, nullptr);
    ASSERT_EQ(res->get_length(), 2);

    EXPECT_EQ(res->get(0), 10);
    EXPECT_EQ(res->get(1), 20);

}

TEST(LinkedListTest, OperatorPlus){

    int items1[] = {1, 2};
    int items2[] = {3, 4, 5};

    LinkedList<int> list1(items1, 2);
    LinkedList<int> list2(items2, 3);

    LinkedList<int> res = list1 + list2;

    ASSERT_EQ(res.get_length(), 5);

    for (int i = 0; i < 5; ++i){

        EXPECT_EQ(res[i], i + 1);

    }

}

TEST(LinkedListTest, ConstList){

    int items[] = {10, 20, 30};
    const LinkedList<int> list(items, 3);

    EXPECT_EQ(list.get_length(), 3);
    EXPECT_EQ(list.get_first(), 10);
    EXPECT_EQ(list.get_last(), 30);
    EXPECT_EQ(list.get(1), 20);
    EXPECT_EQ(list[1], 20);

}

TEST(LinkedListTest, ManyElements){

    LinkedList<int> list;

    for (int i = 0; i < 100; ++i){

        list.append(i);

    }

    ASSERT_EQ(list.get_length(), 100);

    for (int i = 0; i < 100; ++i){

        EXPECT_EQ(list[i], i);

    }

}

TEST(LinkedListTest, StringElements){

    LinkedList<std::string> list;

    list.append("red");
    list.append("blue");
    list.prepend("green");

    ASSERT_EQ(list.get_length(), 3);

    EXPECT_EQ(list[0], "green");
    EXPECT_EQ(list[1], "red");
    EXPECT_EQ(list[2], "blue");

}

TEST(LinkedListTest, Exceptions){

    LinkedList<int> list;

    list.append(10);
    list.append(20);

    EXPECT_THROW(list.get(-1), index_out_of_range);
    EXPECT_THROW(list.get(2), index_out_of_range);

    EXPECT_THROW(list.set(-1, 10), index_out_of_range);
    EXPECT_THROW(list.set(2, 10), index_out_of_range);

    EXPECT_THROW(list.insert_at(10, -1), index_out_of_range);
    EXPECT_THROW(list.insert_at(10, 3), index_out_of_range);

    EXPECT_THROW(list.get_sub_list(-1, 1), index_out_of_range);
    EXPECT_THROW(list.get_sub_list(0, 2), index_out_of_range);

    EXPECT_EQ(list.get_length(), 2);

}