#include <gtest/gtest.h>
#include "DynamicArray.hpp"

TEST(DynamicArrayTest, EmptyArray){

    DynamicArray<int> arr;

    EXPECT_EQ(arr.get_size(), 0);
    EXPECT_THROW(arr.get(0), index_out_of_range);

}

TEST(DynamicArrayTest, Constructor){

    DynamicArray<int> arr(5);

    EXPECT_EQ(arr.get_size(), 5);

    for (int i = 0; i < 5; ++i){

        EXPECT_EQ(arr[i], 0);

    }

}

TEST(DynamicArrayTest, ConstructorFromItems){

    int items[] = {10, 20, 30};
    DynamicArray<int> arr(items, 3);

    EXPECT_EQ(arr.get_size(), 3);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);

    items[0] = 100;

    EXPECT_EQ(arr[0], 10);

}

TEST(DynamicArrayTest, GetAndSet){

    DynamicArray<int> arr(3);

    arr.set(0, 10);
    arr.set(1, 20);
    arr.set(2, 30);

    EXPECT_EQ(arr.get(0), 10);
    EXPECT_EQ(arr.get(1), 20);
    EXPECT_EQ(arr.get(2), 30);

}

TEST(DynamicArrayTest, GetReference){

    DynamicArray<int> arr(3);

    arr.set(0, 10);

    int& value = arr.get(0);
    value = 100;

    EXPECT_EQ(arr.get(0), 100);
    EXPECT_EQ(arr[0], 100);

}

TEST(DynamicArrayTest, ConstGet){

    int items[] = {10, 20, 30};
    const DynamicArray<int> arr(items, 3);

    const int& value = arr.get(1);

    EXPECT_EQ(value, 20);
    EXPECT_EQ(&value, &arr[1]);

}

TEST(DynamicArrayTest, ResizeIncrease){

    int items[] = {10, 20, 30};
    DynamicArray<int> arr(items, 3);

    arr.resize(5);

    ASSERT_EQ(arr.get_size(), 5);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);
    EXPECT_EQ(arr[3], 0);
    EXPECT_EQ(arr[4], 0);

}

TEST(DynamicArrayTest, ResizeDecrease){

    int items[] = {10, 20, 30};
    DynamicArray<int> arr(items, 3);

    arr.resize(2);

    ASSERT_EQ(arr.get_size(), 2);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_THROW(arr[2], index_out_of_range);

}

TEST(DynamicArrayTest, ResizeToZero){

    DynamicArray<int> arr(5);

    arr.resize(0);

    EXPECT_EQ(arr.get_size(), 0);
    EXPECT_THROW(arr[0], index_out_of_range);

    arr.resize(2);

    ASSERT_EQ(arr.get_size(), 2);
    EXPECT_EQ(arr[0], 0);
    EXPECT_EQ(arr[1], 0);

}

TEST(DynamicArrayTest, ResizeSameSize){

    int items[] = {10, 20, 30};
    DynamicArray<int> arr(items, 3);

    arr.resize(3);

    ASSERT_EQ(arr.get_size(), 3);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);

}

TEST(DynamicArrayTest, Append){

    DynamicArray<int> arr;

    arr.append(10);
    arr.append(20);
    arr.append(30);

    ASSERT_EQ(arr.get_size(), 3);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);

}

TEST(DynamicArrayTest, CopyConstructor){

    int items[] = {10, 20, 30};
    DynamicArray<int> arr(items, 3);
    DynamicArray<int> copy(arr);

    copy[0] = 100;

    EXPECT_EQ(copy.get_size(), 3);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(copy[0], 100);

}

TEST(DynamicArrayTest, CopyAssignment){

    int items[] = {10, 20, 30};
    DynamicArray<int> arr(items, 3);
    DynamicArray<int> copy(1);

    copy = arr;
    copy[1] = 100;

    ASSERT_EQ(copy.get_size(), 3);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(copy[1], 100);

}

TEST(DynamicArrayTest, SelfAssignment){

    int items[] = {10, 20};
    DynamicArray<int> arr(items, 2);

    arr = arr;

    ASSERT_EQ(arr.get_size(), 2);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);

}

TEST(DynamicArrayTest, OperatorPlus){

    int items1[] = {1, 2};
    int items2[] = {3, 4, 5};

    DynamicArray<int> arr1(items1, 2);
    DynamicArray<int> arr2(items2, 3);

    DynamicArray<int> res = arr1 + arr2;

    ASSERT_EQ(res.get_size(), 5);

    for (int i = 0; i < 5; ++i){

        EXPECT_EQ(res[i], i + 1);

    }

    res[0] = 100;

    EXPECT_EQ(arr1[0], 1);
    EXPECT_EQ(arr2[0], 3);

}

TEST(DynamicArrayTest, Exceptions){

    DynamicArray<int> arr(3);

    EXPECT_THROW(arr.get(-1), index_out_of_range);
    EXPECT_THROW(arr.get(3), index_out_of_range);

    EXPECT_THROW(arr.set(-1, 10), index_out_of_range);
    EXPECT_THROW(arr.set(3, 10), index_out_of_range);

    EXPECT_THROW(arr[-1], index_out_of_range);
    EXPECT_THROW(arr[3], index_out_of_range);

}