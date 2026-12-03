#include <gtest/gtest.h>
#include "DoublyList.hpp"
#include <stdexcept>

TEST(Doubly, EmptyOnCreate) {
    DoublyList l;
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.getSize(), 0);
    EXPECT_EQ(l.get_back(), "");
    EXPECT_FALSE(l.find("x"));
}

TEST(Doubly, PushFrontBack) {
    DoublyList l;
    l.push_front("B");
    l.push_front("A");
    l.push_back("C");
    l.push_back("D");
    auto d = l.getData();
    ASSERT_EQ(d.size(), 4u);
    EXPECT_EQ(d[0], "A");
    EXPECT_EQ(d[1], "B");
    EXPECT_EQ(d[2], "C");
    EXPECT_EQ(d[3], "D");
    EXPECT_EQ(l.get_back(), "D");
}

TEST(Doubly, InsertBeforeAfterAt) {
    DoublyList l;
    l.push_back("A");
    l.push_back("C");
    l.insert_before_at(1, "B");   // A B C
    l.insert_after_at(2, "D");    // A B C D
    l.insert_before_at(0, "Z");   // Z A B C D
    auto d = l.getData();
    ASSERT_EQ(d.size(), 5u);
    EXPECT_EQ(d[0], "Z");
    EXPECT_EQ(d[1], "A");
    EXPECT_EQ(d[2], "B");
    EXPECT_EQ(d[3], "C");
    EXPECT_EQ(d[4], "D");
}

TEST(Doubly, InsertAtOutOfRange) {
    DoublyList l;
    l.push_back("A");
    EXPECT_THROW(l.insert_before_at(-1, "x"), std::out_of_range);
    EXPECT_THROW(l.insert_before_at(5, "x"), std::out_of_range);
    EXPECT_THROW(l.insert_after_at(-1, "x"), std::out_of_range);
    EXPECT_THROW(l.insert_after_at(1, "x"), std::out_of_range);
}

TEST(Doubly, InsertBeforeAfterValue) {
    DoublyList l;
    l.push_back("B");
    l.push_back("D");
    l.insert_before_value("B", "A"); // A B D
    l.insert_after_value("D", "E");  // A B D E
    auto d = l.getData();
    ASSERT_EQ(d.size(), 4u);
    EXPECT_EQ(d[0], "A");
    EXPECT_EQ(d[1], "B");
    EXPECT_EQ(d[2], "D");
    EXPECT_EQ(d[3], "E");
    l.insert_before_value("zzz", "x");
    l.insert_after_value("zzz", "y");
    EXPECT_EQ(l.getSize(), 4);
}

TEST(Doubly, PopFrontBack) {
    DoublyList l;
    l.push_back("A");
    l.push_back("B");
    l.push_back("C");
    l.pop_front();
    l.pop_back();
    auto d = l.getData();
    ASSERT_EQ(d.size(), 1u);
    EXPECT_EQ(d[0], "B");
    l.pop_front();
    EXPECT_TRUE(l.empty());
    l.pop_front();
    l.pop_back();
}

TEST(Doubly, RemoveAt) {
    DoublyList l;
    l.push_back("A"); l.push_back("B"); l.push_back("C");
    l.remove_at(1);
    auto d = l.getData();
    ASSERT_EQ(d.size(), 2u);
    EXPECT_EQ(d[0], "A");
    EXPECT_EQ(d[1], "C");
    l.remove_at(0); l.remove_at(0);
    EXPECT_TRUE(l.empty());
    EXPECT_THROW(l.remove_at(0), std::out_of_range);
}

TEST(Doubly, RemoveByValue) {
    DoublyList l;
    l.push_back("A"); l.push_back("B"); l.push_back("A");
    l.remove_by_value("A");
    EXPECT_EQ(l.getSize(), 2);
    l.remove_by_value("zzz");
    EXPECT_EQ(l.getSize(), 2);
}

TEST(Doubly, RemoveAllByValue) {
    DoublyList l;
    l.push_back("A"); l.push_back("B"); l.push_back("A"); l.push_back("C");
    l.remove_all_by_value("A");
    auto d = l.getData();
    ASSERT_EQ(d.size(), 2u);
    EXPECT_EQ(d[0], "B");
    EXPECT_EQ(d[1], "C");
}

TEST(Doubly, RemoveBeforeAfterValue) {
    DoublyList l;
    l.push_back("A"); l.push_back("B"); l.push_back("C");
    l.remove_before_value("B");   // B C
    l.remove_after_value("B");    // B
    auto d = l.getData();
    ASSERT_EQ(d.size(), 1u);
    EXPECT_EQ(d[0], "B");
    l.remove_before_value("B");
    l.remove_after_value("B");
    l.remove_before_value("zzz");
    l.remove_after_value("zzz");
    EXPECT_EQ(l.getSize(), 1);
}

TEST(Doubly, FindAndGetBack) {
    DoublyList l;
    l.push_back("x"); l.push_back("y");
    EXPECT_TRUE(l.find("x"));
    EXPECT_TRUE(l.find("y"));
    EXPECT_FALSE(l.find("z"));
    EXPECT_EQ(l.get_back(), "y");
}

TEST(Doubly, SetData) {
    DoublyList l;
    l.setData({"a", "b", "c"});
    auto d = l.getData();
    ASSERT_EQ(d.size(), 3u);
    EXPECT_EQ(d[0], "a");
    EXPECT_EQ(d[2], "c");
    l.setData({});
    EXPECT_TRUE(l.empty());
}

TEST(Doubly, PrintSmoke) {
    DoublyList l;
    l.push_back("hello");
    l.push_back("world");
    testing::internal::CaptureStdout();
    l.print();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("hello"), std::string::npos);
    EXPECT_NE(out.find("world"), std::string::npos);
    EXPECT_NE(out.find("NULL"), std::string::npos);
}

TEST(Doubly, DuplicatesEmptyStrings) {
    DoublyList l;
    l.push_back(""); l.push_back("A"); l.push_back("");
    EXPECT_EQ(l.getSize(), 3);
    EXPECT_TRUE(l.find(""));
    l.remove_all_by_value("");
    EXPECT_EQ(l.getSize(), 1);
    EXPECT_EQ(l.getData()[0], "A");
}

TEST(Doubly, CoverMiddleOperations) {
    DoublyList l;

    l.push_back("A");
    l.push_back("C");
    l.insert_after_at(0, "B"); 
    auto d = l.getData();
    ASSERT_EQ(d.size(), 3u);
    EXPECT_EQ(d[1], "B");

    l.insert_after_at(2, "D"); 
    d = l.getData();
    ASSERT_EQ(d.size(), 4u);
    EXPECT_EQ(d[3], "D");

    l.insert_before_value("C", "X"); 
    d = l.getData();
    ASSERT_EQ(d[2], "X");

   
    l.insert_after_value("B", "Y"); 
    d = l.getData();
    ASSERT_EQ(d[2], "Y");

   
    l.remove_by_value("X"); 
    d = l.getData();
    ASSERT_EQ(d.size(), 5u);
    EXPECT_FALSE(l.find("X"));
    EXPECT_EQ(d[2], "Y");
    EXPECT_EQ(d[3], "C");
}

TEST(Doubly, TextSerialization) {
    DoublyList l;
    l.push_back("One");
    l.push_back("Two");
    l.push_back("Three");
    l.saveText("test_doubly.txt");

    DoublyList l2;
    l2.push_back("Junk"); // Проверяем, что старые данные зачистятся
    l2.loadText("test_doubly.txt");

    EXPECT_EQ(l2.getSize(), 3);
    EXPECT_EQ(l2.getData()[0], "One");
    EXPECT_EQ(l2.getData()[1], "Two");
    EXPECT_EQ(l2.getData()[2], "Three");
    std::remove("test_doubly.txt");
}

TEST(Doubly, TextSerializationEmpty) {
    DoublyList l;
    l.saveText("test_doubly_empty.txt");
    DoublyList l2;
    l2.push_back("Data");
    l2.loadText("test_doubly_empty.txt");
    EXPECT_TRUE(l2.empty());
    std::remove("test_doubly_empty.txt");
}
