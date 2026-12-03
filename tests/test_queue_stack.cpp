#include <gtest/gtest.h>
#include "MyQueue.hpp"
#include "MyStack.hpp"
#include <stdexcept>

TEST(MyQueue, EmptyOnCreate) {
    MyQueue q;
    EXPECT_TRUE(q.empty());
}

TEST(MyQueue, PushPop) {
    MyQueue q;
    q.push("1"); q.push("2");
    EXPECT_EQ(q.pop(), "1");
    EXPECT_EQ(q.pop(), "2");
}

TEST(MyQueue, PopEmptyThrows) {
    MyQueue q;
    EXPECT_THROW(q.pop(), std::runtime_error);
}

TEST(MyQueue, FifoOrder) {
    MyQueue q;
    for (int i = 0; i < 10; ++i) q.push(std::to_string(i));
    for (int i = 0; i < 10; ++i) EXPECT_EQ(q.pop(), std::to_string(i));
}

TEST(MyQueue, PrintSmoke) {
    MyQueue q;
    q.push("q1");
    testing::internal::CaptureStdout();
    q.print();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("q1"), std::string::npos);
}

TEST(MyStack, EmptyOnCreate) {
    MyStack s;
    EXPECT_TRUE(s.empty());
}

TEST(MyStack, PushPop) {
    MyStack s;
    s.push("1"); s.push("2");
    EXPECT_EQ(s.pop(), "2");
    EXPECT_EQ(s.pop(), "1");
}

TEST(MyStack, PopEmptyThrows) {
    MyStack s;
    EXPECT_THROW(s.pop(), std::runtime_error);
}

TEST(MyStack, LifoOrder) {
    MyStack s;
    for (int i = 0; i < 10; ++i) s.push(std::to_string(i));
    for (int i = 9; i >= 0; --i) EXPECT_EQ(s.pop(), std::to_string(i));
}

TEST(MyStack, PrintSmoke) {
    MyStack s;
    s.push("s1");
    testing::internal::CaptureStdout();
    s.print();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("s1"), std::string::npos);
}

// Проверка текстовой сериализации (наследуется от MyArray)
TEST(MyQueue, TextSerialization) {
    MyQueue q;
    q.push("First"); q.push("Second");
    q.saveText("queue.txt");

    MyQueue q2;
    q2.push("Junk");
    q2.loadText("queue.txt");
    EXPECT_EQ(q2.pop(), "First");
    EXPECT_EQ(q2.pop(), "Second");
    EXPECT_TRUE(q2.empty());
    std::remove("queue.txt");
}

TEST(MyStack, TextSerialization) {
    MyStack s;
    s.push("One"); s.push("Two");
    s.saveText("stack.txt");

    MyStack s2;
    s2.loadText("stack.txt");
    EXPECT_EQ(s2.pop(), "Two"); // Стек отдает сверху (LIFO)
    EXPECT_EQ(s2.pop(), "One");
    EXPECT_TRUE(s2.empty());
    std::remove("stack.txt");
}
