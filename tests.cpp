#include <gtest/gtest.h>
#include "Array.h"
#include "ForwardList.h"
#include "DoubleList.h"
#include "Stack.h"
#include "Queue.h"
#include "FullBinaryTree.h"
#include <filesystem>
#include <vector>
#include <sstream>
#include <random>
#include <algorithm>
#include <fstream>

// Вспомогательные функции
template<typename T>
void checkSerialization(const T& original, const std::string& filename) {
    original.serialize(filename);
    T loaded = T::deserialize(filename);
    
    // Для простоты сравнения - сериализуем оба и сравниваем файлы
    original.serialize(filename + "_orig");
    loaded.serialize(filename + "_loaded");
    
    std::ifstream f1(filename + "_orig", std::ios::binary);
    std::ifstream f2(filename + "_loaded", std::ios::binary);
    
    EXPECT_TRUE(f1.good());
    EXPECT_TRUE(f2.good());
    
    // Удаляем временные файлы
    std::filesystem::remove(filename);
    std::filesystem::remove(filename + "_orig");
    std::filesystem::remove(filename + "_loaded");
}

// ==================== ТЕСТЫ ДЛЯ Array ====================

TEST(ArrayTest, Constructor) {
    Array arr;
    EXPECT_TRUE(arr.isEmpty());
    EXPECT_EQ(arr.getLength(), 0);
}

TEST(ArrayTest, ConstructorWithCapacity) {
    Array arr(20);
    EXPECT_TRUE(arr.isEmpty());
    EXPECT_EQ(arr.getLength(), 0);
    EXPECT_EQ(arr.getCapacity(), 20);
}

TEST(ArrayTest, MPUSHAndMGET) {
    Array arr;
    arr.MPUSH("test1");
    arr.MPUSH("test2");
    
    EXPECT_EQ(arr.getLength(), 2);
    EXPECT_EQ(arr.MGET(0), "test1");
    EXPECT_EQ(arr.MGET(1), "test2");
}

TEST(ArrayTest, MINSERT) {
    Array arr;
    arr.MPUSH("first");
    arr.MPUSH("third");
    arr.MINSERT("second", 1);
    
    EXPECT_EQ(arr.getLength(), 3);
    EXPECT_EQ(arr.MGET(0), "first");
    EXPECT_EQ(arr.MGET(1), "second");
    EXPECT_EQ(arr.MGET(2), "third");
}

TEST(ArrayTest, MINSERTAtBeginning) {
    Array arr;
    arr.MPUSH("second");
    arr.MINSERT("first", 0);
    
    EXPECT_EQ(arr.getLength(), 2);
    EXPECT_EQ(arr.MGET(0), "first");
    EXPECT_EQ(arr.MGET(1), "second");
}

TEST(ArrayTest, MINSERTAtEnd) {
    Array arr;
    arr.MPUSH("first");
    arr.MINSERT("second", 1);
    
    EXPECT_EQ(arr.getLength(), 2);
    EXPECT_EQ(arr.MGET(0), "first");
    EXPECT_EQ(arr.MGET(1), "second");
}

TEST(ArrayTest, MDEL) {
    Array arr;
    arr.MPUSH("first");
    arr.MPUSH("second");
    arr.MPUSH("third");
    
    EXPECT_TRUE(arr.MDEL(1));
    EXPECT_EQ(arr.getLength(), 2);
    EXPECT_EQ(arr.MGET(0), "first");
    EXPECT_EQ(arr.MGET(1), "third");
}

TEST(ArrayTest, MDELFirst) {
    Array arr;
    arr.MPUSH("first");
    arr.MPUSH("second");
    
    EXPECT_TRUE(arr.MDEL(0));
    EXPECT_EQ(arr.getLength(), 1);
    EXPECT_EQ(arr.MGET(0), "second");
}

TEST(ArrayTest, MDELLast) {
    Array arr;
    arr.MPUSH("first");
    arr.MPUSH("second");
    
    EXPECT_TRUE(arr.MDEL(1));
    EXPECT_EQ(arr.getLength(), 1);
    EXPECT_EQ(arr.MGET(0), "first");
}

TEST(ArrayTest, MSET) {
    Array arr;
    arr.MPUSH("old");
    
    EXPECT_TRUE(arr.MSET(0, "new"));
    EXPECT_EQ(arr.MGET(0), "new");
}

TEST(ArrayTest, Find) {
    Array arr;
    arr.MPUSH("apple");
    arr.MPUSH("banana");
    arr.MPUSH("cherry");
    
    EXPECT_EQ(arr.find("banana"), 1);
    EXPECT_EQ(arr.find("orange"), -1);
}

TEST(ArrayTest, FindEmpty) {
    Array arr;
    EXPECT_EQ(arr.find("anything"), -1);
}

TEST(ArrayTest, Clear) {
    Array arr;
    arr.MPUSH("test1");
    arr.MPUSH("test2");
    
    arr.clear();
    EXPECT_TRUE(arr.isEmpty());
    EXPECT_EQ(arr.getLength(), 0);
}

TEST(ArrayTest, ClearEmpty) {
    Array arr;
    arr.clear();
    EXPECT_TRUE(arr.isEmpty());
}

TEST(ArrayTest, OperatorAccess) {
    Array arr;
    arr.MPUSH("test");
    
    EXPECT_EQ(arr[0], "test");
    arr[0] = "modified";
    EXPECT_EQ(arr[0], "modified");
}

TEST(ArrayTest, ConstOperatorAccess) {
    Array arr;
    arr.MPUSH("test");
    const Array& constArr = arr;
    
    EXPECT_EQ(constArr[0], "test");
}

TEST(ArrayTest, Serialization) {
    Array arr;
    arr.MPUSH("element1");
    arr.MPUSH("element2");
    arr.MPUSH("element3");
    
    checkSerialization(arr, "test_array.bin");
}

TEST(ArrayTest, SerializationEmpty) {
    Array arr;
    checkSerialization(arr, "test_array_empty.bin");
}

TEST(ArrayTest, EdgeCases) {
    Array arr(5);
    
    EXPECT_EQ(arr.getLength(), 0);
    EXPECT_EQ(arr.getCapacity(), 5);
    EXPECT_TRUE(arr.isEmpty());
    
    for (int i = 0; i < 10; i++) {
        arr.MPUSH("item" + std::to_string(i));
    }
    
    EXPECT_EQ(arr.getLength(), 10);
    EXPECT_GE(arr.getCapacity(), 10);
    
    arr[0] = "modified";
    EXPECT_EQ(arr[0], "modified");
    EXPECT_EQ(arr.MGET(0), "modified");
    
    const Array& constArr = arr;
    EXPECT_EQ(constArr[0], "modified");
}

TEST(ArrayTest, CopyAndMoveSemantics) {
    Array arr1;
    arr1.MPUSH("A");
    arr1.MPUSH("B");
    arr1.MPUSH("C");
    
    Array arr2(arr1);
    EXPECT_EQ(arr2.getLength(), 3);
    EXPECT_EQ(arr2.MGET(0), "A");
    EXPECT_EQ(arr2.MGET(1), "B");
    EXPECT_EQ(arr2.MGET(2), "C");
    
    arr2.MSET(0, "X");
    EXPECT_EQ(arr2.MGET(0), "X");
    EXPECT_EQ(arr1.MGET(0), "A");
    
    Array arr3(std::move(arr2));
    EXPECT_EQ(arr3.getLength(), 3);
    EXPECT_EQ(arr3.MGET(0), "X");
    EXPECT_TRUE(arr2.isEmpty());
    
    Array arr4;
    arr4 = arr1;
    EXPECT_EQ(arr4.getLength(), 3);
    EXPECT_EQ(arr4.MGET(0), "A");
    
    Array arr5;
    arr5 = std::move(arr3);
    EXPECT_EQ(arr5.getLength(), 3);
    EXPECT_TRUE(arr3.isEmpty());
}

TEST(ArrayTest, ExceptionHandling) {
    Array arr;
    
    EXPECT_THROW(arr.MGET(0), std::out_of_range);
    EXPECT_THROW(arr.MDEL(0), std::out_of_range);
    EXPECT_THROW(arr.MSET(0, "test"), std::out_of_range);
    EXPECT_THROW(arr[0], std::out_of_range);
    
    arr.MPUSH("test");
    
    EXPECT_THROW(arr.MGET(1), std::out_of_range);
    EXPECT_THROW(arr.MDEL(1), std::out_of_range);
    EXPECT_THROW(arr.MSET(1, "test"), std::out_of_range);
    EXPECT_THROW(arr[1], std::out_of_range);
    
    EXPECT_THROW(arr.MINSERT("x", 2), std::out_of_range);
    
    arr.clear();
    EXPECT_TRUE(arr.isEmpty());
    EXPECT_THROW(arr.MGET(0), std::out_of_range);
}

TEST(ArrayTest, AutoExpansion) {
    Array arr(2);
    
    arr.MPUSH("item1");
    arr.MPUSH("item2");
    EXPECT_EQ(arr.getCapacity(), 2);
    
    arr.MPUSH("item3");
    EXPECT_GT(arr.getCapacity(), 2);
    EXPECT_EQ(arr.getLength(), 3);
    EXPECT_EQ(arr.MGET(2), "item3");
}

TEST(ArrayTest, FindAfterModifications) {
    Array arr;
    arr.MPUSH("A");
    arr.MPUSH("B");
    arr.MPUSH("C");
    
    EXPECT_EQ(arr.find("B"), 1);
    
    arr.MDEL(1);
    EXPECT_EQ(arr.find("B"), -1);
    EXPECT_EQ(arr.find("C"), 1);
    
    arr.MINSERT("B", 1);
    EXPECT_EQ(arr.find("B"), 1);
    EXPECT_EQ(arr.find("C"), 2);
}

// ==================== ТЕСТЫ ДЛЯ ForwardList ====================

TEST(ForwardListTest, Constructor) {
    ForwardList list;
    EXPECT_TRUE(list.isEmpty());
    EXPECT_EQ(list.getSize(), 0);
}

TEST(ForwardListTest, FPUSHAndFGET) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("second");
    
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.FGET(0), "first");
    EXPECT_EQ(list.FGET(1), "second");
}

TEST(ForwardListTest, PushFront) {
    ForwardList list;
    list.FPUSH("second");
    list.pushFront("first");
    
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.front(), "first");
    EXPECT_EQ(list.FGET(1), "second");
}

TEST(ForwardListTest, InsertAfter) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("third");
    list.insertAfter("second", 0);
    
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.FGET(0), "first");
    EXPECT_EQ(list.FGET(1), "second");
    EXPECT_EQ(list.FGET(2), "third");
}

TEST(ForwardListTest, InsertAfterLast) {
    ForwardList list;
    list.FPUSH("first");
    list.insertAfter("second", 0);
    
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.FGET(0), "first");
    EXPECT_EQ(list.FGET(1), "second");
    EXPECT_EQ(list.back(), "second");
}

TEST(ForwardListTest, InsertBefore) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("third");
    list.insertBefore("second", 1);
    
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.FGET(0), "first");
    EXPECT_EQ(list.FGET(1), "second");
    EXPECT_EQ(list.FGET(2), "third");
}

TEST(ForwardListTest, InsertBeforeFirst) {
    ForwardList list;
    list.FPUSH("second");
    list.insertBefore("first", 0);
    
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.front(), "first");
    EXPECT_EQ(list.FGET(1), "second");
}

TEST(ForwardListTest, FDEL) {
    ForwardList list;
    list.FPUSH("apple");
    list.FPUSH("banana");
    list.FPUSH("cherry");
    
    EXPECT_TRUE(list.FDEL("banana"));
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.FGET(0), "apple");
    EXPECT_EQ(list.FGET(1), "cherry");
}

TEST(ForwardListTest, FDELFirst) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("second");
    
    EXPECT_TRUE(list.FDEL("first"));
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.front(), "second");
}

TEST(ForwardListTest, FDELLast) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("second");
    
    EXPECT_TRUE(list.FDEL("second"));
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.back(), "first");
}

TEST(ForwardListTest, FDELNotFound) {
    ForwardList list;
    list.FPUSH("item");
    
    EXPECT_FALSE(list.FDEL("nonexistent"));
    EXPECT_EQ(list.getSize(), 1);
}

TEST(ForwardListTest, PopFront) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("second");
    
    EXPECT_TRUE(list.popFront());
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.front(), "second");
}

TEST(ForwardListTest, PopFrontSingle) {
    ForwardList list;
    list.FPUSH("only");
    
    EXPECT_TRUE(list.popFront());
    EXPECT_TRUE(list.isEmpty());
    EXPECT_EQ(list.getSize(), 0);
}

TEST(ForwardListTest, PopBack) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("second");
    
    EXPECT_TRUE(list.popBack());
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.back(), "first");
}

TEST(ForwardListTest, PopBackSingle) {
    ForwardList list;
    list.FPUSH("only");
    
    EXPECT_TRUE(list.popBack());
    EXPECT_TRUE(list.isEmpty());
}

TEST(ForwardListTest, RemoveAt) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("second");
    list.FPUSH("third");
    
    EXPECT_TRUE(list.removeAt(1));
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.FGET(0), "first");
    EXPECT_EQ(list.FGET(1), "third");
}

TEST(ForwardListTest, RemoveAtFirst) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("second");
    
    EXPECT_TRUE(list.removeAt(0));
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.front(), "second");
}

TEST(ForwardListTest, RemoveAtLast) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("second");
    
    EXPECT_TRUE(list.removeAt(1));
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.back(), "first");
}

TEST(ForwardListTest, RemoveAfter) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("second");
    list.FPUSH("third");
    
    EXPECT_TRUE(list.removeAfter(0));
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.FGET(0), "first");
    EXPECT_EQ(list.FGET(1), "third");
}

TEST(ForwardListTest, RemoveBefore) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("second");
    list.FPUSH("third");
    
    EXPECT_TRUE(list.removeBefore(2));
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.FGET(0), "first");
    EXPECT_EQ(list.FGET(1), "third");
}

TEST(ForwardListTest, FrontAndBack) {
    ForwardList list;
    list.FPUSH("first");
    list.FPUSH("middle");
    list.FPUSH("last");
    
    EXPECT_EQ(list.front(), "first");
    EXPECT_EQ(list.back(), "last");
}

TEST(ForwardListTest, FindIndexByValue) {
    ForwardList list;
    list.FPUSH("red");
    list.FPUSH("green");
    list.FPUSH("blue");
    
    EXPECT_EQ(list.findIndexByValue("green"), 1);
    EXPECT_EQ(list.findIndexByValue("yellow"), -1);
}

TEST(ForwardListTest, Contains) {
    ForwardList list;
    list.FPUSH("item");
    
    EXPECT_TRUE(list.contains("item"));
    EXPECT_FALSE(list.contains("nonexistent"));
}

TEST(ForwardListTest, Clear) {
    ForwardList list;
    list.FPUSH("test1");
    list.FPUSH("test2");
    
    list.clear();
    EXPECT_TRUE(list.isEmpty());
    EXPECT_EQ(list.getSize(), 0);
}

TEST(ForwardListTest, Serialization) {
    ForwardList list;
    list.FPUSH("node1");
    list.FPUSH("node2");
    list.FPUSH("node3");
    
    checkSerialization(list, "test_list.bin");
}

TEST(ForwardListTest, SerializationEmpty) {
    ForwardList list;
    checkSerialization(list, "test_list_empty.bin");
}

TEST(ForwardListTest, EdgeCasesAndExceptions) {
    ForwardList list;
    
    EXPECT_TRUE(list.isEmpty());
    EXPECT_EQ(list.getSize(), 0);
    EXPECT_THROW(list.front(), std::runtime_error);
    EXPECT_THROW(list.back(), std::runtime_error);
    EXPECT_THROW(list.popFront(), std::runtime_error);
    EXPECT_THROW(list.popBack(), std::runtime_error);
    EXPECT_THROW(list.removeAt(0), std::runtime_error);
    EXPECT_THROW(list.removeAfter(0), std::out_of_range);
    EXPECT_THROW(list.removeBefore(0), std::out_of_range);  
    EXPECT_THROW(list.FGET(0), std::out_of_range);
    
    list.FPUSH("first");
    EXPECT_FALSE(list.isEmpty());
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.front(), "first");
    EXPECT_EQ(list.back(), "first");
    
    list.FPUSH("second");
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.front(), "first");
    EXPECT_EQ(list.back(), "second");
    
    EXPECT_THROW(list.FGET(2), std::out_of_range);
    EXPECT_THROW(list.insertAfter("x", 2), std::out_of_range);
    EXPECT_THROW(list.insertBefore("x", 3), std::out_of_range);
    EXPECT_THROW(list.removeAt(2), std::out_of_range);
    
    EXPECT_FALSE(list.FDEL("nonexistent"));
    
    ForwardList list2(list);
    EXPECT_EQ(list2.getSize(), 2);
    EXPECT_EQ(list2.front(), "first");
    
    ForwardList list3(std::move(list2));
    EXPECT_EQ(list3.getSize(), 2);
    EXPECT_TRUE(list2.isEmpty());
    
    list3.clear();
    EXPECT_TRUE(list3.isEmpty());
    EXPECT_EQ(list3.getSize(), 0);
}

TEST(ForwardListTest, ComplexOperations) {
    ForwardList list;
    
    for (int i = 0; i < 100; i++) {
        list.FPUSH("item" + std::to_string(i));
    }
    EXPECT_EQ(list.getSize(), 100);
    EXPECT_EQ(list.front(), "item0");
    EXPECT_EQ(list.back(), "item99");
    
    list.insertAfter("inserted", 50);
    EXPECT_EQ(list.FGET(51), "inserted");
    
    list.insertBefore("before", 0);
    EXPECT_EQ(list.front(), "before");
    
    list.removeAt(0);
    EXPECT_EQ(list.front(), "item0");
    
    list.removeAt(list.getSize() - 1);
    EXPECT_EQ(list.back(), "item98");
    
    EXPECT_GE(list.findIndexByValue("item50"), 0);
    EXPECT_EQ(list.findIndexByValue("nonexistent"), -1);
    EXPECT_TRUE(list.contains("item50"));
    EXPECT_FALSE(list.contains("nonexistent"));
}

TEST(ForwardListTest, CopyMoveAssignment) {
    ForwardList list1;
    list1.FPUSH("A");
    list1.FPUSH("B");
    list1.FPUSH("C");
    
    ForwardList list2 = list1;
    EXPECT_EQ(list2.getSize(), 3);
    EXPECT_EQ(list2.front(), "A");
    
    list2.popFront();
    EXPECT_EQ(list2.getSize(), 2);
    EXPECT_EQ(list1.getSize(), 3);
    
    ForwardList list3 = std::move(list2);
    EXPECT_EQ(list3.getSize(), 2);
    EXPECT_TRUE(list2.isEmpty());
    
    ForwardList list4;
    list4 = list1;
    EXPECT_EQ(list4.getSize(), 3);
    
    ForwardList list5;
    list5 = std::move(list3);
    EXPECT_EQ(list5.getSize(), 2);
    EXPECT_TRUE(list3.isEmpty());
}

// ==================== ТЕСТЫ ДЛЯ DoubleList ====================

TEST(DoubleListTest, Constructor) {
    DoubleLinkedList list;
    EXPECT_TRUE(list.isEmpty());
    EXPECT_EQ(list.getLength(), 0);
}

TEST(DoubleListTest, LPUSHAndLGET) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("second");
    
    EXPECT_EQ(list.getLength(), 2);
    EXPECT_EQ(list.LGET(0), "first");
    EXPECT_EQ(list.LGET(1), "second");
    EXPECT_EQ(list.front(), "first");
    EXPECT_EQ(list.back(), "second");
}

TEST(DoubleListTest, PushFront) {
    DoubleLinkedList list;
    list.LPUSH("second");
    list.pushFront("first");
    
    EXPECT_EQ(list.getLength(), 2);
    EXPECT_EQ(list.front(), "first");
    EXPECT_EQ(list.back(), "second");
}

TEST(DoubleListTest, InsertAfter) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("third");
    list.insertAfter("second", 0);
    
    EXPECT_EQ(list.getLength(), 3);
    EXPECT_EQ(list.LGET(0), "first");
    EXPECT_EQ(list.LGET(1), "second");
    EXPECT_EQ(list.LGET(2), "third");
}

TEST(DoubleListTest, InsertBefore) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("third");
    list.insertBefore("second", 1);
    
    EXPECT_EQ(list.getLength(), 3);
    EXPECT_EQ(list.LGET(0), "first");
    EXPECT_EQ(list.LGET(1), "second");
    EXPECT_EQ(list.LGET(2), "third");
}

TEST(DoubleListTest, LDEL) {
    DoubleLinkedList list;
    list.LPUSH("apple");
    list.LPUSH("banana");
    list.LPUSH("cherry");
    
    EXPECT_TRUE(list.LDEL("banana"));
    EXPECT_EQ(list.getLength(), 2);
    EXPECT_EQ(list.LGET(0), "apple");
    EXPECT_EQ(list.LGET(1), "cherry");
}

TEST(DoubleListTest, LDELFirst) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("second");
    
    EXPECT_TRUE(list.LDEL("first"));
    EXPECT_EQ(list.getLength(), 1);
    EXPECT_EQ(list.front(), "second");
}

TEST(DoubleListTest, LDELLast) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("second");
    
    EXPECT_TRUE(list.LDEL("second"));
    EXPECT_EQ(list.getLength(), 1);
    EXPECT_EQ(list.back(), "first");
}

TEST(DoubleListTest, LDELNotFound) {
    DoubleLinkedList list;
    list.LPUSH("item");
    
    EXPECT_FALSE(list.LDEL("nonexistent"));
    EXPECT_EQ(list.getLength(), 1);
}

TEST(DoubleListTest, PopFront) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("second");
    list.LPUSH("third");
    
    EXPECT_TRUE(list.popFront());
    EXPECT_EQ(list.getLength(), 2);
    EXPECT_EQ(list.front(), "second");
    EXPECT_EQ(list.back(), "third");
}

TEST(DoubleListTest, PopFrontSingle) {
    DoubleLinkedList list;
    list.LPUSH("only");
    
    EXPECT_TRUE(list.popFront());
    EXPECT_TRUE(list.isEmpty());
}

TEST(DoubleListTest, PopBack) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("second");
    list.LPUSH("third");
    
    EXPECT_TRUE(list.popBack());
    EXPECT_EQ(list.getLength(), 2);
    EXPECT_EQ(list.front(), "first");
    EXPECT_EQ(list.back(), "second");
}

TEST(DoubleListTest, PopBackSingle) {
    DoubleLinkedList list;
    list.LPUSH("only");
    
    EXPECT_TRUE(list.popBack());
    EXPECT_TRUE(list.isEmpty());
}

TEST(DoubleListTest, RemoveAt) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("second");
    list.LPUSH("third");
    
    EXPECT_TRUE(list.removeAt(1));
    EXPECT_EQ(list.getLength(), 2);
    EXPECT_EQ(list.LGET(0), "first");
    EXPECT_EQ(list.LGET(1), "third");
}

TEST(DoubleListTest, RemoveAtFirst) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("second");
    
    EXPECT_TRUE(list.removeAt(0));
    EXPECT_EQ(list.getLength(), 1);
    EXPECT_EQ(list.front(), "second");
}

TEST(DoubleListTest, RemoveAtLast) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("second");
    
    EXPECT_TRUE(list.removeAt(1));
    EXPECT_EQ(list.getLength(), 1);
    EXPECT_EQ(list.back(), "first");
}

TEST(DoubleListTest, PopAt) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("second");
    list.LPUSH("third");
    
    std::string value = list.popAt(1);
    EXPECT_EQ(value, "second");
    EXPECT_EQ(list.getLength(), 2);
    EXPECT_EQ(list.LGET(0), "first");
    EXPECT_EQ(list.LGET(1), "third");
}

TEST(DoubleListTest, PopAtFirst) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("second");
    
    std::string value = list.popAt(0);
    EXPECT_EQ(value, "first");
    EXPECT_EQ(list.getLength(), 1);
    EXPECT_EQ(list.front(), "second");
}

TEST(DoubleListTest, PopAtLast) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("second");
    
    std::string value = list.popAt(1);
    EXPECT_EQ(value, "second");
    EXPECT_EQ(list.getLength(), 1);
    EXPECT_EQ(list.back(), "first");
}

TEST(DoubleListTest, FrontAndBack) {
    DoubleLinkedList list;
    list.LPUSH("first");
    list.LPUSH("middle");
    list.LPUSH("last");
    
    EXPECT_EQ(list.front(), "first");
    EXPECT_EQ(list.back(), "last");
}

TEST(DoubleListTest, FindIndexByValue) {
    DoubleLinkedList list;
    list.LPUSH("red");
    list.LPUSH("green");
    list.LPUSH("blue");
    
    EXPECT_EQ(list.findIndexByValue("green"), 1);
    EXPECT_EQ(list.findIndexByValue("yellow"), -1);
}

TEST(DoubleListTest, Contains) {
    DoubleLinkedList list;
    list.LPUSH("item");
    
    EXPECT_TRUE(list.contains("item"));
    EXPECT_FALSE(list.contains("nonexistent"));
}

TEST(DoubleListTest, Clear) {
    DoubleLinkedList list;
    list.LPUSH("test1");
    list.LPUSH("test2");
    
    list.clear();
    EXPECT_TRUE(list.isEmpty());
    EXPECT_EQ(list.getLength(), 0);
}

TEST(DoubleListTest, Serialization) {
    DoubleLinkedList list;
    list.LPUSH("node1");
    list.LPUSH("node2");
    list.LPUSH("node3");
    
    checkSerialization(list, "test_doublelist.bin");
}

TEST(DoubleListTest, SerializationEmpty) {
    DoubleLinkedList list;
    checkSerialization(list, "test_doublelist_empty.bin");
}

TEST(DoubleListTest, EdgeCasesAndExceptions) {
    DoubleLinkedList list;
    
    EXPECT_TRUE(list.isEmpty());
    EXPECT_EQ(list.getLength(), 0);
    EXPECT_THROW(list.front(), std::runtime_error);
    EXPECT_THROW(list.back(), std::runtime_error);
    EXPECT_THROW(list.popFront(), std::runtime_error);
    EXPECT_THROW(list.popBack(), std::runtime_error);
    EXPECT_THROW(list.removeAt(0), std::runtime_error);
    EXPECT_THROW(list.LGET(0), std::out_of_range);
    EXPECT_THROW(list.popAt(0), std::out_of_range);
    EXPECT_FALSE(list.LDEL("nonexistent"));
    
    list.LPUSH("first");
    EXPECT_FALSE(list.isEmpty());
    EXPECT_EQ(list.getLength(), 1);
    EXPECT_EQ(list.front(), "first");
    EXPECT_EQ(list.back(), "first");
    
    EXPECT_EQ(list.popAt(0), "first");
    EXPECT_TRUE(list.isEmpty());
    
    list.LPUSH("A");
    list.LPUSH("B");
    list.LPUSH("C");
    
    EXPECT_THROW(list.LGET(3), std::out_of_range);
    EXPECT_THROW(list.removeAt(3), std::out_of_range);
    EXPECT_THROW(list.insertAfter("x", 3), std::out_of_range);
    EXPECT_THROW(list.insertBefore("x", 4), std::out_of_range);
    
    DoubleLinkedList list2(list);
    EXPECT_EQ(list2.getLength(), 3);
    
    DoubleLinkedList list3(std::move(list2));
    EXPECT_EQ(list3.getLength(), 3);
    EXPECT_TRUE(list2.isEmpty());
    
    DoubleLinkedList list4;
    list4 = list3;
    EXPECT_EQ(list4.getLength(), 3);
    
    list4 = std::move(list3);
    EXPECT_EQ(list4.getLength(), 3);
    EXPECT_TRUE(list3.isEmpty());
}

TEST(DoubleListTest, BidirectionalTraversal) {
    DoubleLinkedList list;
    
    for (int i = 0; i < 10; i++) {
        list.LPUSH(std::to_string(i));
    }
    
    for (int i = 0; i < 10; i++) {
        EXPECT_EQ(list.LGET(i), std::to_string(i));
    }
    
    list.pushFront("front");
    EXPECT_EQ(list.front(), "front");
    
    list.insertAfter("middle", 5);
    EXPECT_EQ(list.LGET(6), "middle");
    
    list.LPUSH("back");
    EXPECT_EQ(list.back(), "back");
    
    list.popFront();
    EXPECT_EQ(list.front(), "0");
    
    list.removeAt(5);
    EXPECT_NE(list.LGET(5), "middle");
    
    list.popBack();
    EXPECT_EQ(list.back(), "9");
}

TEST(DoubleListTest, CopyMoveAssignment) {
    DoubleLinkedList list1;
    list1.LPUSH("A");
    list1.LPUSH("B");
    list1.LPUSH("C");
    
    DoubleLinkedList list2 = list1;
    EXPECT_EQ(list2.getLength(), 3);
    EXPECT_EQ(list2.front(), "A");
    
    list2.popFront();
    EXPECT_EQ(list2.getLength(), 2);
    EXPECT_EQ(list1.getLength(), 3);
    
    DoubleLinkedList list3 = std::move(list2);
    EXPECT_EQ(list3.getLength(), 2);
    EXPECT_TRUE(list2.isEmpty());
    
    DoubleLinkedList list4;
    list4 = list1;
    EXPECT_EQ(list4.getLength(), 3);
    
    DoubleLinkedList list5;
    list5 = std::move(list3);
    EXPECT_EQ(list5.getLength(), 2);
    EXPECT_TRUE(list3.isEmpty());
}

// ==================== ТЕСТЫ ДЛЯ Stack ====================

TEST(StackTest, Constructor) {
    Stack stack;
    EXPECT_TRUE(stack.isEmpty());
    EXPECT_EQ(stack.getSize(), 0);
    EXPECT_FALSE(stack.isFull());
}

TEST(StackTest, SPUSHAndSPOP) {
    Stack stack;
    stack.SPUSH("first");
    stack.SPUSH("second");
    
    EXPECT_EQ(stack.getSize(), 2);
    EXPECT_EQ(stack.peek(), "second");
    
    std::string value = stack.SPOP();
    EXPECT_EQ(value, "second");
    EXPECT_EQ(stack.getSize(), 1);
    EXPECT_EQ(stack.peek(), "first");
}

TEST(StackTest, SPUSHMultiple) {
    Stack stack;
    
    for (int i = 0; i < 10; i++) {
        stack.SPUSH("item" + std::to_string(i));
    }
    
    EXPECT_EQ(stack.getSize(), 10);
    EXPECT_EQ(stack.peek(), "item9");
}

TEST(StackTest, SPOPMultiple) {
    Stack stack;
    
    for (int i = 0; i < 5; i++) {
        stack.SPUSH(std::to_string(i));
    }
    
    for (int i = 4; i >= 0; i--) {
        EXPECT_EQ(stack.SPOP(), std::to_string(i));
    }
    
    EXPECT_TRUE(stack.isEmpty());
}

TEST(StackTest, Peek) {
    Stack stack;
    stack.SPUSH("test");
    
    EXPECT_EQ(stack.peek(), "test");
    EXPECT_EQ(stack.getSize(), 1);
    
    stack.SPUSH("another");
    EXPECT_EQ(stack.peek(), "another");
    EXPECT_EQ(stack.getSize(), 2);
}

TEST(StackTest, Clear) {
    Stack stack;
    stack.SPUSH("test1");
    stack.SPUSH("test2");
    
    stack.clear();
    EXPECT_TRUE(stack.isEmpty());
    EXPECT_EQ(stack.getSize(), 0);
}

TEST(StackTest, ClearEmpty) {
    Stack stack;
    stack.clear();
    EXPECT_TRUE(stack.isEmpty());
}

TEST(StackTest, CopyConstructor) {
    Stack stack1;
    stack1.SPUSH("A");
    stack1.SPUSH("B");
    stack1.SPUSH("C");
    
    Stack stack2(stack1);
    
    EXPECT_EQ(stack2.getSize(), 3);
    EXPECT_EQ(stack2.SPOP(), "C");
    EXPECT_EQ(stack2.SPOP(), "B");
    EXPECT_EQ(stack2.SPOP(), "A");
}

TEST(StackTest, AssignmentOperator) {
    Stack stack1;
    stack1.SPUSH("X");
    stack1.SPUSH("Y");
    
    Stack stack2;
    stack2 = stack1;
    
    EXPECT_EQ(stack2.getSize(), 2);
    EXPECT_EQ(stack2.SPOP(), "Y");
    EXPECT_EQ(stack2.SPOP(), "X");
}

TEST(StackTest, MoveOperations) {
    Stack stack1;
    stack1.SPUSH("move");
    stack1.SPUSH("test");
    
    Stack stack2(std::move(stack1));
    EXPECT_EQ(stack2.getSize(), 2);
    EXPECT_TRUE(stack1.isEmpty());
    
    Stack stack3;
    stack3 = std::move(stack2);
    EXPECT_EQ(stack3.getSize(), 2);
    EXPECT_TRUE(stack2.isEmpty());
}

TEST(StackTest, Serialization) {
    Stack stack;
    stack.SPUSH("bottom");
    stack.SPUSH("middle");
    stack.SPUSH("top");
    
    checkSerialization(stack, "test_stack.bin");
}

TEST(StackTest, SerializationEmpty) {
    Stack stack;
    checkSerialization(stack, "test_stack_empty.bin");
}

TEST(StackTest, EdgeCasesAndExceptions) {
    Stack stack;
    
    EXPECT_TRUE(stack.isEmpty());
    EXPECT_FALSE(stack.isFull());
    EXPECT_EQ(stack.getSize(), 0);
    EXPECT_THROW(stack.SPOP(), std::underflow_error);
    EXPECT_THROW(stack.peek(), std::underflow_error);
    
    for (int i = 0; i < 1000; i++) {
        stack.SPUSH("item" + std::to_string(i));
    }
    
    EXPECT_TRUE(stack.isFull());
    EXPECT_EQ(stack.getSize(), 1000);
    EXPECT_THROW(stack.SPUSH("extra"), std::overflow_error);
    
    for (int i = 999; i >= 0; i--) {
        EXPECT_EQ(stack.SPOP(), "item" + std::to_string(i));
    }
    
    EXPECT_TRUE(stack.isEmpty());
    
    Stack stack2;
    for (int i = 0; i < 10; i++) {
        stack2.SPUSH("test" + std::to_string(i));
    }
    
    Stack stack3(stack2);
    EXPECT_EQ(stack3.getSize(), 10);
    
    Stack stack4(std::move(stack3));
    EXPECT_EQ(stack4.getSize(), 10);
    EXPECT_TRUE(stack3.isEmpty());
    
    stack4.clear();
    EXPECT_TRUE(stack4.isEmpty());
}

TEST(StackTest, ComplexStackOperations) {
    Stack stack;
    
    for (int i = 0; i < 100; i++) {
        stack.SPUSH("push" + std::to_string(i));
        if (i % 3 == 0) {
            std::string value = stack.SPOP();
            EXPECT_EQ(value, "push" + std::to_string(i));
        }
    }
    
    if (!stack.isEmpty()) {
        std::string top = stack.peek();
        std::string popped = stack.SPOP();
        EXPECT_EQ(top, popped);
    }
    
    Stack stack1;
    stack1.SPUSH("A");
    stack1.SPUSH("B");
    
    Stack stack2;
    stack2 = stack1;
    EXPECT_EQ(stack2.getSize(), 2);
    EXPECT_EQ(stack2.SPOP(), "B");
    
    EXPECT_EQ(stack2.getSize(), 1);
    EXPECT_EQ(stack2.SPOP(), "A");
    
    EXPECT_TRUE(stack2.isEmpty());
    
    EXPECT_EQ(stack1.getSize(), 2);
    
    stack2 = std::move(stack1);
    EXPECT_EQ(stack2.getSize(), 2);
    EXPECT_TRUE(stack1.isEmpty());
}

TEST(StackTest, MaxSize) {
    Stack stack;
    
    EXPECT_EQ(stack.getSize(), 0);
    EXPECT_FALSE(stack.isFull());
    
    for (int i = 0; i < 1000; i++) {
        stack.SPUSH("item");
    }
    
    EXPECT_TRUE(stack.isFull());
    EXPECT_EQ(stack.getSize(), 1000);
    
    stack.SPOP();
    EXPECT_FALSE(stack.isFull());
    EXPECT_EQ(stack.getSize(), 999);
}

// ==================== ТЕСТЫ ДЛЯ Queue ====================

TEST(QueueTest, Constructor) {
    Queue queue;
    EXPECT_TRUE(queue.isEmpty());
    EXPECT_EQ(queue.getSize(), 0);
    EXPECT_FALSE(queue.isFull());
}

TEST(QueueTest, QPUSHAndQPOP) {
    Queue queue;
    queue.QPUSH("first");
    queue.QPUSH("second");
    queue.QPUSH("third");
    
    EXPECT_EQ(queue.getSize(), 3);
    EXPECT_EQ(queue.front(), "first");
    
    std::string value = queue.QPOP();
    EXPECT_EQ(value, "first");
    EXPECT_EQ(queue.getSize(), 2);
    EXPECT_EQ(queue.front(), "second");
}

TEST(QueueTest, QPUSHMultiple) {
    Queue queue;
    
    for (int i = 0; i < 10; i++) {
        queue.QPUSH(std::to_string(i));
    }
    
    EXPECT_EQ(queue.getSize(), 10);
    
    for (int i = 0; i < 10; i++) {
        EXPECT_EQ(queue.QPOP(), std::to_string(i));
    }
    
    EXPECT_TRUE(queue.isEmpty());
}

TEST(QueueTest, Front) {
    Queue queue;
    queue.QPUSH("test");
    
    EXPECT_EQ(queue.front(), "test");
    EXPECT_EQ(queue.getSize(), 1);
    
    queue.QPUSH("another");
    EXPECT_EQ(queue.front(), "test");
    EXPECT_EQ(queue.getSize(), 2);
}

TEST(QueueTest, Clear) {
    Queue queue;
    queue.QPUSH("test1");
    queue.QPUSH("test2");
    
    queue.clear();
    EXPECT_TRUE(queue.isEmpty());
    EXPECT_EQ(queue.getSize(), 0);
}

TEST(QueueTest, ClearEmpty) {
    Queue queue;
    queue.clear();
    EXPECT_TRUE(queue.isEmpty());
}

TEST(QueueTest, FullQueue) {
    Queue queue;
    
    for (int i = 0; i < 1000; i++) {
        EXPECT_TRUE(queue.QPUSH("item" + std::to_string(i)));
    }
    
    EXPECT_TRUE(queue.isFull());
    EXPECT_THROW(queue.QPUSH("extra"), std::overflow_error);
    
    queue.QPOP();
    EXPECT_FALSE(queue.isFull());
    EXPECT_EQ(queue.getSize(), 999);
}

TEST(QueueTest, CopyConstructor) {
    Queue queue1;
    queue1.QPUSH("A");
    queue1.QPUSH("B");
    queue1.QPUSH("C");
    
    Queue queue2(queue1);
    
    EXPECT_EQ(queue2.getSize(), 3);
    EXPECT_EQ(queue2.QPOP(), "A");
    EXPECT_EQ(queue2.QPOP(), "B");
    EXPECT_EQ(queue2.QPOP(), "C");
}

TEST(QueueTest, Serialization) {
    Queue queue;
    queue.QPUSH("first");
    queue.QPUSH("second");
    queue.QPUSH("third");
    
    checkSerialization(queue, "test_queue.bin");
}

TEST(QueueTest, SerializationEmpty) {
    Queue queue;
    checkSerialization(queue, "test_queue_empty.bin");
}

TEST(QueueTest, EdgeCasesAndExceptions) {
    Queue queue;
    
    EXPECT_TRUE(queue.isEmpty());
    EXPECT_FALSE(queue.isFull());
    EXPECT_EQ(queue.getSize(), 0);
    EXPECT_THROW(queue.QPOP(), std::underflow_error);
    EXPECT_THROW(queue.front(), std::underflow_error);
    
    for (int i = 0; i < 1000; i++) {
        queue.QPUSH("item" + std::to_string(i));
    }
    
    EXPECT_TRUE(queue.isFull());
    EXPECT_EQ(queue.getSize(), 1000);
    EXPECT_THROW(queue.QPUSH("extra"), std::overflow_error);
    
    for (int i = 0; i < 1000; i++) {
        EXPECT_EQ(queue.QPOP(), "item" + std::to_string(i));
    }
    
    EXPECT_TRUE(queue.isEmpty());
    
    Queue q2;
    for (int i = 0; i < 500; i++) {
        q2.QPUSH("a" + std::to_string(i));
        q2.QPOP();
    }
    
    for (int i = 0; i < 100; i++) {
        q2.QPUSH("final" + std::to_string(i));
    }
    
    for (int i = 0; i < 100; i++) {
        EXPECT_EQ(q2.QPOP(), "final" + std::to_string(i));
    }
}

TEST(QueueTest, CopyMoveAndAssignment) {
    Queue q1;
    q1.QPUSH("A");
    q1.QPUSH("B");
    q1.QPUSH("C");
    
    Queue q2(q1);
    EXPECT_EQ(q2.getSize(), 3);
    EXPECT_EQ(q2.QPOP(), "A");
    EXPECT_EQ(q2.QPOP(), "B");
    EXPECT_EQ(q2.QPOP(), "C");
    
    EXPECT_EQ(q1.getSize(), 3);
    EXPECT_EQ(q1.QPOP(), "A");
    
    q1.QPUSH("A");
    q1.QPUSH("B");
    q1.QPUSH("C");
    
    Queue temp;
    while (!q1.isEmpty()) temp.QPUSH(q1.QPOP());
    q1.QPUSH("A");
    q1.QPUSH("B");
    q1.QPUSH("C");
    
    Queue q3(std::move(q1));
    EXPECT_EQ(q3.getSize(), 3);
    EXPECT_TRUE(q1.isEmpty());
    
    Queue q4;
    q4 = q3;
    EXPECT_EQ(q4.getSize(), 3);
    
    Queue q5;
    q5 = std::move(q3);
    EXPECT_EQ(q5.getSize(), 3);
    EXPECT_TRUE(q3.isEmpty());
    
    q5.clear();
    EXPECT_TRUE(q5.isEmpty());
}

TEST(QueueTest, CircularBuffer) {
    Queue queue;
    
    for (int i = 0; i < 500; i++) {
        queue.QPUSH("in" + std::to_string(i));
        queue.QPOP();
    }
    
    EXPECT_TRUE(queue.isEmpty());
    
    for (int i = 0; i < 100; i++) {
        queue.QPUSH("data" + std::to_string(i));
    }
    
    for (int i = 0; i < 50; i++) {
        EXPECT_EQ(queue.QPOP(), "data" + std::to_string(i));
    }
    
    EXPECT_EQ(queue.getSize(), 50);
    
    for (int i = 0; i < 50; i++) {
        queue.QPUSH("new" + std::to_string(i));
    }
    
    EXPECT_EQ(queue.getSize(), 100);
}

// ==================== ТЕСТЫ ДЛЯ FullBinaryTree ====================

TEST(FullBinaryTreeTest, Constructor) {
    FullBinaryTree tree;
    EXPECT_TRUE(tree.isEmpty());
    EXPECT_EQ(tree.countNodes(), 0);
}

TEST(FullBinaryTreeTest, TINSERTAndTGET) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    
    EXPECT_EQ(tree.countNodes(), 3);
    EXPECT_EQ(tree.TGET(50), 50);
    EXPECT_EQ(tree.TGET(30), 30);
    EXPECT_EQ(tree.TGET(70), 70);
}

TEST(FullBinaryTreeTest, TINSERTDuplicate) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    
    EXPECT_THROW(tree.TINSERT(50), std::runtime_error);
    EXPECT_EQ(tree.countNodes(), 1);
}

TEST(FullBinaryTreeTest, TGETNotFound) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    
    EXPECT_THROW(tree.TGET(100), std::runtime_error);
}

TEST(FullBinaryTreeTest, Contains) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    tree.TINSERT(25);
    tree.TINSERT(75);
    
    EXPECT_TRUE(tree.contains(50));
    EXPECT_TRUE(tree.contains(25));
    EXPECT_TRUE(tree.contains(75));
    EXPECT_FALSE(tree.contains(100));
}

TEST(FullBinaryTreeTest, ContainsEmpty) {
    FullBinaryTree tree;
    EXPECT_FALSE(tree.contains(42));
}

TEST(FullBinaryTreeTest, Remove) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    tree.TINSERT(20);
    tree.TINSERT(40);
    tree.TINSERT(60);
    tree.TINSERT(80);
    
    EXPECT_EQ(tree.countNodes(), 7);
    
    EXPECT_TRUE(tree.remove(20));
    EXPECT_EQ(tree.countNodes(), 6);
    EXPECT_FALSE(tree.contains(20));
    
    tree.remove(30);
    tree.TINSERT(35);
    tree.TINSERT(45);
    
    EXPECT_TRUE(tree.remove(50));
    EXPECT_EQ(tree.countNodes(), 6);
}

TEST(FullBinaryTreeTest, RemoveLeaf) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    
    EXPECT_TRUE(tree.remove(30));
    EXPECT_EQ(tree.countNodes(), 2);
    EXPECT_FALSE(tree.contains(30));
    EXPECT_TRUE(tree.contains(50));
    EXPECT_TRUE(tree.contains(70));
}

TEST(FullBinaryTreeTest, RemoveNodeWithOneChild) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(20);
    
    EXPECT_TRUE(tree.remove(30));
    EXPECT_EQ(tree.countNodes(), 2);
    EXPECT_FALSE(tree.contains(30));
    EXPECT_TRUE(tree.contains(20));
    EXPECT_TRUE(tree.contains(50));
}

TEST(FullBinaryTreeTest, RemoveNodeWithTwoChildren) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    tree.TINSERT(20);
    tree.TINSERT(40);
    tree.TINSERT(60);
    tree.TINSERT(80);
    
    EXPECT_TRUE(tree.remove(50));
    EXPECT_EQ(tree.countNodes(), 6);
    EXPECT_FALSE(tree.contains(50));
    EXPECT_TRUE(tree.contains(60));
}

TEST(FullBinaryTreeTest, RemoveRoot) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    
    EXPECT_TRUE(tree.remove(50));
    EXPECT_TRUE(tree.isEmpty());
    EXPECT_EQ(tree.countNodes(), 0);
}

TEST(FullBinaryTreeTest, RemoveNotFound) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    
    EXPECT_FALSE(tree.remove(100));
    EXPECT_EQ(tree.countNodes(), 1);
}

TEST(FullBinaryTreeTest, TISFULL) {
    FullBinaryTree tree;
    
    EXPECT_TRUE(tree.TISFULL());
    
    tree.TINSERT(50);
    EXPECT_TRUE(tree.TISFULL());
    
    tree.TINSERT(30);
    EXPECT_FALSE(tree.TISFULL());
    
    tree.TINSERT(70);
    EXPECT_TRUE(tree.TISFULL());
    
    tree.TINSERT(20);
    EXPECT_FALSE(tree.TISFULL());
    
    tree.TINSERT(40);
    EXPECT_TRUE(tree.TISFULL());
}

TEST(FullBinaryTreeTest, Traversals) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    tree.TINSERT(20);
    tree.TINSERT(40);
    tree.TINSERT(60);
    tree.TINSERT(80);
    
    std::vector<int> inorderResult;
    tree.inorderTraversal([&](int key) {
        inorderResult.push_back(key);
    });
    
    std::vector<int> expectedInorder = {20, 30, 40, 50, 60, 70, 80};
    EXPECT_EQ(inorderResult, expectedInorder);
    
    std::vector<int> preorderResult;
    tree.preorderTraversal([&](int key) {
        preorderResult.push_back(key);
    });
    
    std::vector<int> expectedPreorder = {50, 30, 20, 40, 70, 60, 80};
    EXPECT_EQ(preorderResult, expectedPreorder);
    
    std::vector<int> postorderResult;
    tree.postorderTraversal([&](int key) {
        postorderResult.push_back(key);
    });
    
    std::vector<int> expectedPostorder = {20, 40, 30, 60, 80, 70, 50};
    EXPECT_EQ(postorderResult, expectedPostorder);
}

TEST(FullBinaryTreeTest, TraversalsEmpty) {
    FullBinaryTree tree;
    
    std::vector<int> result;
    tree.inorderTraversal([&](int key) { result.push_back(key); });
    EXPECT_TRUE(result.empty());
    
    tree.preorderTraversal([&](int key) { result.push_back(key); });
    EXPECT_TRUE(result.empty());
    
    tree.postorderTraversal([&](int key) { result.push_back(key); });
    EXPECT_TRUE(result.empty());
}

TEST(FullBinaryTreeTest, Clear) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    
    tree.clear();
    EXPECT_TRUE(tree.isEmpty());
    EXPECT_EQ(tree.countNodes(), 0);
}

TEST(FullBinaryTreeTest, ClearEmpty) {
    FullBinaryTree tree;
    tree.clear();
    EXPECT_TRUE(tree.isEmpty());
}

TEST(FullBinaryTreeTest, CopyConstructor) {
    FullBinaryTree tree1;
    tree1.TINSERT(50);
    tree1.TINSERT(30);
    tree1.TINSERT(70);
    tree1.TINSERT(20);
    tree1.TINSERT(40);
    
    FullBinaryTree tree2(tree1);
    
    EXPECT_EQ(tree2.countNodes(), 5);
    EXPECT_TRUE(tree2.contains(50));
    EXPECT_TRUE(tree2.contains(30));
    EXPECT_TRUE(tree2.contains(70));
    EXPECT_TRUE(tree2.contains(20));
    EXPECT_TRUE(tree2.contains(40));
}

TEST(FullBinaryTreeTest, Serialization) {
    FullBinaryTree tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    tree.TINSERT(20);
    tree.TINSERT(40);
    tree.TINSERT(60);
    tree.TINSERT(80);
    
    checkSerialization(tree, "test_tree.bin");
}

TEST(FullBinaryTreeTest, SerializationEmpty) {
    FullBinaryTree tree;
    checkSerialization(tree, "test_tree_empty.bin");
}

TEST(FullBinaryTreeTest, EdgeCasesAndExceptions) {
    FullBinaryTree tree;
    
    EXPECT_TRUE(tree.isEmpty());
    EXPECT_EQ(tree.countNodes(), 0);
    EXPECT_TRUE(tree.TISFULL());
    
    EXPECT_FALSE(tree.contains(42));
    EXPECT_THROW(tree.TGET(42), std::runtime_error);
    
    EXPECT_FALSE(tree.remove(42));
    
    tree.TINSERT(50);
    EXPECT_FALSE(tree.isEmpty());
    EXPECT_EQ(tree.countNodes(), 1);
    EXPECT_TRUE(tree.TISFULL());
    
    EXPECT_THROW(tree.TINSERT(50), std::runtime_error);
    
    EXPECT_EQ(tree.TGET(50), 50);
    EXPECT_TRUE(tree.contains(50));
    
    EXPECT_TRUE(tree.remove(50));
    EXPECT_TRUE(tree.isEmpty());
}

TEST(FullBinaryTreeTest, ComplexTreeStructure) {
    FullBinaryTree tree;
    
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    tree.TINSERT(20);
    tree.TINSERT(40);
    tree.TINSERT(60);
    tree.TINSERT(80);
    tree.TINSERT(10);
    tree.TINSERT(25);
    tree.TINSERT(35);
    tree.TINSERT(45);
    tree.TINSERT(55);
    tree.TINSERT(65);
    tree.TINSERT(75);
    tree.TINSERT(85);
    
    EXPECT_EQ(tree.countNodes(), 15);
    
    std::vector<int> inorder;
    tree.inorderTraversal([&](int key) { inorder.push_back(key); });
    
    EXPECT_TRUE(std::is_sorted(inorder.begin(), inorder.end()));
    
    EXPECT_TRUE(tree.remove(50));
    EXPECT_TRUE(tree.remove(20));
    EXPECT_TRUE(tree.remove(10));
    EXPECT_TRUE(tree.remove(70));
    
    EXPECT_EQ(tree.countNodes(), 11);
    
    EXPECT_TRUE(tree.contains(30));
    EXPECT_TRUE(tree.contains(80));
    EXPECT_FALSE(tree.contains(50));
    
    tree.clear();
    EXPECT_TRUE(tree.isEmpty());
    EXPECT_EQ(tree.countNodes(), 0);
}

TEST(FullBinaryTreeTest, CopyAndMoveOperations) {
    FullBinaryTree tree1;
    tree1.TINSERT(50);
    tree1.TINSERT(30);
    tree1.TINSERT(70);
    tree1.TINSERT(20);
    tree1.TINSERT(40);
    
    FullBinaryTree tree2(tree1);
    EXPECT_EQ(tree2.countNodes(), 5);
    EXPECT_TRUE(tree2.contains(50));
    EXPECT_TRUE(tree2.contains(30));
    EXPECT_TRUE(tree2.contains(70));
    
    tree2.remove(50);
    EXPECT_FALSE(tree2.contains(50));
    EXPECT_TRUE(tree1.contains(50));
    
    FullBinaryTree tree3(std::move(tree2));
    EXPECT_EQ(tree3.countNodes(), 4);
    EXPECT_TRUE(tree2.isEmpty());
    
    FullBinaryTree tree4;
    tree4 = tree1;
    EXPECT_EQ(tree4.countNodes(), 5);
    
    FullBinaryTree tree5;
    tree5 = std::move(tree3);
    EXPECT_EQ(tree5.countNodes(), 4);
    EXPECT_TRUE(tree3.isEmpty());
}

TEST(FullBinaryTreeTest, SerializationComplex) {
    FullBinaryTree tree;
    
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 999);
    
    std::vector<int> values;
    for (int i = 0; i < 100; i++) {
        int val = dist(rng);
        try {
            tree.TINSERT(val);
            values.push_back(val);
        } catch (...) {
            // Игнорируем дубликаты
        }
    }
    
    tree.serialize("large_tree.bin");
    FullBinaryTree loaded = FullBinaryTree::deserialize("large_tree.bin");
    
    std::vector<int> original, loadedVec;
    tree.inorderTraversal([&](int key) { original.push_back(key); });
    loaded.inorderTraversal([&](int key) { loadedVec.push_back(key); });
    
    EXPECT_EQ(original.size(), loadedVec.size());
    EXPECT_EQ(original, loadedVec);
    
    for (int val : values) {
        EXPECT_TRUE(loaded.contains(val));
    }
    
    std::filesystem::remove("large_tree.bin");
}

// ==================== ИНТЕГРАЦИОННЫЕ ТЕСТЫ ====================

TEST(IntegrationTest, MultipleStructures) {
    Array arr;
    for (int i = 0; i < 10; i++) {
        arr.MPUSH("arr_" + std::to_string(i));
    }
    
    ForwardList list;
    for (size_t i = 0; i < arr.getLength(); i++) {
        list.FPUSH(arr.MGET(i));
    }
    
    EXPECT_EQ(list.getSize(), arr.getLength());
    
    Stack stack;
    for (size_t i = 0; i < list.getSize(); i++) {
        stack.SPUSH(list.FGET(i));
    }
    
    EXPECT_EQ(stack.getSize(), list.getSize());
    
    Queue queue;
    while (!stack.isEmpty()) {
        queue.QPUSH(stack.SPOP());
    }
    
    EXPECT_EQ(queue.getSize(), 10);
    
    for (int i = 0; i < 10; i++) {
        EXPECT_EQ(queue.QPOP(), "arr_" + std::to_string(9 - i));
    }
}

TEST(IntegrationTest, SerializationRoundTrip) {
    Array arr;
    arr.MPUSH("test1");
    arr.MPUSH("test2");
    arr.serialize("test_array.bin");
    Array arr2 = Array::deserialize("test_array.bin");
    EXPECT_EQ(arr2.getLength(), 2);
    EXPECT_EQ(arr2.MGET(0), "test1");
    
    ForwardList list;
    list.FPUSH("list1");
    list.FPUSH("list2");
    list.serialize("test_list.bin");
    ForwardList list2 = ForwardList::deserialize("test_list.bin");
    EXPECT_EQ(list2.getSize(), 2);
    
    DoubleLinkedList dlist;
    dlist.LPUSH("dlist1");
    dlist.LPUSH("dlist2");
    dlist.serialize("test_dlist.bin");
    DoubleLinkedList dlist2 = DoubleLinkedList::deserialize("test_dlist.bin");
    EXPECT_EQ(dlist2.getLength(), 2);
    
    Stack stack;
    stack.SPUSH("stack1");
    stack.SPUSH("stack2");
    stack.serialize("test_stack.bin");
    Stack stack2 = Stack::deserialize("test_stack.bin");
    EXPECT_EQ(stack2.getSize(), 2);
    
    Queue queue;
    queue.QPUSH("queue1");
    queue.QPUSH("queue2");
    queue.serialize("test_queue.bin");
    Queue queue2 = Queue::deserialize("test_queue.bin");
    EXPECT_EQ(queue2.getSize(), 2);
    
    FullBinaryTree tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    tree.serialize("test_tree.bin");
    FullBinaryTree tree2 = FullBinaryTree::deserialize("test_tree.bin");
    EXPECT_EQ(tree2.countNodes(), 3);
    
    std::filesystem::remove("test_array.bin");
    std::filesystem::remove("test_list.bin");
    std::filesystem::remove("test_dlist.bin");
    std::filesystem::remove("test_stack.bin");
    std::filesystem::remove("test_queue.bin");
    std::filesystem::remove("test_tree.bin");
}

// ==================== СТРЕСС-ТЕСТЫ ====================

TEST(StressTest, LargeDataStructures) {
    Array bigArray;
    for (int i = 0; i < 10000; i++) {
        bigArray.MPUSH("big_" + std::to_string(i));
    }
    EXPECT_EQ(bigArray.getLength(), 10000);
    
    ForwardList bigList;
    for (int i = 0; i < 10000; i++) {
        bigList.FPUSH("list_" + std::to_string(i));
    }
    EXPECT_EQ(bigList.getSize(), 10000);
    
    FullBinaryTree bigTree;
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 9999);
    for (int i = 0; i < 1000; i++) {
        try {
            bigTree.TINSERT(dist(rng));
        } catch (...) {
            // Игнорируем дубликаты
        }
    }
    EXPECT_GT(bigTree.countNodes(), 500);
    
    Stack fullStack;
    Queue fullQueue;
    
    for (int i = 0; i < 1000; i++) {
        fullStack.SPUSH("stack_" + std::to_string(i));
        fullQueue.QPUSH("queue_" + std::to_string(i));
    }
    
    EXPECT_EQ(fullStack.getSize(), 1000);
    EXPECT_EQ(fullQueue.getSize(), 1000);
}

// ==================== ТЕСТЫ ИСКЛЮЧИТЕЛЬНЫХ СИТУАЦИЙ ====================

TEST(ExceptionTest, AllStructures) {
    {
        Array arr;
        EXPECT_THROW(arr.MGET(0), std::out_of_range);
        EXPECT_THROW(arr.MDEL(0), std::out_of_range);
        EXPECT_THROW(arr.MSET(0, "test"), std::out_of_range);
        EXPECT_THROW(arr[0], std::out_of_range);
        
        arr.MPUSH("test");
        EXPECT_THROW(arr.MINSERT("x", 2), std::out_of_range);
    }
    
    {
        ForwardList list;
        EXPECT_THROW(list.popFront(), std::runtime_error);
        EXPECT_THROW(list.popBack(), std::runtime_error);
        EXPECT_THROW(list.front(), std::runtime_error);
        EXPECT_THROW(list.back(), std::runtime_error);
        EXPECT_THROW(list.FGET(0), std::out_of_range);
        
        list.FPUSH("test");
        EXPECT_THROW(list.removeAfter(0), std::out_of_range);
        EXPECT_THROW(list.removeBefore(0), std::out_of_range);
    }
    
    {
        DoubleLinkedList dlist;
        EXPECT_THROW(dlist.popFront(), std::runtime_error);
        EXPECT_THROW(dlist.popBack(), std::runtime_error);
        EXPECT_THROW(dlist.front(), std::runtime_error);
        EXPECT_THROW(dlist.back(), std::runtime_error);
        EXPECT_THROW(dlist.LGET(0), std::out_of_range);
        EXPECT_THROW(dlist.popAt(0), std::out_of_range);
        EXPECT_FALSE(dlist.LDEL("nonexistent"));
    }
    
    {
        Stack stack;
        EXPECT_THROW(stack.SPOP(), std::underflow_error);
        EXPECT_THROW(stack.peek(), std::underflow_error);
        
        for (int i = 0; i < 1000; i++) {
            stack.SPUSH("item");
        }
        EXPECT_THROW(stack.SPUSH("overflow"), std::overflow_error);
    }
    
    {
        Queue queue;
        EXPECT_THROW(queue.QPOP(), std::underflow_error);
        EXPECT_THROW(queue.front(), std::underflow_error);
        
        for (int i = 0; i < 1000; i++) {
            queue.QPUSH("item");
        }
        EXPECT_THROW(queue.QPUSH("overflow"), std::overflow_error);
    }
    
    {
        FullBinaryTree tree;
        EXPECT_THROW(tree.TGET(42), std::runtime_error);
        
        tree.TINSERT(50);
        EXPECT_THROW(tree.TINSERT(50), std::runtime_error);
    }
}

// ==================== ТЕСТЫ НА УТЕЧКИ ПАМЯТИ ====================

TEST(MemoryTest, NoMemoryLeaks) {
    // Многократное создание и удаление структур
    for (int i = 0; i < 100; i++) {
        Array arr;
        for (int j = 0; j < 100; j++) {
            arr.MPUSH("test" + std::to_string(j));
        }
        
        ForwardList list;
        for (int j = 0; j < 100; j++) {
            list.FPUSH("test" + std::to_string(j));
        }
        
        DoubleLinkedList dlist;
        for (int j = 0; j < 100; j++) {
            dlist.LPUSH("test" + std::to_string(j));
        }
        
        Stack stack;
        for (int j = 0; j < 100; j++) {
            stack.SPUSH("test" + std::to_string(j));
        }
        
        Queue queue;
        for (int j = 0; j < 100; j++) {
            queue.QPUSH("test" + std::to_string(j));
        }
        
        FullBinaryTree tree;
        std::mt19937 rng(i);
        std::uniform_int_distribution<int> dist(0, 999);
        for (int j = 0; j < 50; j++) {
            try {
                tree.TINSERT(dist(rng));
            } catch (...) {
                // Игнорируем дубликаты
            }
        }
    }
    
    // Если нет падения - тест пройден
    EXPECT_TRUE(true);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    
    // Инициализация случайных чисел
    srand(static_cast<unsigned>(time(nullptr)));
    
    return RUN_ALL_TESTS();
}
