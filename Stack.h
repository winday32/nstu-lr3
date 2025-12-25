#ifndef STACK_H
#define STACK_H

#include <stdexcept>
#include <string>
#include <cstddef>
#include <fstream>

class Stack {
private:
    struct SNode {
        std::string key;
        SNode* next = nullptr;
    };
    
    SNode* head = nullptr;
    std::size_t size = 0;
    static const std::size_t MAX_SIZE = 1000;
    
public:
    // Конструкторы и деструктор
    Stack();
    Stack(const Stack& other);
    Stack(Stack&& other) noexcept;
    ~Stack();
    
    // Операторы присваивания
    Stack& operator=(const Stack& other);
    Stack& operator=(Stack&& other) noexcept;
    
    // Основные операции
    bool SPUSH(const std::string& data);
    std::string SPOP();
    std::string peek() const;
    
    // Дополнительные операции
    std::size_t getSize() const { return size; }
    bool isEmpty() const { return size == 0; }
    bool isFull() const { return size >= MAX_SIZE; }
    void clear();
    
    // Сериализация/десериализация
    void serialize(const std::string& filename) const;
    static Stack deserialize(const std::string& filename);
};

#endif
