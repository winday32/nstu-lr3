#ifndef ARRAY_H
#define ARRAY_H

#include <stdexcept>
#include <string>
#include <cstddef>
#include <fstream>

class Array {
private:
    struct ArNode {
        std::string data;
    };
    
    ArNode* head = nullptr;
    std::size_t len = 0;
    std::size_t capacity = 0;
    
    void extendArray();
    void validateIndex(std::size_t index, bool allowEnd = false) const;
    
public:
    // Конструкторы и деструктор
    Array(std::size_t initialCapacity = 10);
    Array(const Array& other); // Копирующий конструктор
    Array(Array&& other) noexcept; // Перемещающий конструктор
    ~Array();
    
    // Операторы присваивания
    Array& operator=(const Array& other);
    Array& operator=(Array&& other) noexcept;
    
    // Основные операции
    bool MPUSH(const std::string& value);
    bool MINSERT(const std::string& value, std::size_t index);
    std::string MGET(std::size_t index) const;
    bool MDEL(std::size_t index);
    bool MSET(std::size_t index, const std::string& value);
    
    // Дополнительные операции
    std::size_t getLength() const { return len; }
    std::size_t getCapacity() const { return capacity; }
    bool isEmpty() const { return len == 0; }
    int find(const std::string& value) const;
    void clear();
    
    // Сериализация/десериализация
    void serialize(const std::string& filename) const;
    static Array deserialize(const std::string& filename);
    
    // Операторы доступа
    std::string& operator[](std::size_t index);
    const std::string& operator[](std::size_t index) const;
};

#endif
