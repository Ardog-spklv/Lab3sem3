#ifndef AVLTREE_HPP
#define AVLTREE_HPP
#include <iostream>
#include <fstream>

class AVLTree {
private:
    struct Node {
        int key;
        Node* left;
        Node* right;
        int height;
        Node(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
    };
    Node* root;

    int height(Node* n) const;
    int bf(Node* n) const;
    void upd(Node* n);
    Node* rotRight(Node* y);
    Node* rotLeft(Node* x);
    Node* balance(Node* n);
    Node* insert(Node* n, int key);
    Node* remove(Node* n, int key);
    Node* minNode(Node* n) const;
    bool search(Node* n, int key) const;
    void inorder(Node* n) const;
    void clear(Node* n);
    bool isBalanced(Node* n) const;
    int countNodes(Node* n) const;

    // Вспомогательные для сериализации
    void saveBinaryHelper(Node* n, std::ofstream& out) const;
    Node* loadBinaryHelper(std::ifstream& in);

public:
    AVLTree();
    ~AVLTree();
    void insert(int key);
    void remove(int key);
    bool find(int key) const;
    void print() const;
    bool checkBalance() const { return isBalanced(root); }
    bool empty() const { return root == nullptr; }
    int getSize() const;
    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);
};
#endif
