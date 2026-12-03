#include <gtest/gtest.h>
#include "AVLTree.hpp"

TEST(AVL, EmptyOnCreate) {
    AVLTree t;
    EXPECT_TRUE(t.empty());
    EXPECT_TRUE(t.checkBalance());
    EXPECT_FALSE(t.find(1));
}

TEST(AVL, InsertAndFind) {
    AVLTree t;
    t.insert(10); t.insert(5); t.insert(15);
    EXPECT_FALSE(t.empty());
    EXPECT_TRUE(t.find(10));
    EXPECT_TRUE(t.find(5));
    EXPECT_TRUE(t.find(15));
    EXPECT_FALSE(t.find(99));
}

TEST(AVL, DuplicateInsert) {
    AVLTree t;
    t.insert(10); t.insert(10); t.insert(10);
    EXPECT_TRUE(t.find(10));
    EXPECT_TRUE(t.checkBalance());
}

TEST(AVL, RotateRight) {
    AVLTree t;
    t.insert(30); t.insert(20); t.insert(10);
    EXPECT_TRUE(t.checkBalance());
}

TEST(AVL, RotateLeft) {
    AVLTree t;
    t.insert(10); t.insert(20); t.insert(30);
    EXPECT_TRUE(t.checkBalance());
}

TEST(AVL, RotateLR) {
    AVLTree t;
    t.insert(30); t.insert(10); t.insert(20);
    EXPECT_TRUE(t.checkBalance());
}

TEST(AVL, RotateRL) {
    AVLTree t;
    t.insert(10); t.insert(30); t.insert(20);
    EXPECT_TRUE(t.checkBalance());
}

TEST(AVL, SortedInsertBalanced) {
    AVLTree t;
    for (int i = 1; i <= 200; ++i) t.insert(i);
    EXPECT_TRUE(t.checkBalance());
    for (int i = 1; i <= 200; ++i) EXPECT_TRUE(t.find(i));
}

TEST(AVL, RemoveLeaf) {
    AVLTree t;
    t.insert(10); t.insert(5); t.insert(15);
    t.remove(5);
    EXPECT_FALSE(t.find(5));
    EXPECT_TRUE(t.checkBalance());
}

TEST(AVL, RemoveOneChild) {
    AVLTree t;
    t.insert(10); t.insert(5); t.insert(15); t.insert(3);
    t.remove(5);
    EXPECT_FALSE(t.find(5));
    EXPECT_TRUE(t.find(3));
    EXPECT_TRUE(t.checkBalance());
}

TEST(AVL, RemoveTwoChildren) {
    AVLTree t;
    for (int k : {20, 10, 30, 5, 15, 25, 35}) t.insert(k);
    t.remove(20);
    EXPECT_FALSE(t.find(20));
    EXPECT_TRUE(t.checkBalance());
}

TEST(AVL, RemoveNonExistent) {
    AVLTree t;
    t.insert(10);
    t.remove(999);
    EXPECT_TRUE(t.find(10));
}

TEST(AVL, RemoveFromEmpty) {
    AVLTree t;
    t.remove(1);
    EXPECT_TRUE(t.empty());
}

TEST(AVL, RemoveAll) {
    AVLTree t;
    for (int i = 0; i < 50; ++i) t.insert(i);
    for (int i = 0; i < 50; ++i) t.remove(i);
    EXPECT_TRUE(t.empty());
    EXPECT_TRUE(t.checkBalance());
}

TEST(AVL, PrintSmoke) {
    AVLTree t;
    t.insert(2); t.insert(1); t.insert(3);
    testing::internal::CaptureStdout();
    t.print();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("1"), std::string::npos);
    EXPECT_NE(out.find("2"), std::string::npos);
    EXPECT_NE(out.find("3"), std::string::npos);
}

TEST(AVL, BinarySerialization) {
    AVLTree t;
    t.insert(10); t.insert(20); t.insert(5);
    t.saveBinary("test_avl.bin");

    AVLTree t2;
    t2.insert(99); // Заглушка
    t2.loadBinary("test_avl.bin");

    EXPECT_EQ(t2.getSize(), 3u);
    EXPECT_TRUE(t2.find(10));
    EXPECT_TRUE(t2.find(20));
    EXPECT_TRUE(t2.find(5));
    EXPECT_TRUE(t2.checkBalance());
    std::remove("test_avl.bin");
}

TEST(AVL, BinarySerializationEmpty) {
    AVLTree t;
    t.saveBinary("test_avl_empty.bin");
    AVLTree t2;
    t2.insert(1);
    t2.loadBinary("test_avl_empty.bin");
    EXPECT_TRUE(t2.empty());
    std::remove("test_avl_empty.bin");
}
