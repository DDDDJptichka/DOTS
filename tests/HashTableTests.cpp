#include <gtest/gtest.h>
#include <string>
#include <functional>
#include <memory>

#include "HashTable.hpp"
#include "IDictionary.hpp"
#include "DictionaryError.hpp"

static size_t int_hash(int key){

    return std::hash<int>{}(key);

}

static size_t string_hash(std::string key){

    return std::hash<std::string>{}(key);

}

static size_t collision_hash(int key){

    return 0;

}

TEST(HashTableTest, EmptyHashTable){

    HashTable<int, int> table(int_hash, 128);

    EXPECT_EQ(table.get_count(), 0);
    EXPECT_EQ(table.get_capacity(), 128);

    EXPECT_FALSE(table.contains_key(1));
    EXPECT_EQ(table.get_keys().get_length(), 0);

}

TEST(HashTableTest, Add){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());
    ASSERT_TRUE(table.add(3, 30).has_value());

    EXPECT_EQ(table.get_count(), 3);

    EXPECT_EQ(table.get(1), 10);
    EXPECT_EQ(table.get(2), 20);
    EXPECT_EQ(table.get(3), 30);

}

TEST(HashTableTest, AddExistingKey){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());

    auto res = table.add(1, 100);

    ASSERT_FALSE(res.has_value());
    EXPECT_EQ(res.error(), DictionaryError::KEY_ALREADY_EXISTS);

    EXPECT_EQ(table.get_count(), 1);
    EXPECT_EQ(table.get(1), 10);

}

TEST(HashTableTest, ContainsKey){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());

    EXPECT_TRUE(table.contains_key(1));
    EXPECT_TRUE(table.contains_key(2));

    EXPECT_FALSE(table.contains_key(3));
    EXPECT_FALSE(table.contains_key(10));

    EXPECT_EQ(table.get_count(), 2);

}

TEST(HashTableTest, EqualValues){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 10).has_value());
    ASSERT_TRUE(table.add(3, 10).has_value());

    EXPECT_EQ(table.get_count(), 3);

    EXPECT_EQ(table.get(1), 10);
    EXPECT_EQ(table.get(2), 10);
    EXPECT_EQ(table.get(3), 10);

}

TEST(HashTableTest, GetReference){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());

    int& value = table.get(1);
    value = 100;

    EXPECT_EQ(table.get(1), 100);
    EXPECT_EQ(table.get_count(), 1);

}

TEST(HashTableTest, GetMissingKey){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());

    EXPECT_ANY_THROW(table.get(2));

    EXPECT_EQ(table.get_count(), 1);
    EXPECT_FALSE(table.contains_key(2));

}

TEST(HashTableTest, Operator){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());

    EXPECT_EQ(table[1], 10);

    table[1] = 100;

    EXPECT_EQ(table.get(1), 100);
    EXPECT_EQ(table.get_count(), 1);

}

TEST(HashTableTest, OperatorWithMissingKey){

    HashTable<int, int> table(int_hash, 128);

    EXPECT_FALSE(table.contains_key(1));

    EXPECT_EQ(table[1], 0);

    EXPECT_TRUE(table.contains_key(1));
    EXPECT_EQ(table.get_count(), 1);

    table[1] = 100;

    EXPECT_EQ(table.get(1), 100);
    EXPECT_EQ(table.get_count(), 1);

}

TEST(HashTableTest, ConstGet){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());

    const HashTable<int, int>& const_table = table;

    EXPECT_EQ(const_table.get(1), 10);
    EXPECT_EQ(const_table.get(2), 20);
    EXPECT_EQ(const_table.get_count(), 2);

    EXPECT_TRUE(const_table.contains_key(1));
    EXPECT_FALSE(const_table.contains_key(3));

    EXPECT_ANY_THROW(const_table.get(3));

}

TEST(HashTableTest, ConstOperator){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());

    const HashTable<int, int>& const_table = table;

    EXPECT_EQ(const_table[1], 10);
    EXPECT_ANY_THROW(const_table[2]);

    EXPECT_EQ(table.get_count(), 1);
    EXPECT_FALSE(table.contains_key(2));

}

TEST(HashTableTest, Remove){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());
    ASSERT_TRUE(table.add(3, 30).has_value());

    ASSERT_TRUE(table.remove(2).has_value());

    EXPECT_EQ(table.get_count(), 2);

    EXPECT_TRUE(table.contains_key(1));
    EXPECT_FALSE(table.contains_key(2));
    EXPECT_TRUE(table.contains_key(3));

    EXPECT_EQ(table.get(1), 10);
    EXPECT_EQ(table.get(3), 30);

    EXPECT_ANY_THROW(table.get(2));

}

TEST(HashTableTest, RemoveMissingKey){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());

    auto res = table.remove(2);

    ASSERT_FALSE(res.has_value());
    EXPECT_EQ(res.error(), DictionaryError::KEY_NOT_FOUND);

    EXPECT_EQ(table.get_count(), 1);
    EXPECT_EQ(table.get(1), 10);

}

TEST(HashTableTest, RemoveAllElements){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());
    ASSERT_TRUE(table.add(3, 30).has_value());

    ASSERT_TRUE(table.remove(1).has_value());
    ASSERT_TRUE(table.remove(2).has_value());
    ASSERT_TRUE(table.remove(3).has_value());

    EXPECT_EQ(table.get_count(), 0);
    EXPECT_EQ(table.get_keys().get_length(), 0);

    EXPECT_FALSE(table.contains_key(1));
    EXPECT_FALSE(table.contains_key(2));
    EXPECT_FALSE(table.contains_key(3));

}

TEST(HashTableTest, AddAfterRemove){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.remove(1).has_value());

    ASSERT_TRUE(table.add(1, 100).has_value());

    EXPECT_EQ(table.get_count(), 1);
    EXPECT_EQ(table.get(1), 100);

}

TEST(HashTableTest, Collisions){

    HashTable<int, int> table(collision_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());
    ASSERT_TRUE(table.add(3, 30).has_value());

    EXPECT_EQ(table.get_count(), 3);

    EXPECT_EQ(table.get(1), 10);
    EXPECT_EQ(table.get(2), 20);
    EXPECT_EQ(table.get(3), 30);

    EXPECT_FALSE(table.contains_key(4));

}

TEST(HashTableTest, RemoveWithCollisions){

    HashTable<int, int> table(collision_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());
    ASSERT_TRUE(table.add(3, 30).has_value());
    ASSERT_TRUE(table.add(4, 40).has_value());

    ASSERT_TRUE(table.remove(2).has_value());

    EXPECT_EQ(table.get_count(), 3);

    EXPECT_FALSE(table.contains_key(2));

    EXPECT_EQ(table.get(1), 10);
    EXPECT_EQ(table.get(3), 30);
    EXPECT_EQ(table.get(4), 40);

    ASSERT_TRUE(table.remove(1).has_value());
    ASSERT_TRUE(table.remove(4).has_value());

    EXPECT_EQ(table.get_count(), 1);
    EXPECT_EQ(table.get(3), 30);

}

TEST(HashTableTest, Rehash){

    HashTable<int, int> table(int_hash, 4);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());
    ASSERT_TRUE(table.add(3, 30).has_value());

    EXPECT_EQ(table.get_capacity(), 4);

    ASSERT_TRUE(table.add(4, 40).has_value());

    EXPECT_EQ(table.get_capacity(), 8);
    EXPECT_EQ(table.get_count(), 4);

    EXPECT_EQ(table.get(1), 10);
    EXPECT_EQ(table.get(2), 20);
    EXPECT_EQ(table.get(3), 30);
    EXPECT_EQ(table.get(4), 40);

}

TEST(HashTableTest, RehashWithOperator){

    HashTable<int, int> table(int_hash, 4);

    table[1] = 10;
    table[2] = 20;
    table[3] = 30;

    EXPECT_EQ(table.get_capacity(), 4);

    table[4] = 40;

    EXPECT_EQ(table.get_capacity(), 8);
    EXPECT_EQ(table.get_count(), 4);

    EXPECT_EQ(table.get(1), 10);
    EXPECT_EQ(table.get(2), 20);
    EXPECT_EQ(table.get(3), 30);
    EXPECT_EQ(table.get(4), 40);

}

TEST(HashTableTest, RehashWithCollisions){

    HashTable<int, int> table(collision_hash, 4);

    for (int i = 0; i < 100; ++i){

        ASSERT_TRUE(table.add(i, i * 10).has_value());

    }

    EXPECT_EQ(table.get_count(), 100);
    EXPECT_GT(table.get_capacity(), 4);

    for (int i = 0; i < 100; ++i){

        EXPECT_TRUE(table.contains_key(i));
        EXPECT_EQ(table.get(i), i * 10);

    }

}

TEST(HashTableTest, ManyElements){

    HashTable<int, int> table(int_hash, 4);

    for (int i = 0; i < 1000; ++i){

        ASSERT_TRUE(table.add(i, i * 10).has_value());

    }

    EXPECT_EQ(table.get_count(), 1000);

    for (int i = 0; i < 1000; ++i){

        EXPECT_TRUE(table.contains_key(i));
        EXPECT_EQ(table.get(i), i * 10);

    }

    for (int i = 0; i < 500; ++i){

        ASSERT_TRUE(table.remove(i).has_value());

    }

    EXPECT_EQ(table.get_count(), 500);

    for (int i = 0; i < 500; ++i){

        EXPECT_FALSE(table.contains_key(i));

    }

    for (int i = 500; i < 1000; ++i){

        EXPECT_TRUE(table.contains_key(i));
        EXPECT_EQ(table.get(i), i * 10);

    }

}

TEST(HashTableTest, GetKeys){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());
    ASSERT_TRUE(table.add(3, 30).has_value());

    ArraySequence<int> keys = table.get_keys();

    ASSERT_EQ(keys.get_length(), 3);

    bool first = false;
    bool second = false;
    bool third = false;

    for (int i = 0; i < keys.get_length(); ++i){

        if (keys[i] == 1){

            first = true;

        }

        if (keys[i] == 2){

            second = true;

        }

        if (keys[i] == 3){

            third = true;

        }

    }

    EXPECT_TRUE(first);
    EXPECT_TRUE(second);
    EXPECT_TRUE(third);

}

TEST(HashTableTest, GetKeysAfterRemove){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());
    ASSERT_TRUE(table.add(3, 30).has_value());

    ASSERT_TRUE(table.remove(2).has_value());

    ArraySequence<int> keys = table.get_keys();

    ASSERT_EQ(keys.get_length(), 2);

    EXPECT_NE(keys[0], 2);
    EXPECT_NE(keys[1], 2);
    EXPECT_NE(keys[0], keys[1]);

    EXPECT_TRUE(table.contains_key(keys[0]));
    EXPECT_TRUE(table.contains_key(keys[1]));

}

TEST(HashTableTest, GetKeysIndependence){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());

    ArraySequence<int> keys = table.get_keys();

    ASSERT_EQ(keys.get_length(), 1);

    keys[0] = 100;

    EXPECT_TRUE(table.contains_key(1));
    EXPECT_FALSE(table.contains_key(100));

    EXPECT_EQ(table.get_count(), 1);

}

TEST(HashTableTest, Clear){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());
    ASSERT_TRUE(table.add(3, 30).has_value());

    table.clear();

    EXPECT_EQ(table.get_count(), 0);
    EXPECT_EQ(table.get_keys().get_length(), 0);

    EXPECT_FALSE(table.contains_key(1));
    EXPECT_FALSE(table.contains_key(2));
    EXPECT_FALSE(table.contains_key(3));

}

TEST(HashTableTest, AddAfterClear){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());

    table.clear();

    ASSERT_TRUE(table.add(3, 30).has_value());

    EXPECT_EQ(table.get_count(), 1);
    EXPECT_EQ(table.get(3), 30);

    EXPECT_FALSE(table.contains_key(1));
    EXPECT_FALSE(table.contains_key(2));

}

TEST(HashTableTest, CopyConstructor){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());

    HashTable<int, int> copy(table);

    copy[1] = 100;
    ASSERT_TRUE(copy.add(3, 30).has_value());

    EXPECT_EQ(table.get_count(), 2);
    EXPECT_EQ(copy.get_count(), 3);

    EXPECT_EQ(table.get(1), 10);
    EXPECT_EQ(copy.get(1), 100);

    EXPECT_FALSE(table.contains_key(3));

}

TEST(HashTableTest, CopyAssignment){

    HashTable<int, int> table(int_hash, 128);
    HashTable<int, int> copy(collision_hash, 4);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());

    ASSERT_TRUE(copy.add(3, 30).has_value());

    copy = table;

    EXPECT_EQ(copy.get_count(), 2);

    EXPECT_EQ(copy.get(1), 10);
    EXPECT_EQ(copy.get(2), 20);

    EXPECT_FALSE(copy.contains_key(3));

    copy[1] = 100;

    EXPECT_EQ(table.get(1), 10);
    EXPECT_EQ(copy.get(1), 100);

}

TEST(HashTableTest, SelfAssignment){

    HashTable<int, int> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, 10).has_value());
    ASSERT_TRUE(table.add(2, 20).has_value());

    table = table;

    EXPECT_EQ(table.get_count(), 2);
    EXPECT_EQ(table.get(1), 10);
    EXPECT_EQ(table.get(2), 20);

}

TEST(HashTableTest, StringKeys){

    HashTable<std::string, int> table(string_hash, 128);

    ASSERT_TRUE(table.add("first", 10).has_value());
    ASSERT_TRUE(table.add("second", 20).has_value());

    EXPECT_EQ(table.get_count(), 2);

    EXPECT_EQ(table.get("first"), 10);
    EXPECT_EQ(table.get("second"), 20);

    EXPECT_FALSE(table.contains_key("third"));

}

TEST(HashTableTest, StringValues){

    HashTable<int, std::string> table(int_hash, 128);

    ASSERT_TRUE(table.add(1, "red").has_value());
    ASSERT_TRUE(table.add(2, "blue").has_value());

    EXPECT_EQ(table.get(1), "red");
    EXPECT_EQ(table.get(2), "blue");

    table[1] = "green";

    EXPECT_EQ(table.get(1), "green");
    EXPECT_EQ(table.get_count(), 2);

}

TEST(HashTableTest, SequenceValues){

    HashTable<int, ArraySequence<int>> table(int_hash, 128);

    ArraySequence<int> seq;

    seq.append(10);
    seq.append(20);

    ASSERT_TRUE(table.add(1, seq).has_value());

    table.get(1).append(30);

    ASSERT_EQ(table.get(1).get_length(), 3);

    EXPECT_EQ(table.get(1)[0], 10);
    EXPECT_EQ(table.get(1)[1], 20);
    EXPECT_EQ(table.get(1)[2], 30);

    EXPECT_EQ(seq.get_length(), 2);

}

TEST(HashTableTest, DictionaryInterface){

    std::unique_ptr<IDictionary<int, int>> dictionary =
        std::make_unique<HashTable<int, int>>(int_hash, 128);

    ASSERT_TRUE(dictionary->add(1, 10).has_value());
    ASSERT_TRUE(dictionary->add(2, 20).has_value());

    EXPECT_EQ(dictionary->get_count(), 2);
    EXPECT_EQ(dictionary->get(1), 10);
    EXPECT_EQ(dictionary->get(2), 20);

    EXPECT_TRUE(dictionary->contains_key(1));

    (*dictionary)[1] = 100;

    EXPECT_EQ(dictionary->get(1), 100);

    ASSERT_TRUE(dictionary->remove(1).has_value());

    EXPECT_FALSE(dictionary->contains_key(1));
    EXPECT_EQ(dictionary->get_count(), 1);

    dictionary->clear();

    EXPECT_EQ(dictionary->get_count(), 0);

}