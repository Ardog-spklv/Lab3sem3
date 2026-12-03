#ifndef HUFFMAN_HPP
#define HUFFMAN_HPP
#include <string>
#include <iostream>
#include "MyArray.hpp"

struct HuffNode {
    char ch;
    int freq;
    HuffNode* left;
    HuffNode* right;
    HuffNode(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
    HuffNode(int f, HuffNode* l, HuffNode* r) : ch('\0'), freq(f), left(l), right(r) {}
};

class Huffman {
private:
    HuffNode* root;
    MyArray chars;
    MyArray codes;
    void buildCodes(HuffNode* node, std::string code);
    void clear(HuffNode* node);

public:
    Huffman();
    ~Huffman();
    void buildTree(const std::string& text);
    std::string encode(const std::string& text);
    std::string decode(const std::string& encoded);
    void printTable();
};
#endif
