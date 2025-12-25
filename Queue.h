#ifndef QUEUE_H
#define QUEUE_H

#include <stdexcept>
#include <string>
#include <cstddef>
#include <fstream>

class Queue {
private:
    std::string* data = nullptr;
    int head = 0;
    int tail = -1;
    std::size_t size = 0;
    static const std::size_t MAX_SIZE = 1000;
    
public:
    // Конструкторы и деструктор
    Queue();
    Queue(const Queue& other);
    Queue(Queue&& other) noexcept;
    ~Queue();
    
    // Операторы присваивания
    Queue& operator=(const Queue& other);
    Queue& operator=(Queue&& other) noexcept;
    
    // Основные операции
    bool QPUSH(const std::string& value);
    std::string QPOP();
    std::string front() const;
    
    // Дополнительные операции
    std::size_t getSize() const { return size; }
    bool isEmpty() const { return size == 0; }
    bool isFull() const { return size >= MAX_SIZE; }
    void clear();
    
    // Сериализация/десериализация
    void serialize(const std::string& filename) const;
    static Queue deserialize(const std::string& filename);
};

#endif
