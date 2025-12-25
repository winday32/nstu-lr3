#ifndef FORWARDLIST_H
#define FORWARDLIST_H

#include <stdexcept>
#include <string>
#include <cstddef>
#include <fstream>

class ForwardList {
private:
    struct FNode {
        std::string key;
        FNode* next = nullptr;
    };
    
    FNode* head = nullptr;
    FNode* tail = nullptr;
    std::size_t size = 0;
    
    FNode* getNodeAt(int position) const;
    void validatePosition(int position, bool allowEnd = false) const;
    
public:
    // Конструкторы и деструктор
    ForwardList();
    ForwardList(const ForwardList& other);
    ForwardList(ForwardList&& other) noexcept;
    ~ForwardList();
    
    // Операторы присваивания
    ForwardList& operator=(const ForwardList& other);
    ForwardList& operator=(ForwardList&& other) noexcept;
    
    // Основные операции
    bool FPUSH(const std::string& key);
    bool pushFront(const std::string& key);
    bool insertAfter(const std::string& key, int position);
    bool insertBefore(const std::string& key, int position);
    
    bool FDEL(const std::string& value);
    bool popFront();
    bool popBack();
    bool removeAfter(int position);
    bool removeBefore(int position);
    bool removeAt(int position);
    
    // Чтение
    std::string FGET(std::size_t index) const;
    std::string front() const;
    std::string back() const;
    
    // Поиск
    int findIndexByValue(const std::string& value) const;
    bool contains(const std::string& value) const;
    
    // Дополнительные операции
    std::size_t getSize() const { return size; }
    bool isEmpty() const { return size == 0; }
    void clear();
    
    // Сериализация/десериализация
    void serialize(const std::string& filename) const;
    static ForwardList deserialize(const std::string& filename);
};

#endif
