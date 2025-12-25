#include "Stack.h"
#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

// Конструкторы и деструктор

Stack::Stack() : head(nullptr), size(0) {}

Stack::Stack(const Stack& other) : head(nullptr), size(0) {
    // Используем временный стек для сохранения порядка
    Stack temp;
    SNode* current = other.head;
    while (current) {
        temp.SPUSH(current->key);
        current = current->next;
    }
    
    // Переносим из временного стека в правильном порядке
    while (!temp.isEmpty()) {
        SPUSH(temp.SPOP());
    }
}

Stack::Stack(Stack&& other) noexcept 
    : head(other.head), size(other.size) {
    other.head = nullptr;
    other.size = 0;
}

Stack::~Stack() {
    clear();
}

// Операторы присваивания

Stack& Stack::operator=(const Stack& other) {
    if (this != &other) {
        clear();
        
        // Используем временный стек
        Stack temp;
        SNode* current = other.head;
        while (current) {
            temp.SPUSH(current->key);
            current = current->next;
        }
        
        while (!temp.isEmpty()) {
            SPUSH(temp.SPOP());
        }
    }
    return *this;
}

Stack& Stack::operator=(Stack&& other) noexcept {
    if (this != &other) {
        clear();
        
        head = other.head;
        size = other.size;
        
        other.head = nullptr;
        other.size = 0;
    }
    return *this;
}

// Основные операции

bool Stack::SPUSH(const std::string& data) {
    if (size >= MAX_SIZE) {
        throw overflow_error("Переполнение стека (максимум: " + 
                           to_string(MAX_SIZE) + " элементов)");
    }
    
    SNode* newNode = new SNode;
    newNode->key = data;
    newNode->next = head;
    head = newNode;
    size++;
    
    return true;
}

std::string Stack::SPOP() {
    if (!head) {
        throw underflow_error("Стек пустой");
    }
    
    SNode* oldHead = head;
    string data = oldHead->key;
    head = oldHead->next;
    delete oldHead;
    size--;
    
    return data;
}

std::string Stack::peek() const {
    if (!head) {
        throw underflow_error("Стек пустой");
    }
    return head->key;
}

// Дополнительные операции

void Stack::clear() {
    while (head) {
        SNode* temp = head;
        head = head->next;
        delete temp;
    }
    size = 0;
}

// Сериализация/десериализация

void Stack::serialize(const std::string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Невозможно открыть файл для записи: " + filename);
    }
    
    // Записываем размер стека
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    
    // Записываем элементы в порядке извлечения (снизу вверх)
    std::vector<std::string> elements;
    SNode* current = head;
    while (current) {
        elements.push_back(current->key);
        current = current->next;
    }
    
    // Записываем в обратном порядке (чтобы при загрузке сохранить порядок)
    for (auto it = elements.rbegin(); it != elements.rend(); ++it) {
        std::size_t strLen = it->size();
        file.write(reinterpret_cast<const char*>(&strLen), sizeof(strLen));
        file.write(it->c_str(), strLen);
    }
    
    file.close();
}

Stack Stack::deserialize(const std::string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Невозможно открыть файл: " + filename);
    }
    
    Stack stack;
    
    // Читаем размер стека
    std::size_t stackSize;
    file.read(reinterpret_cast<char*>(&stackSize), sizeof(stackSize));
    
    // Читаем элементы в правильном порядке
    std::vector<std::string> elements;
    for (std::size_t i = 0; i < stackSize; ++i) {
        std::size_t strLen;
        file.read(reinterpret_cast<char*>(&strLen), sizeof(strLen));
        
        std::string data;
        data.resize(strLen);
        file.read(&data[0], strLen);
        
        elements.push_back(data);
    }
    
    // Помещаем в стек (в правильном порядке)
    for (auto it = elements.rbegin(); it != elements.rend(); ++it) {
        stack.SPUSH(*it);
    }
    
    file.close();
    return stack;
}
