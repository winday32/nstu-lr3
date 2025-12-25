#include "Queue.h"
#include <iostream>
#include <algorithm>

using namespace std;

// Конструкторы и деструктор

Queue::Queue() : head(0), tail(-1), size(0) {
    data = new string[MAX_SIZE];
}

Queue::Queue(const Queue& other) : head(0), tail(-1), size(0) {
    data = new string[MAX_SIZE];
    
    if (other.size > 0) {
        int current = other.head;
        for (std::size_t i = 0; i < other.size; i++) {
            data[i] = other.data[current];
            current = (current + 1) % MAX_SIZE;
        }
        
        head = 0;
        tail = static_cast<int>(other.size) - 1;
        size = other.size;
    }
}

Queue::Queue(Queue&& other) noexcept 
    : data(other.data), head(other.head), tail(other.tail), size(other.size) {
    other.data = nullptr;
    other.head = 0;
    other.tail = -1;
    other.size = 0;
}

Queue::~Queue() {
    if (data) {
        delete[] data;
    }
}

// Операторы присваивания

Queue& Queue::operator=(const Queue& other) {
    if (this != &other) {
        // Удаляем старые данные
        if (data) {
            delete[] data;
        }
        
        // Выделяем новую память
        data = new string[MAX_SIZE];
        
        // Копируем данные
        if (other.size > 0) {
            int current = other.head;
            for (std::size_t i = 0; i < other.size; i++) {
                data[i] = other.data[current];
                current = (current + 1) % MAX_SIZE;
            }
            
            head = 0;
            tail = static_cast<int>(other.size) - 1;
            size = other.size;
        } else {
            head = 0;
            tail = -1;
            size = 0;
        }
    }
    return *this;
}

Queue& Queue::operator=(Queue&& other) noexcept {
    if (this != &other) {
        if (data) {
            delete[] data;
        }
        
        data = other.data;
        head = other.head;
        tail = other.tail;
        size = other.size;
        
        other.data = nullptr;
        other.head = 0;
        other.tail = -1;
        other.size = 0;
    }
    return *this;
}

// Основные операции

bool Queue::QPUSH(const std::string& value) {
    if (size >= MAX_SIZE) {
        throw overflow_error("Переполнение очереди (максимум: " + 
                           to_string(MAX_SIZE) + " элементов)");
    }
    
    tail = (tail + 1) % MAX_SIZE;
    data[tail] = value;
    size++;
    
    return true;
}

std::string Queue::QPOP() {
    if (size == 0) {
        throw underflow_error("Очередь пустая");
    }
    
    string value = data[head];
    head = (head + 1) % MAX_SIZE;
    size--;
    
    return value;
}

std::string Queue::front() const {
    if (size == 0) {
        throw underflow_error("Очередь пустая");
    }
    return data[head];
}

// Дополнительные операции

void Queue::clear() {
    head = 0;
    tail = -1;
    size = 0;
}

// Сериализация/десериализация

void Queue::serialize(const std::string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Невозможно открыть файл для записи: " + filename);
    }
    
    // Записываем размер очереди
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    
    // Записываем элементы в порядке очереди
    if (size > 0) {
        int current = head;
        for (std::size_t i = 0; i < size; i++) {
            std::size_t strLen = data[current].size();
            file.write(reinterpret_cast<const char*>(&strLen), sizeof(strLen));
            file.write(data[current].c_str(), strLen);
            current = (current + 1) % MAX_SIZE;
        }
    }
    
    file.close();
}

Queue Queue::deserialize(const std::string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Невозможно открыть файл: " + filename);
    }
    
    Queue queue;
    
    // Читаем размер очереди
    std::size_t queueSize;
    file.read(reinterpret_cast<char*>(&queueSize), sizeof(queueSize));
    
    // Читаем каждый элемент
    for (std::size_t i = 0; i < queueSize; ++i) {
        std::size_t strLen;
        file.read(reinterpret_cast<char*>(&strLen), sizeof(strLen));
        
        std::string data;
        data.resize(strLen);
        file.read(&data[0], strLen);
        
        queue.QPUSH(data);
    }
    
    file.close();
    return queue;
}
