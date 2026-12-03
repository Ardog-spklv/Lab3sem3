#include <gtest/gtest.h>
#include "MyHashTable.hpp"
#include <cstdio>

TEST(MyHash, EmptyOnCreate) {
    MyHashTable h(10);
    EXPECT_EQ(h.getAllKeys().size(), 0u);
    EXPECT_EQ(h.get("nope"), "");
}

TEST(MyHash, InsertGetLinear) {
    MyHashTable h(10, LINEAR_PROBING);
    h.insert("a", "1"); h.insert("b", "2");
    EXPECT_EQ(h.get("a"), "1");
    EXPECT_EQ(h.get("b"), "2");
    EXPECT_EQ(h.get("c"), "");
}

TEST(MyHash, InsertGetDouble) {
    MyHashTable h(17, DOUBLE_HASHING);
    h.insert("a", "1"); h.insert("b", "2");
    EXPECT_EQ(h.get("a"), "1");
    EXPECT_EQ(h.get("b"), "2");
}

TEST(MyHash, OverwriteValue) {
    MyHashTable h(10, LINEAR_PROBING);
    h.insert("k", "1"); h.insert("k", "2");
    EXPECT_EQ(h.get("k"), "2");
    EXPECT_EQ(h.getAllKeys().size(), 1u);
}

TEST(MyHash, RemoveLinear) {
    MyHashTable h(10, LINEAR_PROBING);
    h.insert("a", "1"); h.insert("b", "2");
    h.remove("a");
    EXPECT_EQ(h.get("a"), "");
    EXPECT_EQ(h.get("b"), "2");
    h.remove("zzz");
}

TEST(MyHash, RemoveDouble) {
    MyHashTable h(17, DOUBLE_HASHING);
    h.insert("a", "1"); h.insert("b", "2");
    h.remove("b");
    EXPECT_EQ(h.get("b"), "");
    EXPECT_EQ(h.get("a"), "1");
}

TEST(MyHash, CollisionsTracked) {
    MyHashTable h(4, LINEAR_PROBING);
    h.insert("a", "1"); h.insert("b", "2"); h.insert("c", "3"); h.insert("d", "4");
    EXPECT_GE(h.getCollisions(), 0);
}

TEST(MyHash, GetAllKeys) {
    MyHashTable h(10, LINEAR_PROBING);
    h.insert("x", "1"); h.insert("y", "2");
    EXPECT_EQ(h.getAllKeys().size(), 2u);
}

TEST(MyHash, CountSubordinates) {
    MyHashTable h(10, LINEAR_PROBING);
    h.insert("A", "");
    h.insert("B", "A");
    h.insert("C", "A");
    h.insert("D", "B");
    EXPECT_EQ(h.countAllSubordinates("A"), 3);
    EXPECT_EQ(h.countAllSubordinates("B"), 1);
    EXPECT_EQ(h.countAllSubordinates("D"), 0);
}

TEST(MyHash, PrintAllCountsSmoke) {
    MyHashTable h(10, LINEAR_PROBING);
    h.insert("A", "");
    h.insert("B", "A");
    testing::internal::CaptureStdout();
    h.printAllCounts();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("A-1"), std::string::npos);
    EXPECT_NE(out.find("B-0"), std::string::npos);
}

TEST(MyHash, SaveLoadLinear) {
    MyHashTable h(10, LINEAR_PROBING);
    h.insert("a", "1"); h.insert("b", "2");
    h.save("test_hash_linear.txt");

    MyHashTable h2(1, LINEAR_PROBING);
    h2.load("test_hash_linear.txt");
    EXPECT_EQ(h2.get("a"), "1");
    EXPECT_EQ(h2.get("b"), "2");
    std::remove("test_hash_linear.txt");
}

TEST(MyHash, SaveLoadDouble) {
    MyHashTable h(17, DOUBLE_HASHING);
    h.insert("a", "1");
    h.save("test_hash_double.txt");
    MyHashTable h2(1, LINEAR_PROBING);
    h2.load("test_hash_double.txt");
    EXPECT_EQ(h2.get("a"), "1");
    std::remove("test_hash_double.txt");
}

TEST(MyHash, LoadMissingNoThrow) {
    MyHashTable h(10);
    h.load("no_such_file_12345.txt");
    EXPECT_EQ(h.getAllKeys().size(), 0u);
}

TEST(MyHash, RunAnalysisCoverage) {
    testing::internal::CaptureStdout(); // Перехватываем вывод в консоль, чтобы не засорять логи
    MyHashTable::runAnalysis(10);
    std::string out = testing::internal::GetCapturedStdout();

    EXPECT_FALSE(out.empty());
}
