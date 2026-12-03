#include "MyArray.hpp"
#include <stdexcept>
#include <fstream>

MyArray::MyArray() : data(nullptr), size(0), capacity(0) {}
MyArray::~MyArray() { delete[] data; }

void MyArray::resize(int new_capacity) {
    std::string* new_data = new std::string[new_capacity];
    for (int i = 0; i < size; ++i) new_data[i] = data[i];
    delete[] data;
    data = new_data;
    capacity = new_capacity;
}

void MyArray::push_back(const std::string& val) {
    if (size == capacity) resize(capacity == 0 ? 2 : capacity * 2);
    data[size++] = val;
}

void MyArray::insert_at(int index, const std::string& val) {
    if (index < 0 || index > size) throw std::out_of_range("Index out of range");
    if (size == capacity) resize(capacity == 0 ? 2 : capacity * 2);
    for (int i = size; i > index; --i) data[i] = data[i - 1];
    data[index] = val;
    size++;
}

void MyArray::remove_at(int index) {
    if (index < 0 || index >= size) throw std::out_of_range("Index out of range");
    for (int i = index; i < size - 1; ++i) data[i] = data[i + 1];
    size--;
}

void MyArray::remove_by_value(const std::string& val) {
    for (int i = 0; i < size; ++i) {
        if (data[i] == val) { remove_at(i); return; }
    }
}

void MyArray::update_at(int index, const std::string& val) {
    if (index < 0 || index >= size) throw std::out_of_range("Index out of range");
    data[index] = val;
}

std::string MyArray::get(int index) const {
    if (index < 0 || index >= size) throw std::out_of_range("Index out of range");
    return data[index];
}

int MyArray::length() const { return size; }

void MyArray::print() const {
    std::cout << "[ ";
    for (int i = 0; i < size; ++i) std::cout << data[i] << " ";
    std::cout << "]";
}

void MyArray::set_from_array(const std::string* arr, int count) {
    delete[] data;
    data = new std::string[count];
    for (int i = 0; i < count; ++i) data[i] = arr[i];
    size = count;
    capacity = count;
}

void MyArray::saveText(const std::string& filename) const {
    std::ofstream f(filename);
    if (!f.is_open()) throw std::runtime_error("Cannot open file");
    f << size << "\n";
    for (int i = 0; i < size; ++i) {
        f << data[i] << "\n";
    }
    f.close();
}

void MyArray::loadText(const std::string& filename) {
    std::ifstream f(filename);
    if (!f.is_open()) throw std::runtime_error("Cannot open file");

    // Очищаем текущие данные
    size = 0;
    capacity = 0;
    delete[] data;
    data = nullptr;

    int new_size;
    f >> new_size;
    f.ignore();

    if (new_size > 0) {
        data = new std::string[new_size];
        capacity = new_size;
        std::string line;
        for (int i = 0; i < new_size; ++i) {
            std::getline(f, line);
            data[i] = line;
            size++;
        }
    }
    f.close();
}
