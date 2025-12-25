#include "ForwardList.h"
#include <iostream>
#include <algorithm>

using namespace std;

// Приватные методы

ForwardList::FNode* ForwardList::getNodeAt(int position) const {
    validatePosition(position, false);
    
    FNode* current = head;
    for (int i = 0; i < position; i++) {
        current = current->next;
    }
    return current;
}

void ForwardList::validatePosition(int position, bool allowEnd) const {
    int maxPos = allowEnd ? static_cast<int>(size) : static_cast<int>(size) - 1;
    if (position < 0 || position > maxPos) {
        throw out_of_range("Позиция " + to_string(position) + 
                          " за пределами списка (размер: " + 
                          to_string(size) + ")");
    }
}

// Конструкторы и деструктор

ForwardList::ForwardList() : head(nullptr), tail(nullptr), size(0) {}

ForwardList::ForwardList(const ForwardList& other) : head(nullptr), tail(nullptr), size(0) {
    FNode* current = other.head;
    while (current) {
        FPUSH(current->key);
        current = current->next;
    }
}

ForwardList::ForwardList(ForwardList&& other) noexcept 
    : head(other.head), tail(other.tail), size(other.size) {
    other.head = nullptr;
    other.tail = nullptr;
    other.size = 0;
}

ForwardList::~ForwardList() {
    clear();
}

// Операторы присваивания

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this != &other) {
        clear();
        
        FNode* current = other.head;
        while (current) {
            FPUSH(current->key);
            current = current->next;
        }
    }
    return *this;
}

ForwardList& ForwardList::operator=(ForwardList&& other) noexcept {
    if (this != &other) {
        clear();
        
        head = other.head;
        tail = other.tail;
        size = other.size;
        
        other.head = nullptr;
        other.tail = nullptr;
        other.size = 0;
    }
    return *this;
}

// Основные операции

bool ForwardList::FPUSH(const std::string& key) {
    FNode* newNode = new FNode;
    newNode->key = key;
    newNode->next = nullptr;
    
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
    size++;
    return true;
}

bool ForwardList::pushFront(const std::string& key) {
    FNode* newNode = new FNode;
    newNode->key = key;
    newNode->next = head;
    
    if (!head) {
        tail = newNode;
    }
    head = newNode;
    size++;
    return true;
}

bool ForwardList::insertAfter(const std::string& key, int position) {
    validatePosition(position, false);
    
    if (position == static_cast<int>(size) - 1) {
        return FPUSH(key);
    }
    
    FNode* current = getNodeAt(position);
    FNode* newNode = new FNode;
    newNode->key = key;
    newNode->next = current->next;
    current->next = newNode;
    size++;
    return true;
}

bool ForwardList::insertBefore(const std::string& key, int position) {
    if (position == 0) {
        return pushFront(key);
    }
    
    validatePosition(position, false);
    FNode* prev = getNodeAt(position - 1);
    FNode* newNode = new FNode;
    newNode->key = key;
    newNode->next = prev->next;
    prev->next = newNode;
    
    if (!newNode->next) {
        tail = newNode;
    }
    size++;
    return true;
}

// Удаление

bool ForwardList::FDEL(const std::string& value) {
    if (!head) return false;
    
    if (head->key == value) {
        return popFront();
    }
    
    FNode* current = head;
    while (current->next && current->next->key != value) {
        current = current->next;
    }
    
    if (current->next) {
        FNode* toDelete = current->next;
        current->next = toDelete->next;
        
        if (toDelete == tail) {
            tail = current;
        }
        
        delete toDelete;
        size--;
        return true;
    }
    
    return false;
}

bool ForwardList::popFront() {
    if (!head) {
        throw runtime_error("Список пустой");
    }
    
    FNode* temp = head;
    head = head->next;
    
    if (!head) {
        tail = nullptr;
    }
    
    delete temp;
    size--;
    return true;
}

bool ForwardList::popBack() {
    if (!head) {
        throw runtime_error("Список пустой");
    }
    
    if (head == tail) {
        delete head;
        head = tail = nullptr;
    } else {
        FNode* current = head;
        while (current->next != tail) {
            current = current->next;
        }
        
        delete tail;
        current->next = nullptr;
        tail = current;
    }
    size--;
    return true;
}

bool ForwardList::removeAfter(int position) {
    validatePosition(position, false);
    
    if (position == static_cast<int>(size) - 1) {
        throw out_of_range("Невозможно удалить после последнего элемента");
    }
    
    FNode* current = getNodeAt(position);
    FNode* toDelete = current->next;
    
    if (!toDelete) {
        throw runtime_error("Нет элемента для удаления после указанной позиции");
    }
    
    current->next = toDelete->next;
    
    if (toDelete == tail) {
        tail = current;
    }
    
    delete toDelete;
    size--;
    return true;
}

bool ForwardList::removeBefore(int position) {
    if (position == 0) {
        throw out_of_range("Невозможно удалить перед первым элементом");
    }
    
    validatePosition(position, false);
    
    if (position == 1) {
        return popFront();
    }
    
    FNode* prevPrev = getNodeAt(position - 2);
    FNode* toDelete = prevPrev->next;
    
    prevPrev->next = toDelete->next;
    
    if (toDelete == tail) {
        tail = prevPrev;
    }
    
    delete toDelete;
    size--;
    return true;
}

bool ForwardList::removeAt(int position) {
    if (position == 0) {
        return popFront();
    }
    
    validatePosition(position, false);
    
    if (position == static_cast<int>(size) - 1) {
        return popBack();
    }
    
    FNode* prev = getNodeAt(position - 1);
    FNode* toDelete = prev->next;
    
    prev->next = toDelete->next;
    delete toDelete;
    size--;
    return true;
}

// Чтение

std::string ForwardList::FGET(std::size_t index) const {
    return getNodeAt(index)->key;
}

std::string ForwardList::front() const {
    if (!head) {
        throw runtime_error("Список пустой");
    }
    return head->key;
}

std::string ForwardList::back() const {
    if (!tail) {
        throw runtime_error("Список пустой");
    }
    return tail->key;
}

// Поиск

int ForwardList::findIndexByValue(const std::string& value) const {
    FNode* current = head;
    int index = 0;
    while (current) {
        if (current->key == value) return index;
        current = current->next;
        index++;
    }
    return -1;
}

bool ForwardList::contains(const std::string& value) const {
    return findIndexByValue(value) != -1;
}

// Дополнительные операции

void ForwardList::clear() {
    FNode* current = head;
    while (current) {
        FNode* next = current->next;
        delete current;
        current = next;
    }
    head = tail = nullptr;
    size = 0;
}

// Сериализация/десериализация

void ForwardList::serialize(const std::string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Невозможно открыть файл для записи: " + filename);
    }
    
    // Записываем размер списка
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    
    // Записываем каждый элемент
    FNode* current = head;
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

ForwardList ForwardList::deserialize(const std::string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Невозможно открыть файл: " + filename);
    }
    
    ForwardList list;
    
    // Читаем размер списка
    std::size_t listSize;
    file.read(reinterpret_cast<char*>(&listSize), sizeof(listSize));
    
    // Читаем каждый элемент
    for (std::size_t i = 0; i < listSize; ++i) {
        std::size_t strLen;
        file.read(reinterpret_cast<char*>(&strLen), sizeof(strLen));
        
        std::string data;
        data.resize(strLen);
        file.read(&data[0], strLen);
        
        list.FPUSH(data);
    }
    
    file.close();
    return list;
}
