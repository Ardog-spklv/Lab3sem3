#include "Huffman.hpp"
#include <sstream>
#include <stdexcept>
#include <algorithm>

Huffman::Huffman() : root(nullptr) {}
Huffman::~Huffman() { clear(root); }

void Huffman::clear(HuffNode* node) {
    if (!node) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

void Huffman::buildCodes(HuffNode* node, std::string code) {
    if (!node) return;
    if (!node->left && !node->right) {
        chars.push_back(std::string(1, node->ch));
        codes.push_back(code);
        return;
    }
    buildCodes(node->left, code + "0");
    buildCodes(node->right, code + "1");
}

void Huffman::buildTree(const std::string& text) {
    clear(root); root = nullptr;

    chars = MyArray();
    codes = MyArray();

    // ДОБАВЛЕНО: защита от пустой строки
    if (text.empty()) return;

    MyArray unique_chars;
    MyArray freqs;

    for (char c : text) {
        bool found = false;
        for (int i = 0; i < unique_chars.length(); ++i) {
            if (unique_chars.get(i)[0] == c) {
                int f = std::stoi(freqs.get(i)) + 1;
                freqs.update_at(i, std::to_string(f));
                found = true;
                break;
            }
        }
        if (!found) {
            unique_chars.push_back(std::string(1, c));
            freqs.push_back("1");
        }
    }

    MyArray nodes;
    for (int i = 0; i < unique_chars.length(); ++i) {
        HuffNode* n = new HuffNode(unique_chars.get(i)[0], std::stoi(freqs.get(i)));
        nodes.push_back(std::to_string((long long)n));
    }

    if (nodes.length() == 1) {
        HuffNode* single = (HuffNode*)(std::stoll(nodes.get(0)));
        root = new HuffNode(single->freq, single, nullptr);
    } else {
        while (nodes.length() > 1) {
            int min1_idx = 0, min2_idx = 1;
            int min1_freq = ((HuffNode*)(std::stoll(nodes.get(0))))->freq;
            int min2_freq = ((HuffNode*)(std::stoll(nodes.get(1))))->freq;

            if (min1_freq > min2_freq) {
                std::swap(min1_idx, min2_idx);
                std::swap(min1_freq, min2_freq);
            }

            for (int i = 2; i < nodes.length(); ++i) {
                int f = ((HuffNode*)(std::stoll(nodes.get(i))))->freq;
                if (f < min1_freq) {
                    min2_idx = min1_idx; min2_freq = min1_freq;
                    min1_idx = i; min1_freq = f;
                } else if (f < min2_freq) {
                    min2_idx = i; min2_freq = f;
                }
            }

            HuffNode* left = (HuffNode*)(std::stoll(nodes.get(min1_idx)));
            HuffNode* right = (HuffNode*)(std::stoll(nodes.get(min2_idx)));
            HuffNode* parent = new HuffNode(left->freq + right->freq, left, right);

            int first_del = std::max(min1_idx, min2_idx);
            int second_del = std::min(min1_idx, min2_idx);
            nodes.remove_at(first_del);
            nodes.remove_at(second_del);

            nodes.push_back(std::to_string((long long)parent));
        }
        root = (HuffNode*)(std::stoll(nodes.get(0)));
    }

    buildCodes(root, "");
}

std::string Huffman::encode(const std::string& text) {
    if (!root) return "";
    std::string res = "";
    for (char c : text) {
        for (int i = 0; i < chars.length(); ++i) {
            if (chars.get(i)[0] == c) {
                res += codes.get(i);
                break;
            }
        }
    }
    return res;
}

std::string Huffman::decode(const std::string& encoded) {
    if (!root) return "";
    std::string res = "";
    HuffNode* cur = root;
    for (char bit : encoded) {
        if (bit == '0') cur = cur->left;
        else cur = cur->right;

        if (!cur) return res;  // защита

        if (!cur->left && !cur->right) {
            res += cur->ch;
            cur = root;
        }
    }
    return res;
}

void Huffman::printTable() {
    for (int i = 0; i < chars.length(); ++i) {
        std::cout << "'" << chars.get(i) << "': " << codes.get(i) << "\n";
    }
}
