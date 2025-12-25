#ifndef DOUBLELINKEDLIST_H
#define DOUBLELINKEDLIST_H

#include <stdexcept>
#include <string>
#include <cstddef>
#include <fstream>

class DoubleLinkedList {
private:
    struct DFNode {
        std::string key;
        DFNode* next = nullptr;
        DFNode* prev = nullptr;
    };
    
    DFNode* head = nullptr;
    DFNode* tail = nullptr;
    std::size_t length = 0;
    
    DFNode* getNodeAt(int index) const;
    void validateIndex(int index, bool allowEnd = false) const;
    
public:
    // Конструкторы и деструктор
    DoubleLinkedList();
    DoubleLinkedList(const DoubleLinkedList& other);
    DoubleLinkedList(DoubleLinkedList&& other) noexcept;
    ~DoubleLinkedList();
    
    // Операторы присваивания
    DoubleLinkedList& operator=(const DoubleLinkedList& other);
    DoubleLinkedList& operator=(DoubleLinkedList&& other) noexcept;
    
    // Основные операции
    bool LPUSH(const std::string& key);
    bool pushFront(const std::string& key);
    bool insertAfter(const std::string& key, int index);
    bool insertBefore(const std::string& key, int index);
    
    bool LDEL(const std::string& key);
    bool popFront();
    bool popBack();
    bool removeAt(int index);
    
    // Чтение
    std::string LGET(int index) const;
    std::string front() const;
    std::string back() const;
    std::string popAt(int index);
    
    // Поиск
    int findIndexByValue(const std::string& key) const;
    bool contains(const std::string& key) const;
    
    // Дополнительные операции
    std::size_t getLength() const { return length; }
    bool isEmpty() const { return length == 0; }
    void clear();
    
    // Сериализация/десериализация
    void serialize(const std::string& filename) const;
    static DoubleLinkedList deserialize(const std::string& filename);
};

#endif
