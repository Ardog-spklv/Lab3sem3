#include <gtest/gtest.h>
#include "MyArray.hpp"
#include <stdexcept>

TEST(MyArray, EmptyOnCreate) {
    MyArray a;
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.length(), 0);
}

TEST(MyArray, PushBackAndGet) {
    MyArray a;
    a.push_back("1"); a.push_back("2");
    EXPECT_EQ(a.length(), 2);
    EXPECT_EQ(a.get(0), "1");
    EXPECT_EQ(a.get(1), "2");
}

TEST(MyArray, InsertAt) {
    MyArray a;
    a.push_back("a"); a.push_back("c");
    a.insert_at(1, "b");
    EXPECT_EQ(a.length(), 3);
    EXPECT_EQ(a.get(1), "b");
    a.insert_at(0, "z");
    EXPECT_EQ(a.get(0), "z");
    a.insert_at(a.length(), "tail");
    EXPECT_EQ(a.get(a.length() - 1), "tail");
    EXPECT_THROW(a.insert_at(-1, "x"), std::out_of_range);
    EXPECT_THROW(a.insert_at(99, "x"), std::out_of_range);
}

TEST(MyArray, RemoveAt) {
    MyArray a;
    a.push_back("a"); a.push_back("b"); a.push_back("c");
    a.remove_at(1);
    EXPECT_EQ(a.length(), 2);
    EXPECT_EQ(a.get(1), "c");
    a.remove_at(0); a.remove_at(0);
    EXPECT_TRUE(a.empty());
    EXPECT_THROW(a.remove_at(0), std::out_of_range);
}

TEST(MyArray, RemoveByValue) {
    MyArray a;
    a.push_back("a"); a.push_back("b"); a.push_back("a");
    a.remove_by_value("a");
    EXPECT_EQ(a.length(), 2);
    a.remove_by_value("zzz");
    EXPECT_EQ(a.length(), 2);
}

TEST(MyArray, UpdateAt) {
    MyArray a;
    a.push_back("a");
    a.update_at(0, "z");
    EXPECT_EQ(a.get(0), "z");
    EXPECT_THROW(a.update_at(5, "x"), std::out_of_range);
}

TEST(MyArray, GetOutOfRange) {
    MyArray a;
    a.push_back("a");
    EXPECT_THROW(a.get(-1), std::out_of_range);
    EXPECT_THROW(a.get(5), std::out_of_range);
}

TEST(MyArray, SetFromArray) {
    MyArray a;
    std::string arr[] = {"x", "y", "z"};
    a.set_from_array(arr, 3);
    EXPECT_EQ(a.length(), 3);
    EXPECT_EQ(a.get(0), "x");
    EXPECT_EQ(a.get(2), "z");
}

TEST(MyArray, ManyPushes) {
    MyArray a;
    for (int i = 0; i < 1000; ++i) a.push_back(std::to_string(i));
    EXPECT_EQ(a.length(), 1000);
    EXPECT_EQ(a.get(999), "999");
}

TEST(MyArray, PrintSmoke) {
    MyArray a;
    a.push_back("hi");
    testing::internal::CaptureStdout();
    a.print();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("hi"), std::string::npos);
}
