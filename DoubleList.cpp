#include "DoubleList.h"
#include <iostream>
#include <algorithm>

using namespace std;

// Приватные методы

DoubleLinkedList::DFNode* DoubleLinkedList::getNodeAt(int index) const {
    validateIndex(index, false);
    
    if (index == 0) return head;
    if (index == static_cast<int>(length) - 1) return tail;
    
    if (index <= static_cast<int>(length / 2)) {
        // Поиск от начала списка
        DFNode* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current;
    } else {
        // Поиск от конца списка
        DFNode* current = tail;
        for (int i = static_cast<int>(length) - 1; i > index; i--) {
            current = current->prev;
        }
        return current;
    }
}

void DoubleLinkedList::validateIndex(int index, bool allowEnd) const {
    int maxIndex = allowEnd ? static_cast<int>(length) : static_cast<int>(length) - 1;
    if (index < 0 || index > maxIndex) {
        throw out_of_range("Индекс " + to_string(index) + 
                          " за пределами списка (длина: " + 
                          to_string(length) + ")");
    }
}

// Конструкторы и деструктор

DoubleLinkedList::DoubleLinkedList() : head(nullptr), tail(nullptr), length(0) {}

DoubleLinkedList::DoubleLinkedList(const DoubleLinkedList& other) : head(nullptr), tail(nullptr), length(0) {
    DFNode* current = other.head;
    while (current) {
        LPUSH(current->key);
        current = current->next;
    }
}

DoubleLinkedList::DoubleLinkedList(DoubleLinkedList&& other) noexcept 
    : head(other.head), tail(other.tail), length(other.length) {
    other.head = nullptr;
    other.tail = nullptr;
    other.length = 0;
}

DoubleLinkedList::~DoubleLinkedList() {
    clear();
}

// Операторы присваивания

DoubleLinkedList& DoubleLinkedList::operator=(const DoubleLinkedList& other) {
    if (this != &other) {
        clear();
        
        DFNode* current = other.head;
        while (current) {
            LPUSH(current->key);
            current = current->next;
        }
    }
    return *this;
}

DoubleLinkedList& DoubleLinkedList::operator=(DoubleLinkedList&& other) noexcept {
    if (this != &other) {
        clear();
        
        head = other.head;
        tail = other.tail;
        length = other.length;
        
        other.head = nullptr;
        other.tail = nullptr;
        other.length = 0;
    }
    return *this;
}

// Основные операции

bool DoubleLinkedList::LPUSH(const std::string& key) {
    DFNode* newNode = new DFNode;
    newNode->key = key;
    newNode->next = nullptr;
    newNode->prev = tail;
    
    if (tail) {
        tail->next = newNode;
    } else {
        head = newNode;
    }
    tail = newNode;
    length++;
    return true;
}

bool DoubleLinkedList::pushFront(const std::string& key) {
    DFNode* newNode = new DFNode;
    newNode->key = key;
    newNode->next = head;
    newNode->prev = nullptr;
    
    if (head) {
        head->prev = newNode;
    } else {
        tail = newNode;
    }
    head = newNode;
    length++;
    return true;
}

bool DoubleLinkedList::insertAfter(const std::string& key, int index) {
    if (length == 0) {
        throw runtime_error("Список пустой, невозможно добавить после элемента");
    }
    
    validateIndex(index, false);
    
    DFNode* newNode = new DFNode;
    newNode->key = key;
    
    DFNode* current = getNodeAt(index);
    
    newNode->next = current->next;
    newNode->prev = current;
    
    if (current->next) {
        current->next->prev = newNode;
    } else {
        tail = newNode;
    }
    current->next = newNode;
    
    length++;
    return true;
}

bool DoubleLinkedList::insertBefore(const std::string& key, int index) {
    if (length == 0) {
        throw runtime_error("Список пустой, невозможно добавить перед элементом");
    }
    
    validateIndex(index, false);
    
    if (index == 0) {
        return pushFront(key);
    } else {
        return insertAfter(key, index - 1);
    }
}

// Удаление

bool DoubleLinkedList::LDEL(const std::string& key) {
    if (length == 0) {
        return false;
    }
    
    DFNode* current = head;
    
    while (current) {
        if (current->key == key) {
            if (current->prev) {
                current->prev->next = current->next;
            } else {
                head = current->next;
            }
            
            if (current->next) {
                current->next->prev = current->prev;
            } else {
                tail = current->prev;
            }
            
            delete current;
            length--;
            return true;
        }
        current = current->next;
    }
    
    return false;
}

bool DoubleLinkedList::popFront() {
    if (length == 0) {
        throw runtime_error("Список пустой, нечего удалять");
    }
    
    DFNode* toDelete = head;
    head = toDelete->next;
    
    if (head) {
        head->prev = nullptr;
    } else {
        tail = nullptr;
    }
    
    delete toDelete;
    length--;
    return true;
}

bool DoubleLinkedList::popBack() {
    if (length == 0) {
        throw runtime_error("Список пустой, нечего удалять");
    }
    
    DFNode* toDelete = tail;
    tail = toDelete->prev;
    
    if (tail) {
        tail->next = nullptr;
    } else {
        head = nullptr;
    }
    
    delete toDelete;
    length--;
    return true;
}

bool DoubleLinkedList::removeAt(int index) {
    if (length == 0) {
        throw runtime_error("Список пустой, нечего удалять");
    }
    
    validateIndex(index, false);
    
    if (index == 0) {
        return popFront();
    } else if (index == static_cast<int>(length) - 1) {
        return popBack();
    } else {
        DFNode* toDelete = getNodeAt(index);
        toDelete->prev->next = toDelete->next;
        toDelete->next->prev = toDelete->prev;
        delete toDelete;
        length--;
        return true;
    }
}

// Чтение

std::string DoubleLinkedList::LGET(int index) const {
    return getNodeAt(index)->key;
}

std::string DoubleLinkedList::front() const {
    if (!head) {
        throw runtime_error("Список пустой, нечего получить");
    }
    return head->key;
}

std::string DoubleLinkedList::back() const {
    if (!tail) {
        throw runtime_error("Список пустой, нечего получить");
    }
    return tail->key;
}

std::string DoubleLinkedList::popAt(int index) {
    std::string value = LGET(index);
    removeAt(index);
    return value;
}

// Поиск

int DoubleLinkedList::findIndexByValue(const std::string& key) const {
    if (length == 0) return -1;
    
    DFNode* current = head;
    int index = 0;
    while (current) {
        if (current->key == key) return index;
        current = current->next;
        index++;
    }
    return -1;
}

bool DoubleLinkedList::contains(const std::string& key) const {
    return findIndexByValue(key) != -1;
}

// Дополнительные операции

void DoubleLinkedList::clear() {
    DFNode* current = head;
    while (current) {
        DFNode* next = current->next;
        delete current;
        current = next;
    }
    head = tail = nullptr;
    length = 0;
}

// Сериализация/десериализация

void DoubleLinkedList::serialize(const std::string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Невозможно открыть файл для записи: " + filename);
    }
    
    // Записываем длину списка
    file.write(reinterpret_cast<const char*>(&length), sizeof(length));
    
    // Записываем каждый элемент
    DFNode* current = head;
    while (current) {
        std::size_t strLen = current->key.size();
        
        // Записываем длину строки
        file.write(reinterpret_cast<const char*>(&strLen), sizeof(strLen));
        // Записываем саму строку
        file.write(current->key.c_str(), strLen);
        
        current = current->next;
    }
    
    file.close();
}

DoubleLinkedList DoubleLinkedList::deserialize(const std::string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Невозможно открыть файл: " + filename);
    }
    
    DoubleLinkedList list;
    
    // Читаем длину списка
    std::size_t listLength;
    file.read(reinterpret_cast<char*>(&listLength), sizeof(listLength));
    
    // Читаем каждый элемент
    for (std::size_t i = 0; i < listLength; ++i) {
        std::size_t strLen;
        file.read(reinterpret_cast<char*>(&strLen), sizeof(strLen));
        
        std::string data;
        data.resize(strLen);
        file.read(&data[0], strLen);
        
        list.LPUSH(data);
    }
    
    file.close();
    return list;
}
