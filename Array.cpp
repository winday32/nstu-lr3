#include "Array.h"
#include <iostream>
#include <algorithm>

using namespace std;

// Приватные методы

void Array::extendArray() {
    std::size_t newCapacity = (capacity == 0) ? 10 : capacity * 2;
    ArNode* newHead = new ArNode[newCapacity];
    
    for (std::size_t i = 0; i < newCapacity; i++) {
        newHead[i].data = "";
    }
    
    for (std::size_t i = 0; i < len; i++) {
        newHead[i].data = head[i].data;
    }
    
    delete[] head;
    head = newHead;
    capacity = newCapacity;
}

void Array::validateIndex(std::size_t index, bool allowEnd) const {
    if (index >= len + (allowEnd ? 1 : 0)) {
        throw out_of_range("Индекс " + to_string(index) + 
                          " за пределами массива (длина: " + 
                          to_string(len) + ")");
    }
}

// Конструкторы и деструктор

Array::Array(std::size_t initialCapacity) : len(0), capacity(0) {
    if (initialCapacity > 0) {
        head = new ArNode[initialCapacity];
        capacity = initialCapacity;
        
        for (std::size_t i = 0; i < capacity; i++) {
            head[i].data = "";
        }
    }
}

Array::Array(const Array& other) : len(other.len), capacity(other.capacity) {
    if (capacity > 0) {
        head = new ArNode[capacity];
        for (std::size_t i = 0; i < capacity; i++) {
            head[i].data = other.head[i].data;
        }
    }
}

Array::Array(Array&& other) noexcept 
    : head(other.head), len(other.len), capacity(other.capacity) {
    other.head = nullptr;
    other.len = 0;
    other.capacity = 0;
}

Array::~Array() {
    if (head) {
        delete[] head;
    }
}

// Операторы присваивания

Array& Array::operator=(const Array& other) {
    if (this != &other) {
        if (head) {
            delete[] head;
        }
        
        len = other.len;
        capacity = other.capacity;
        
        if (capacity > 0) {
            head = new ArNode[capacity];
            for (std::size_t i = 0; i < capacity; i++) {
                head[i].data = other.head[i].data;
            }
        }
    }
    return *this;
}

Array& Array::operator=(Array&& other) noexcept {
    if (this != &other) {
        if (head) {
            delete[] head;
        }
        
        head = other.head;
        len = other.len;
        capacity = other.capacity;
        
        other.head = nullptr;
        other.len = 0;
        other.capacity = 0;
    }
    return *this;
}

// Основные операции

bool Array::MPUSH(const std::string& value) {
    if (head == nullptr) {
        head = new ArNode[10];
        capacity = 10;
        len = 0;
        
        for (std::size_t i = 0; i < 10; i++) {
            head[i].data = "";
        }
    }
    
    if (len >= capacity) {
        extendArray();
    }
    
    head[len].data = value;
    len++;
    return true;
}

bool Array::MINSERT(const std::string& value, std::size_t index) {
    validateIndex(index, true);
    
    if (head == nullptr) {
        head = new ArNode[10];
        capacity = 10;
        len = 0;
        
        for (std::size_t i = 0; i < 10; i++) {
            head[i].data = "";
        }
    }
    
    if (len >= capacity) {
        extendArray();
    }
    
    for (std::size_t i = len; i > index; --i) {
        head[i].data = head[i - 1].data;
    }
    
    head[index].data = value;
    len++;
    return true;
}

std::string Array::MGET(std::size_t index) const {
    validateIndex(index, false);
    return head[index].data;
}

bool Array::MDEL(std::size_t index) {
    validateIndex(index, false);
    
    for (std::size_t i = index; i + 1 < len; ++i) {
        head[i].data = head[i + 1].data;
    }
    
    head[len - 1].data = "";
    len--;
    return true;
}

bool Array::MSET(std::size_t index, const std::string& value) {
    validateIndex(index, false);
    head[index].data = value;
    return true;
}

// Дополнительные операции

int Array::find(const std::string& value) const {
    if (!head) return -1;
    
    for (std::size_t i = 0; i < len; i++) {
        if (head[i].data == value) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void Array::clear() {
    if (!head) return;
    
    for (std::size_t i = 0; i < len; i++) {
        head[i].data = "";
    }
    len = 0;
}

// Операторы доступа

std::string& Array::operator[](std::size_t index) {
    validateIndex(index, false);
    return head[index].data;
}

const std::string& Array::operator[](std::size_t index) const {
    validateIndex(index, false);
    return head[index].data;
}

// Сериализация/десериализация

void Array::serialize(const std::string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Невозможно открыть файл для записи: " + filename);
    }
    
    // Записываем длину массива
    file.write(reinterpret_cast<const char*>(&len), sizeof(len));
    
    // Записываем каждую строку
    for (std::size_t i = 0; i < len; ++i) {
        std::string data = head[i].data;
        std::size_t strLen = data.size();
        
        // Записываем длину строки
        file.write(reinterpret_cast<const char*>(&strLen), sizeof(strLen));
        // Записываем саму строку
        file.write(data.c_str(), strLen);
    }
    
    file.close();
}

Array Array::deserialize(const std::string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Невозможно открыть файл: " + filename);
    }
    
    Array arr;
    
    // Читаем длину массива
    std::size_t length;
    file.read(reinterpret_cast<char*>(&length), sizeof(length));
    
    // Читаем каждый элемент
    for (std::size_t i = 0; i < length; ++i) {
        std::size_t strLen;
        file.read(reinterpret_cast<char*>(&strLen), sizeof(strLen));
        
        std::string data;
        data.resize(strLen);
        file.read(&data[0], strLen);
        
        arr.MPUSH(data);
    }
    
    file.close();
    return arr;
}
