#include "AVLTree.hpp"
#include <algorithm>
#include <stdexcept>

int AVLTree::height(Node* n) const { return n ? n->height : 0; }
int AVLTree::bf(Node* n) const { return n ? height(n->left) - height(n->right) : 0; }

void AVLTree::upd(Node* n) {
    if (n) n->height = 1 + std::max(height(n->left), height(n->right));
}

AVLTree::Node* AVLTree::rotRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    upd(y); upd(x);
    return x;
}

AVLTree::Node* AVLTree::rotLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    upd(x); upd(y);
    return y;
}

AVLTree::Node* AVLTree::balance(Node* n) {
    if (!n) return n;
    upd(n);
    int b = bf(n);
    if (b > 1 && bf(n->left) >= 0) return rotRight(n);
    if (b > 1 && bf(n->left) < 0)  { n->left = rotLeft(n->left); return rotRight(n); }
    if (b < -1 && bf(n->right) <= 0) return rotLeft(n);
    if (b < -1 && bf(n->right) > 0) { n->right = rotRight(n->right); return rotLeft(n); }
    return n;
}

AVLTree::Node* AVLTree::insert(Node* n, int key) {
    if (!n) return new Node(key);
    if (key < n->key) n->left = insert(n->left, key);
    else if (key > n->key) n->right = insert(n->right, key);
    else return n;
    return balance(n);
}

AVLTree::Node* AVLTree::minNode(Node* n) const {
    while (n && n->left) n = n->left;
    return n;
}

AVLTree::Node* AVLTree::remove(Node* n, int key) {
    if (!n) return nullptr;
    if (key < n->key) n->left = remove(n->left, key);
    else if (key > n->key) n->right = remove(n->right, key);
    else {
        if (!n->left || !n->right) {
            Node* t = n->left ? n->left : n->right;
            if (!t) { delete n; return nullptr; }
            *n = *t;
            delete t;
        } else {
            Node* t = minNode(n->right);
            n->key = t->key;
            n->right = remove(n->right, t->key);
        }
    }
    return balance(n);
}

bool AVLTree::search(Node* n, int key) const {
    if (!n) return false;
    if (key == n->key) return true;
    if (key < n->key) return search(n->left, key);
    return search(n->right, key);
}

void AVLTree::inorder(Node* n) const {
    if (!n) return;
    inorder(n->left);
    std::cout << n->key << " ";
    inorder(n->right);
}

void AVLTree::clear(Node* n) {
    if (!n) return;
    clear(n->left);
    clear(n->right);
    delete n;
}

bool AVLTree::isBalanced(Node* n) const {
    if (!n) return true;
    int b = bf(n);
    if (b < -1 || b > 1) return false;
    return isBalanced(n->left) && isBalanced(n->right);
}

int AVLTree::countNodes(Node* n) const {
    if (!n) return 0;
    return 1 + countNodes(n->left) + countNodes(n->right);
}

int AVLTree::getSize() const {
    return countNodes(root);
}

AVLTree::AVLTree() : root(nullptr) {}
AVLTree::~AVLTree() { clear(root); }

void AVLTree::insert(int key) { root = insert(root, key); }
void AVLTree::remove(int key) { root = remove(root, key); }
bool AVLTree::find(int key) const { return search(root, key); }

void AVLTree::print() const {
    std::cout << "Tree (inorder): ";
    inorder(root);
    std::cout << "\n";
}

void AVLTree::saveBinaryHelper(Node* n, std::ofstream& out) const {
    if (!n) {
        int marker = -1;
        out.write(reinterpret_cast<const char*>(&marker), sizeof(marker));
        return;
    }
    out.write(reinterpret_cast<const char*>(&n->key), sizeof(n->key));
    saveBinaryHelper(n->left, out);
    saveBinaryHelper(n->right, out);
}

void AVLTree::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out.is_open()) throw std::runtime_error("Cannot open file for binary write");
    saveBinaryHelper(root, out);
    out.close();
}

// Восстановление дерева
AVLTree::Node* AVLTree::loadBinaryHelper(std::ifstream& in) {
    int key;
    if (!in.read(reinterpret_cast<char*>(&key), sizeof(key))) return nullptr;
    if (key == -1) return nullptr; // Дошли до пустого узла

    Node* n = new Node(key);
    n->left = loadBinaryHelper(in);
    n->right = loadBinaryHelper(in);

    upd(n); // Обновляем высоту
    return n;
}

void AVLTree::loadBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open()) throw std::runtime_error("Cannot open file for binary read");

    clear(root); // Очищаем текущее дерево
    root = loadBinaryHelper(in);
    in.close();
}
