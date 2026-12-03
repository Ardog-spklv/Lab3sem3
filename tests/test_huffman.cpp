#include <gtest/gtest.h>
#include "Huffman.hpp"

TEST(Huffman, EmptyText) {
    Huffman h;
    h.buildTree("");
    EXPECT_EQ(h.encode(""), "");
    EXPECT_EQ(h.decode(""), "");
}

TEST(Huffman, SingleChar) {
    Huffman h;
    h.buildTree("aaaa");
    std::string enc = h.encode("aaaa");
    EXPECT_EQ(h.decode(enc), "aaaa");
}

TEST(Huffman, RoundTripSimple) {
    Huffman h;
    std::string text = "aabbcc";
    h.buildTree(text);
    EXPECT_EQ(h.decode(h.encode(text)), text);
}

TEST(Huffman, RoundTripWithSpaces) {
    Huffman h;
    std::string text = "hello world\nnew line\t!";
    h.buildTree(text);
    EXPECT_EQ(h.decode(h.encode(text)), text);
}

TEST(Huffman, RoundTripAlphabet) {
    Huffman h;
    std::string text;
    for (char c = 'A'; c <= 'Z'; ++c) text += c;
    for (char c = 'a'; c <= 'z'; ++c) text += c;
    h.buildTree(text);
    EXPECT_EQ(h.decode(h.encode(text)), text);
}

TEST(Huffman, PrintTableSmoke) {
    Huffman h;
    h.buildTree("abc");
    testing::internal::CaptureStdout();
    h.printTable();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("'a'"), std::string::npos);
    EXPECT_NE(out.find("'b'"), std::string::npos);
    EXPECT_NE(out.find("'c'"), std::string::npos);
}

TEST(Huffman, Rebuild) {
    Huffman h;
    h.buildTree("abc");
    h.buildTree("xyz");
    EXPECT_EQ(h.decode(h.encode("xyz")), "xyz");
}
