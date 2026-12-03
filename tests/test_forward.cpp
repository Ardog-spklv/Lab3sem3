#include <gtest/gtest.h>
#include "ForwardList.hpp"
#include <stdexcept>

TEST(Forward, EmptyOnCreate) {
    ForwardList l;
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.getSize(), 0);
    EXPECT_FALSE(l.find("x"));
}

TEST(Forward, PushFrontBack) {
    ForwardList l;
    l.push_front("B"); l.push_front("A"); l.push_back("C");
    auto d = l.getData();
    ASSERT_EQ(d.size(), 3u);
    EXPECT_EQ(d[0], "A"); EXPECT_EQ(d[1], "B"); EXPECT_EQ(d[2], "C");
}

TEST(Forward, InsertBeforeAfterAt) {
    ForwardList l;
    l.push_back("A"); l.push_back("C");
    l.insert_before_at(1, "B");  // A B C
    l.insert_after_at(2, "D");   // A B C D
    l.insert_before_at(0, "Z");  // Z A B C D
    auto d = l.getData();
    ASSERT_EQ(d.size(), 5u);
    EXPECT_EQ(d[0], "Z"); EXPECT_EQ(d[1], "A"); EXPECT_EQ(d[2], "B");
    EXPECT_EQ(d[3], "C"); EXPECT_EQ(d[4], "D");
}

TEST(Forward, InsertAtOutOfRange) {
    ForwardList l;
    l.push_back("A");
    EXPECT_THROW(l.insert_before_at(-1, "x"), std::out_of_range);
    EXPECT_THROW(l.insert_before_at(5, "x"), std::out_of_range);
    EXPECT_THROW(l.insert_after_at(-1, "x"), std::out_of_range);
    EXPECT_THROW(l.insert_after_at(1, "x"), std::out_of_range);
}

TEST(Forward, InsertBeforeAfterValue) {
    ForwardList l;
    l.push_back("B"); l.push_back("D");
    l.insert_before_value("B", "A"); // A B D
    l.insert_after_value("D", "E");  // A B D E
    auto d = l.getData();
    ASSERT_EQ(d.size(), 4u);
    EXPECT_EQ(d[0], "A"); EXPECT_EQ(d[1], "B");
    EXPECT_EQ(d[2], "D"); EXPECT_EQ(d[3], "E");
    l.insert_before_value("zzz", "x");
    l.insert_after_value("zzz", "y");
    EXPECT_EQ(l.getSize(), 4);
}

TEST(Forward, PopFrontBack) {
    ForwardList l;
    l.push_back("A"); l.push_back("B"); l.push_back("C");
    l.pop_front(); l.pop_back();
    auto d = l.getData();
    ASSERT_EQ(d.size(), 1u);
    EXPECT_EQ(d[0], "B");
    l.pop_front();
    EXPECT_TRUE(l.empty());
    l.pop_front();
    l.pop_back();
}

TEST(Forward, RemoveAt) {
    ForwardList l;
    l.push_back("A"); l.push_back("B"); l.push_back("C");
    l.remove_at(1);
    auto d = l.getData();
    ASSERT_EQ(d.size(), 2u);
    EXPECT_EQ(d[0], "A"); EXPECT_EQ(d[1], "C");
    l.remove_at(0); l.remove_at(0);
    EXPECT_THROW(l.remove_at(0), std::out_of_range);
}

TEST(Forward, RemoveByValue) {
    ForwardList l;
    l.push_back("A"); l.push_back("B"); l.push_back("A");
    l.remove_by_value("A");
    EXPECT_EQ(l.getSize(), 2);
    l.remove_by_value("zzz");
    EXPECT_EQ(l.getSize(), 2);
}

TEST(Forward, RemoveAllByValue) {
    ForwardList l;
    l.push_back("A"); l.push_back("B"); l.push_back("A"); l.push_back("A");
    l.remove_all_by_value("A");
    auto d = l.getData();
    ASSERT_EQ(d.size(), 1u);
    EXPECT_EQ(d[0], "B");
}

TEST(Forward, RemoveBeforeAfterValue) {
    ForwardList l;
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

TEST(Forward, SetDataAndFind) {
    ForwardList l;
    l.setData({"x", "y"});
    EXPECT_TRUE(l.find("x"));
    EXPECT_TRUE(l.find("y"));
    EXPECT_FALSE(l.find("z"));
    l.setData({});
    EXPECT_TRUE(l.empty());
}

TEST(Forward, PrintSmoke) {
    ForwardList l;
    l.push_back("hello");
    testing::internal::CaptureStdout();
    l.print();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("hello"), std::string::npos);
    EXPECT_NE(out.find("NULL"), std::string::npos);
}

TEST(Forward, BinarySerialization) {
    ForwardList l;
    l.push_back("a"); l.push_back("b");
    l.saveBinary("test_fwd.bin");

    ForwardList l2;
    l2.push_back("junk");
    l2.loadBinary("test_fwd.bin");

    EXPECT_EQ(l2.getSize(), 2);
    EXPECT_EQ(l2.getData()[0], "a");
    EXPECT_EQ(l2.getData()[1], "b");
    std::remove("test_fwd.bin");
}

TEST(Forward, BinarySerializationEmpty) {
    ForwardList empty;
    empty.saveBinary("test_fwd_empty.bin");
    ForwardList l2;
    l2.push_back("junk");
    l2.loadBinary("test_fwd_empty.bin");
    EXPECT_TRUE(l2.empty());
    std::remove("test_fwd_empty.bin");
}
