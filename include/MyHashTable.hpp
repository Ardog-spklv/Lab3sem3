// include/MyHashTable.hpp
#ifndef MYHASHTABLE_HPP
#define MYHASHTABLE_HPP
#include <string>
#include <vector>
#include <iostream>

enum CollisionMethod { LINEAR_PROBING, DOUBLE_HASHING };

class MyHashTable {
private:
    int capacity;
    int size;
    int collisions;
    CollisionMethod method;
    int hashFunc(const std::string& key) const;
    int hash2Func(const std::string& key) const;
    struct Entry {
        std::string key;
        std::string value;
        bool occupied;
        Entry() : occupied(false) {}
    };
    std::vector<Entry> table;

public:
    MyHashTable(int cap = 100, CollisionMethod m = LINEAR_PROBING);
    ~MyHashTable();
    void insert(const std::string& key, const std::string& value);
    std::string get(const std::string& key) const;
    void remove(const std::string& key);
    int getCollisions() const { return collisions; }
    std::vector<std::string> getAllKeys() const;
    int countAllSubordinates(const std::string& manager) const;
    void printAllCounts() const;
    void save(const std::string& filename);
    void load(const std::string& filename);
    static void runAnalysis(int N);
};
#endif
