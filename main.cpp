#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <functional>
#include <algorithm>
#include <memory>
#include "Array.h"
#include "ForwardList.h"
#include "DoubleList.h"
#include "Stack.h"
#include "Queue.h"
#include "FullBinaryTree.h"

using namespace std;

// ==================== КОНСТАНТЫ И ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================

int safeStoi(const string& str) {
    try {
        return stoi(str);
    } catch (const invalid_argument& e) {
        throw runtime_error("Неверный формат числа: " + str);
    } catch (const out_of_range& e) {
        throw runtime_error("Число вне допустимого диапазона: " + str);
    }
}

size_t safeStoul(const string& str) {
    try {
        return stoul(str);
    } catch (const invalid_argument& e) {
        throw runtime_error("Неверный формат числа: " + str);
    } catch (const out_of_range& e) {
        throw runtime_error("Число вне допустимого диапазона: " + str);
    }
}

// ==================== ГЛОБАЛЬНЫЕ ХРАНИЛИЩА ====================

map<string, unique_ptr<Array>> arrays;
map<string, unique_ptr<ForwardList>> forwardLists;
map<string, unique_ptr<DoubleLinkedList>> doubleLists;
map<string, unique_ptr<Stack>> stacks;
map<string, unique_ptr<Queue>> queues;
map<string, unique_ptr<FullBinaryTree>> trees;

// ==================== ФУНКЦИИ ДЛЯ РАБОТЫ С КОМАНДАМИ ====================

void handleArrayCommand(const vector<string>& tokens) {
    if (tokens.size() < 2) {
        cout << "Ошибка: Недостаточно аргументов. Формат: MPUSH array_name value" << endl;
        return;
    }
    
    string command = tokens[0];
    string arrayName = tokens[1];
    
    // Получаем или создаем массив
    auto& arr = arrays[arrayName];
    if (!arr) {
        arr = make_unique<Array>();
    }
    
    try {
        if (command == "MPUSH") {
            if (tokens.size() < 3) {
                cout << "Ошибка: MPUSH требует значение" << endl;
                return;
            }
            string value = tokens[2];
            if (arr->MPUSH(value)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "MINSERT") {
            if (tokens.size() < 4) {
                cout << "Ошибка: MINSERT требует индекс и значение" << endl;
                return;
            }
            size_t index = safeStoul(tokens[2]);
            string value = tokens[3];
            if (arr->MINSERT(value, index)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "MDEL") {
            if (tokens.size() < 3) {
                cout << "Ошибка: MDEL требует индекс" << endl;
                return;
            }
            size_t index = safeStoul(tokens[2]);
            if (arr->MDEL(index)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "MGET") {
            if (tokens.size() < 3) {
                cout << "Ошибка: MGET требует индекс" << endl;
                return;
            }
            size_t index = safeStoul(tokens[2]);
            string value = arr->MGET(index);
            cout << value << endl;
        }
        else if (command == "MREAD") {
            if (tokens.size() < 3) {
                cout << "Ошибка: MREAD требует индекс" << endl;
                return;
            }
            size_t index = safeStoul(tokens[2]);
            string value = arr->MGET(index);
            cout << value << endl;
        }
        else if (command == "MSET") {
            if (tokens.size() < 4) {
                cout << "Ошибка: MSET требует индекс и значение" << endl;
                return;
            }
            size_t index = safeStoul(tokens[2]);
            string value = tokens[3];
            if (arr->MSET(index, value)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "MSIZE") {
            cout << arr->getLength() << endl;
        }
        else if (command == "MPRINT") {
            if (arr) {
                cout << "Array (len: " << arr->getLength() << ", capacity: " << arr->getCapacity() << "): [";
                for (size_t i = 0; i < arr->getLength(); i++) {
                    cout << arr->MGET(i);
                    if (i < arr->getLength() - 1) {
                        cout << ", ";
                    }
                }
                cout << "]" << endl;
            } else {
                cout << "Массив '" << arrayName << "' не найден" << endl;
            }
        }
        else if (command == "MSER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: MSER требует имя файла" << endl;
                return;
            }
            string filename = tokens[2];
            arr->serialize(filename);
            cout << "OK" << endl;
        }
        else if (command == "MDESER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: MDESER требует имя файла" << endl;
                return;
            }
            string filename = tokens[2];
            arrays[arrayName] = make_unique<Array>(Array::deserialize(filename));
            cout << "OK" << endl;
        }
        else {
            cout << "Неизвестная команда для массива: " << command << endl;
        }
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

void handleForwardListCommand(const vector<string>& tokens) {
    if (tokens.size() < 3 && tokens[0] != "FSIZE" && tokens[0] != "FPRINT" && 
        tokens[0] != "FPOPFRONT" && tokens[0] != "FPOPBACK" &&
        tokens[0] != "FFRONT" && tokens[0] != "FBACK") {
        cout << "Ошибка: Недостаточно аргументов. Формат: FPUSH list_name value" << endl;
        return;
    }
    
    string command = tokens[0];
    string listName = tokens[1];
    
    auto& list = forwardLists[listName];
    if (!list) {
        list = make_unique<ForwardList>();
    }
    
    try {
        if (command == "FPUSH") {
            if (tokens.size() < 3) {
                cout << "Ошибка: FPUSH требует значение" << endl;
                return;
            }
            string value = tokens[2];
            if (list->FPUSH(value)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "FPUSHFRONT") {
            if (tokens.size() < 3) {
                cout << "Ошибка: FPUSHFRONT требует значение" << endl;
                return;
            }
            string value = tokens[2];
            if (list->pushFront(value)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "FINSERTAFTER") {
            if (tokens.size() < 4) {
                cout << "Ошибка: FINSERTAFTER требует позицию и значение" << endl;
                return;
            }
            int position = safeStoi(tokens[2]);
            string value = tokens[3];
            if (list->insertAfter(value, position)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "FINSERTBEFORE") {
            if (tokens.size() < 4) {
                cout << "Ошибка: FINSERTBEFORE требует позицию и значение" << endl;
                return;
            }
            int position = safeStoi(tokens[2]);
            string value = tokens[3];
            if (list->insertBefore(value, position)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "FDEL") {
            if (tokens.size() < 3) {
                cout << "Ошибка: FDEL требует значение" << endl;
                return;
            }
            string value = tokens[2];
            if (list->FDEL(value)) {
                cout << "OK" << endl;
            } else {
                cout << "Значение не найдено" << endl;
            }
        }
        else if (command == "FPOPFRONT") {
            if (list->popFront()) {
                cout << "OK" << endl;
            }
        }
        else if (command == "FPOPBACK") {
            if (list->popBack()) {
                cout << "OK" << endl;
            }
        }
        else if (command == "FREMOVEAT") {
            if (tokens.size() < 3) {
                cout << "Ошибка: FREMOVEAT требует позицию" << endl;
                return;
            }
            int position = safeStoi(tokens[2]);
            if (list->removeAt(position)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "FREMOVEAFTER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: FREMOVEAFTER требует позицию" << endl;
                return;
            }
            int position = safeStoi(tokens[2]);
            if (list->removeAfter(position)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "FREMOVEBEFORE") {
            if (tokens.size() < 3) {
                cout << "Ошибка: FREMOVEBEFORE требует позицию" << endl;
                return;
            }
            int position = safeStoi(tokens[2]);
            if (list->removeBefore(position)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "FGET") {
            if (tokens.size() < 3) {
                cout << "Ошибка: FGET требует индекс" << endl;
                return;
            }
            size_t index = safeStoul(tokens[2]);
            string value = list->FGET(index);
            cout << value << endl;
        }
        else if (command == "FFRONT") {
            string value = list->front();
            cout << value << endl;
        }
        else if (command == "FBACK") {
            string value = list->back();
            cout << value << endl;
        }
        else if (command == "FFIND") {
            if (tokens.size() < 3) {
                cout << "Ошибка: FFIND требует значение" << endl;
                return;
            }
            string value = tokens[2];
            int index = list->findIndexByValue(value);
            if (index != -1) {
                cout << index << endl;
            } else {
                cout << "Значение не найдено" << endl;
            }
        }
        else if (command == "FSIZE") {
            cout << list->getSize() << endl;
        }
        else if (command == "FPRINT") {
            if (list) {
                cout << "ForwardList (size: " << list->getSize() << "): [";
                for (size_t i = 0; i < list->getSize(); i++) {
                    cout << list->FGET(i);
                    if (i < list->getSize() - 1) {
                        cout << ", ";
                    }
                }
                cout << "]" << endl;
            } else {
                cout << "Список '" << listName << "' не найден" << endl;
            }
        }
        else if (command == "FSER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: FSER требует имя файла" << endl;
                return;
            }
            string filename = tokens[2];
            list->serialize(filename);
            cout << "OK" << endl;
        }
        else if (command == "FDESER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: FDESER требует имя файла" << endl;
                return;
            }
            string filename = tokens[2];
            forwardLists[listName] = make_unique<ForwardList>(ForwardList::deserialize(filename));
            cout << "OK" << endl;
        }
        else {
            cout << "Неизвестная команда для списка: " << command << endl;
        }
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

void handleDoubleListCommand(const vector<string>& tokens) {
    if (tokens.size() < 3 && tokens[0] != "LSIZE" && tokens[0] != "LPRINT" && 
        tokens[0] != "LPOPFRONT" && tokens[0] != "LPOPBACK" &&
        tokens[0] != "LFRONT" && tokens[0] != "LBACK") {
        cout << "Ошибка: Недостаточно аргументов. Формат: LPUSH list_name value" << endl;
        return;
    }
    
    string command = tokens[0];
    string listName = tokens[1];
    
    auto& list = doubleLists[listName];
    if (!list) {
        list = make_unique<DoubleLinkedList>();
    }
    
    try {
        if (command == "LPUSH") {
            if (tokens.size() < 3) {
                cout << "Ошибка: LPUSH требует значение" << endl;
                return;
            }
            string value = tokens[2];
            if (list->LPUSH(value)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "LPUSHFRONT") {
            if (tokens.size() < 3) {
                cout << "Ошибка: LPUSHFRONT требует значение" << endl;
                return;
            }
            string value = tokens[2];
            if (list->pushFront(value)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "LINSERTAFTER") {
            if (tokens.size() < 4) {
                cout << "Ошибка: LINSERTAFTER требует индекс и значение" << endl;
                return;
            }
            int index = safeStoi(tokens[2]);
            string value = tokens[3];
            if (list->insertAfter(value, index)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "LINSERTBEFORE") {
            if (tokens.size() < 4) {
                cout << "Ошибка: LINSERTBEFORE требует индекс и значение" << endl;
                return;
            }
            int index = safeStoi(tokens[2]);
            string value = tokens[3];
            if (list->insertBefore(value, index)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "LDEL") {
            if (tokens.size() < 3) {
                cout << "Ошибка: LDEL требует значение" << endl;
                return;
            }
            string value = tokens[2];
            if (list->LDEL(value)) {
                cout << "OK" << endl;
            } else {
                cout << "Значение не найдено" << endl;
            }
        }
        else if (command == "LPOPFRONT") {
            if (list->popFront()) {
                cout << "OK" << endl;
            }
        }
        else if (command == "LPOPBACK") {
            if (list->popBack()) {
                cout << "OK" << endl;
            }
        }
        else if (command == "LREMOVEAT") {
            if (tokens.size() < 3) {
                cout << "Ошибка: LREMOVEAT требует индекс" << endl;
                return;
            }
            int index = safeStoi(tokens[2]);
            if (list->removeAt(index)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "LGET") {
            if (tokens.size() < 3) {
                cout << "Ошибка: LGET требует индекс" << endl;
                return;
            }
            int index = safeStoi(tokens[2]);
            string value = list->LGET(index);
            cout << value << endl;
        }
        else if (command == "LPOPAT") {
            if (tokens.size() < 3) {
                cout << "Ошибка: LPOPAT требует индекс" << endl;
                return;
            }
            int index = safeStoi(tokens[2]);
            string value = list->popAt(index);
            cout << value << endl;
        }
        else if (command == "LFRONT") {
            string value = list->front();
            cout << value << endl;
        }
        else if (command == "LBACK") {
            string value = list->back();
            cout << value << endl;
        }
        else if (command == "LFIND") {
            if (tokens.size() < 3) {
                cout << "Ошибка: LFIND требует значение" << endl;
                return;
            }
            string value = tokens[2];
            int index = list->findIndexByValue(value);
            if (index != -1) {
                cout << index << endl;
            } else {
                cout << "Значение не найдено" << endl;
            }
        }
        else if (command == "LSIZE") {
            cout << list->getLength() << endl;
        }
        else if (command == "LPRINT") {
            if (list) {
                cout << "DoubleLinkedList (size: " << list->getLength() << "): [";
                for (size_t i = 0; i < list->getLength(); i++) {
                    cout << list->LGET(i);
                    if (i < list->getLength() - 1) {
                        cout << ", ";
                    }
                }
                cout << "]" << endl;
            } else {
                cout << "Список '" << listName << "' не найден" << endl;
            }
        }
        else if (command == "LSER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: LSER требует имя файла" << endl;
                return;
            }
            string filename = tokens[2];
            list->serialize(filename);
            cout << "OK" << endl;
        }
        else if (command == "LDESER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: LDESER требует имя файла" << endl;
                return;
            }
            string filename = tokens[2];
            doubleLists[listName] = make_unique<DoubleLinkedList>(DoubleLinkedList::deserialize(filename));
            cout << "OK" << endl;
        }
        else {
            cout << "Неизвестная команда для списка: " << command << endl;
        }
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

void handleStackCommand(const vector<string>& tokens) {
    if (tokens.size() < 2) {
        cout << "Ошибка: Недостаточно аргументов. Формат: SPUSH stack_name value" << endl;
        return;
    }
    
    string command = tokens[0];
    string stackName = tokens[1];
    
    auto& stack = stacks[stackName];
    if (!stack) {
        stack = make_unique<Stack>();
    }
    
    try {
        if (command == "SPUSH") {
            if (tokens.size() < 3) {
                cout << "Ошибка: SPUSH требует значение" << endl;
                return;
            }
            string value = tokens[2];
            if (stack->SPUSH(value)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "SPOP") {
            if (stack->isEmpty()) {
                cout << "Стек '" << stackName << "' пуст" << endl;
                return;
            }
            string value = stack->SPOP();
            cout << value << endl;
        }
        else if (command == "SPEEK") {
            if (stack->isEmpty()) {
                cout << "Стек '" << stackName << "' пуст" << endl;
                return;
            }
            string value = stack->peek();
            cout << value << endl;
        }
        else if (command == "SSIZE") {
            cout << stack->getSize() << endl;
        }
        else if (command == "SPRINT") {
            if (stack) {
                cout << "Stack (size: " << stack->getSize() << "): [";
                // Для вывода стека создаем копию
                Stack temp = *stack;
                vector<string> elements;
                while (!temp.isEmpty()) {
                    elements.push_back(temp.SPOP());
                }
                
                // Выводим в обратном порядке (сверху вниз)
                for (auto it = elements.rbegin(); it != elements.rend(); ++it) {
                    cout << *it;
                    if (next(it) != elements.rend()) {
                        cout << ", ";
                    }
                }
                cout << "]" << endl;
            } else {
                cout << "Стек '" << stackName << "' не найден" << endl;
            }
        }
        else if (command == "SSER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: SSER требует имя файла" << endl;
                return;
            }
            string filename = tokens[2];
            stack->serialize(filename);
            cout << "OK" << endl;
        }
        else if (command == "SDESER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: SDESER требует имя файла" << endl;
                return;
            }
            string filename = tokens[2];
            stacks[stackName] = make_unique<Stack>(Stack::deserialize(filename));
            cout << "OK" << endl;
        }
        else {
            cout << "Неизвестная команда для стека: " << command << endl;
        }
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

void handleQueueCommand(const vector<string>& tokens) {
    if (tokens.size() < 2) {
        cout << "Ошибка: Недостаточно аргументов. Формат: QPUSH queue_name value" << endl;
        return;
    }
    
    string command = tokens[0];
    string queueName = tokens[1];
    
    auto& queue = queues[queueName];
    if (!queue) {
        queue = make_unique<Queue>();
    }
    
    try {
        if (command == "QPUSH") {
            if (tokens.size() < 3) {
                cout << "Ошибка: QPUSH требует значение" << endl;
                return;
            }
            string value = tokens[2];
            if (queue->QPUSH(value)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "QPOP") {
            if (queue->isEmpty()) {
                cout << "Очередь '" << queueName << "' пуста" << endl;
                return;
            }
            string value = queue->QPOP();
            cout << value << endl;
        }
        else if (command == "QPEEK") {
            if (queue->isEmpty()) {
                cout << "Очередь '" << queueName << "' пуста" << endl;
                return;
            }
            string value = queue->front();
            cout << value << endl;
        }
        else if (command == "QSIZE") {
            cout << queue->getSize() << endl;
        }
        else if (command == "QPRINT") {
            if (queue) {
                cout << "Queue (size: " << queue->getSize() << "): [";
                // Для вывода очереди создаем копию
                Queue temp = *queue;
                vector<string> elements;
                while (!temp.isEmpty()) {
                    elements.push_back(temp.QPOP());
                }
                
                for (size_t i = 0; i < elements.size(); i++) {
                    cout << elements[i];
                    if (i < elements.size() - 1) {
                        cout << ", ";
                    }
                }
                cout << "]" << endl;
            } else {
                cout << "Очередь '" << queueName << "' не найдена" << endl;
            }
        }
        else if (command == "QSER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: QSER требует имя файла" << endl;
                return;
            }
            string filename = tokens[2];
            queue->serialize(filename);
            cout << "OK" << endl;
        }
        else if (command == "QDESER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: QDESER требует имя файла" << endl;
                return;
            }
            string filename = tokens[2];
            queues[queueName] = make_unique<Queue>(Queue::deserialize(filename));
            cout << "OK" << endl;
        }
        else {
            cout << "Неизвестная команда для очереди: " << command << endl;
        }
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

void handleTreeCommand(const vector<string>& tokens) {
    if (tokens.size() < 2) {
        cout << "Ошибка: Недостаточно аргументов. Формат: TINSERT tree_name value" << endl;
        return;
    }
    
    string command = tokens[0];
    string treeName = tokens[1];
    
    auto& tree = trees[treeName];
    if (!tree) {
        tree = make_unique<FullBinaryTree>();
    }
    
    try {
        if (command == "TINSERT") {
            if (tokens.size() < 3) {
                cout << "Ошибка: TINSERT требует значение" << endl;
                return;
            }
            int key = safeStoi(tokens[2]);
            if (tree->TINSERT(key)) {
                cout << "OK" << endl;
            }
        }
        else if (command == "TGET") {
            if (tokens.size() < 3) {
                cout << "Ошибка: TGET требует значение" << endl;
                return;
            }
            int key = safeStoi(tokens[2]);
            int value = tree->TGET(key);
            cout << value << endl;
        }
        else if (command == "TCONTAINS") {
            if (tokens.size() < 3) {
                cout << "Ошибка: TCONTAINS требует значение" << endl;
                return;
            }
            int key = safeStoi(tokens[2]);
            bool exists = tree->contains(key);
            cout << (exists ? "TRUE" : "FALSE") << endl;
        }
        else if (command == "TISFULL") {
            bool isFull = tree->TISFULL();
            cout << (isFull ? "TRUE" : "FALSE") << endl;
        }
        else if (command == "TREMOVE") {
            if (tokens.size() < 3) {
                cout << "Ошибка: TREMOVE требует значение" << endl;
                return;
            }
            int key = safeStoi(tokens[2]);
            if (tree->remove(key)) {
                cout << "OK" << endl;
            } else {
                cout << "Ключ не найден" << endl;
            }
        }
        else if (command == "TSIZE") {
            cout << tree->countNodes() << endl;
        }
        else if (command == "TPRINT") {
            if (tree) {
                cout << "FullBinaryTree (size: " << tree->countNodes() << "): [";
                vector<int> elements;
                tree->inorderTraversal([&](int key) {
                    elements.push_back(key);
                });
                
                for (size_t i = 0; i < elements.size(); i++) {
                    cout << elements[i];
                    if (i < elements.size() - 1) {
                        cout << ", ";
                    }
                }
                cout << "]" << endl;
            } else {
                cout << "Дерево '" << treeName << "' не найдено" << endl;
            }
        }
        else if (command == "TSER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: TSER требует имя файла" << endl;
                return;
            }
            string filename = tokens[2];
            tree->serialize(filename);
            cout << "OK" << endl;
        }
        else if (command == "TDESER") {
            if (tokens.size() < 3) {
                cout << "Ошибка: TDESER требует имя файла" << endl;
                return;
            }
            string filename = tokens[2];
            trees[treeName] = make_unique<FullBinaryTree>(FullBinaryTree::deserialize(filename));
            cout << "OK" << endl;
        }
        else {
            cout << "Неизвестная команда для дерева: " << command << endl;
        }
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

void processQuery(const string& query) {
    stringstream ss(query);
    vector<string> tokens;
    string token;
    
    while (ss >> token) {
        tokens.push_back(token);
    }
    
    if (tokens.empty()) return;
    
    string command = tokens[0];
    
    try {
        if (command[0] == 'M') {
            handleArrayCommand(tokens);
        }
        else if (command[0] == 'F') {
            handleForwardListCommand(tokens);
        }
        else if (command[0] == 'L') {
            handleDoubleListCommand(tokens);
        }
        else if (command[0] == 'S') {
            handleStackCommand(tokens);
        }
        else if (command[0] == 'Q') {
            handleQueueCommand(tokens);
        }
        else if (command[0] == 'T') {
            handleTreeCommand(tokens);
        }
        else if (command == "HELP") {
            cout << "Список команд:" << endl;
            cout << "  M: MPUSH, MINSERT, MGET, MREAD, MSET, MDEL, MSIZE, MPRINT, MSER, MDESER" << endl;
            cout << "  F: FPUSH, FPUSHFRONT, FINSERTAFTER, FINSERTBEFORE, FDEL, FPOPFRONT, FPOPBACK" << endl;
            cout << "     FREMOVEAT, FREMOVEAFTER, FREMOVEBEFORE, FGET, FFRONT, FBACK, FFIND, FSIZE, FPRINT, FSER, FDESER" << endl;
            cout << "  L: LPUSH, LPUSHFRONT, LINSERTAFTER, LINSERTBEFORE, LDEL, LPOPFRONT, LPOPBACK" << endl;
            cout << "     LREMOVEAT, LGET, LPOPAT, LFRONT, LBACK, LFIND, LSIZE, LPRINT, LSER, LDESER" << endl;
            cout << "  S: SPUSH, SPOP, SPEEK, SSIZE, SPRINT, SSER, SDESER" << endl;
            cout << "  Q: QPUSH, QPOP, QPEEK, QSIZE, QPRINT, QSER, QDESER" << endl;
            cout << "  T: TINSERT, TGET, TCONTAINS, TISFULL, TREMOVE, TSIZE, TPRINT, TSER, TDESER" << endl;
            cout << "  HELP - показать эту справку" << endl;
            cout << "  EXIT - выход из программы" << endl;
        }
        else if (command == "EXIT") {
            cout << "Выход из программы..." << endl;
            exit(0);
        }
        else {
            cout << "Неизвестная команда: " << command << endl;
            cout << "Введите HELP для списка команд" << endl;
        }
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================

int main() {
    cout << "===========================================" << endl;
    cout << "СИСТЕМА УПРАВЛЕНИЯ СТРУКТУРАМИ ДАННЫХ (ООП)" << endl;
    cout << "===========================================" << endl;
    cout << "Введите команду или HELP для списка команд" << endl;
    cout << "Введите EXIT для выхода" << endl;
    cout << "===========================================" << endl;
    
    string query;
    while (true) {
        cout << "\n> ";
        getline(cin, query);
        
        if (query.empty()) {
            continue;
        }
        
        processQuery(query);
    }
    
    return 0;
}
