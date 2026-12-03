// src/MyHashTable.cpp
#include "MyHashTable.hpp"
#include <fstream>
#include <algorithm>
#include <iostream>
#include <chrono>

MyHashTable::MyHashTable(int cap, CollisionMethod m) : capacity(cap), size(0), collisions(0), method(m) {
    if (capacity <= 0) capacity = 100;
    table.resize(capacity);
}

MyHashTable::~MyHashTable() {}

int MyHashTable::hashFunc(const std::string& key) const {
    int hash = 0;
    for (char c : key) hash = (hash * 31 + c) % capacity;
    return hash;
}

int MyHashTable::hash2Func(const std::string& key) const {
    int hash = 0;
    for (char c : key) hash = (hash * 17 + c);
    return 1 + (hash % (capacity - 1));
}

void MyHashTable::insert(const std::string& key, const std::string& value) {
    if (method == LINEAR_PROBING) {
        int idx = hashFunc(key);
        bool collided = false;
        for (int i = 0; i < capacity; ++i) {
            int newIdx = (idx + i) % capacity;
            if (!table[newIdx].occupied) {
                table[newIdx].key = key; table[newIdx].value = value; table[newIdx].occupied = true;
                size++;
                if (collided) collisions++;
                return;
            }
            if (table[newIdx].key == key) { table[newIdx].value = value; return; }
            collided = true;
        }
    }
    else if (method == DOUBLE_HASHING) {
        int h1 = hashFunc(key);
        int h2 = hash2Func(key);
        bool collided = false;
        for (int i = 0; i < capacity; ++i) {
            int newIdx = (h1 + i * h2) % capacity;
            if (!table[newIdx].occupied) {
                table[newIdx].key = key; table[newIdx].value = value; table[newIdx].occupied = true;
                size++;
                if (collided) collisions++;
                return;
            }
            if (table[newIdx].key == key) { table[newIdx].value = value; return; }
            collided = true;
        }
    }
}

std::string MyHashTable::get(const std::string& key) const {
    if (method == LINEAR_PROBING) {
        int idx = hashFunc(key);
        for (int i = 0; i < capacity; ++i) {
            int newIdx = (idx + i) % capacity;
            if (!table[newIdx].occupied) return "";
            if (table[newIdx].key == key) return table[newIdx].value;
        }
    }
    else if (method == DOUBLE_HASHING) {
        int h1 = hashFunc(key);
        int h2 = hash2Func(key);
        for (int i = 0; i < capacity; ++i) {
            int newIdx = (h1 + i * h2) % capacity;
            if (!table[newIdx].occupied) return "";
            if (table[newIdx].key == key) return table[newIdx].value;
        }
    }
    return "";
}

void MyHashTable::remove(const std::string& key) {
    if (method == LINEAR_PROBING) {
        int idx = hashFunc(key);
        for (int i = 0; i < capacity; ++i) {
            int newIdx = (idx + i) % capacity;
            if (!table[newIdx].occupied) return;
            if (table[newIdx].key == key) { table[newIdx].occupied = false; size--; return; }
        }
    }
    else if (method == DOUBLE_HASHING) {
        int h1 = hashFunc(key);
        int h2 = hash2Func(key);
        for (int i = 0; i < capacity; ++i) {
            int newIdx = (h1 + i * h2) % capacity;
            if (!table[newIdx].occupied) return;
            if (table[newIdx].key == key) { table[newIdx].occupied = false; size--; return; }
        }
    }
}

std::vector<std::string> MyHashTable::getAllKeys() const {
    std::vector<std::string> keys;
    for (int i = 0; i < capacity; ++i) if (table[i].occupied) keys.push_back(table[i].key);
    return keys;
}

int MyHashTable::countAllSubordinates(const std::string& manager) const {
    int count = 0;
    std::vector<std::string> keys = getAllKeys();
    for (const auto& k : keys) {
        if (get(k) == manager && k != manager) {
            count++;
            count += countAllSubordinates(k);
        }
    }
    return count;
}

void MyHashTable::printAllCounts() const {
    std::vector<std::string> keys = getAllKeys();
    std::sort(keys.begin(), keys.end());
    for (const auto& k : keys) {
        std::cout << k << "-" << countAllSubordinates(k) << " ";
    }
    std::cout << "\n";
}

void MyHashTable::save(const std::string& filename) {
    std::ofstream f(filename);
    f << capacity << " " << method << " " << collisions << "\n";
    std::vector<std::string> keys = getAllKeys();
    for (const auto& k : keys) f << k << " " << get(k) << "\n";
    f.close();
}

void MyHashTable::load(const std::string& filename) {
    std::ifstream f(filename);
    if (!f.is_open()) return;
    int cap, m, coll;
    if (!(f >> cap >> m >> coll)) return;
    method = (CollisionMethod)m; capacity = cap; collisions = coll;
    table.clear(); table.resize(capacity);
    std::string k, v;
    while (f >> k >> v) insert(k, v);
    f.close();
}

void MyHashTable::runAnalysis(int N) {
    std::cout << "--- ANALYSIS (" << N << ") ---\n\n";

    MyHashTable h_linear(N * 2, LINEAR_PROBING);
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i) h_linear.insert("Key" + std::to_string(i), "Val" + std::to_string(i));
    auto end = std::chrono::high_resolution_clock::now();
    auto time_insert_lin = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i) h_linear.get("Key" + std::to_string(i));
    end = std::chrono::high_resolution_clock::now();
    auto time_search_lin = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N / 2; ++i) h_linear.remove("Key" + std::to_string(i));
    end = std::chrono::high_resolution_clock::now();
    auto time_remove_lin = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    MyHashTable h_double(N * 2, DOUBLE_HASHING);
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i) h_double.insert("Key" + std::to_string(i), "Val" + std::to_string(i));
    end = std::chrono::high_resolution_clock::now();
    auto time_insert_dbl = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i) h_double.get("Key" + std::to_string(i));
    end = std::chrono::high_resolution_clock::now();
    auto time_search_dbl = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N / 2; ++i) h_double.remove("Key" + std::to_string(i));
    end = std::chrono::high_resolution_clock::now();
    auto time_remove_dbl = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "1. LINEAR PROBING:\n";
    std::cout << "   Insert:   " << time_insert_lin << " us\n";
    std::cout << "   Search:   " << time_search_lin << " us\n";
    std::cout << "   Remove:   " << time_remove_lin << " us\n";
    std::cout << "   Collisions:  " << h_linear.getCollisions() << "\n\n";

    std::cout << "2. DOUBLE HASHING:\n";
    std::cout << "   Insert:   " << time_insert_dbl << " us\n";
    std::cout << "   Search:   " << time_search_dbl << " us\n";
    std::cout << "   Remove:   " << time_remove_dbl << " us\n";
    std::cout << "   Collisions:  " << h_double.getCollisions() << "\n\n";
}
