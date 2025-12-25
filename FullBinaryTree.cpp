#include "FullBinaryTree.h"
#include <iostream>
#include <algorithm>
#include <queue>
#include <stack>

using namespace std;

// Приватные вспомогательные методы

FullBinaryTree::BNode* FullBinaryTree::findPlaceNode(BNode* currentNode, int key) const {
    if (currentNode == nullptr) {
        return nullptr;
    }
    
    if (currentNode->key == key) {
        return currentNode;
    }
    
    if (currentNode->key > key) {
        if (currentNode->left == nullptr) {
            return currentNode;
        }
        return findPlaceNode(currentNode->left, key);
    }
    
    if (currentNode->right == nullptr) {
        return currentNode;
    }
    return findPlaceNode(currentNode->right, key);
}

FullBinaryTree::BNode* FullBinaryTree::findMinNode(BNode* currentNode) const {
    if (!currentNode) return nullptr;
    return currentNode->left == nullptr ? currentNode : findMinNode(currentNode->left);
}

int FullBinaryTree::countNodesHelper(BNode* node) const {
    if (!node) return 0;
    return 1 + countNodesHelper(node->left) + countNodesHelper(node->right);
}

bool FullBinaryTree::isFullTreeHelper(BNode* node) const {
    if (!node) return true;
    
    if (!node->left && !node->right) return true;
    
    if (node->left && node->right) {
        return isFullTreeHelper(node->left) && isFullTreeHelper(node->right);
    }
    
    return false;
}

void FullBinaryTree::deleteNode(BNode* node) {
    if (node) {
        deleteNode(node->left);
        deleteNode(node->right);
        delete node;
    }
}

FullBinaryTree::BNode* FullBinaryTree::copyTree(BNode* node, BNode* parent) const {
    if (!node) return nullptr;
    
    BNode* newNode = new BNode;
    newNode->key = node->key;
    newNode->parent = parent;
    newNode->left = copyTree(node->left, newNode);
    newNode->right = copyTree(node->right, newNode);
    
    return newNode;
}

// Конструкторы и деструктор

FullBinaryTree::FullBinaryTree() : root(nullptr) {}

FullBinaryTree::FullBinaryTree(const FullBinaryTree& other) : root(nullptr) {
    root = copyTree(other.root, nullptr);
}

FullBinaryTree::FullBinaryTree(FullBinaryTree&& other) noexcept 
    : root(other.root) {
    other.root = nullptr;
}

FullBinaryTree::~FullBinaryTree() {
    clear();
}

// Операторы присваивания

FullBinaryTree& FullBinaryTree::operator=(const FullBinaryTree& other) {
    if (this != &other) {
        clear();
        root = copyTree(other.root, nullptr);
    }
    return *this;
}

FullBinaryTree& FullBinaryTree::operator=(FullBinaryTree&& other) noexcept {
    if (this != &other) {
        clear();
        root = other.root;
        other.root = nullptr;
    }
    return *this;
}

// Основные операции

bool FullBinaryTree::TINSERT(int key) {
    BNode* newNode = new BNode;
    newNode->key = key;
    newNode->left = nullptr;
    newNode->right = nullptr;
    newNode->parent = nullptr;
    
    if (root == nullptr) {
        root = newNode;
        return true;
    }
    
    BNode* parentNode = findPlaceNode(root, key);
    
    if (!parentNode) {
        delete newNode;
        throw runtime_error("Ошибка при поиске места для вставки");
    }
    
    if (parentNode->key == key) {
        delete newNode;
        throw runtime_error("Ключ " + to_string(key) + " уже существует в дереве");
    }
    
    if (parentNode->key > key) {
        parentNode->left = newNode;
        newNode->parent = parentNode;
    } else {
        parentNode->right = newNode;
        newNode->parent = parentNode;
    }
    
    return true;
}

int FullBinaryTree::TGET(int key) const {
    if (!root) {
        throw runtime_error("Дерево пустое");
    }
    
    BNode* node = findPlaceNode(root, key);
    if (!node || node->key != key) {
        throw runtime_error("Ключ " + to_string(key) + " не найден в дереве");
    }
    
    return node->key;
}

bool FullBinaryTree::contains(int key) const {
    if (!root) return false;
    
    BNode* node = findPlaceNode(root, key);
    return node && node->key == key;
}

bool FullBinaryTree::TISFULL() const {
    return isFullTreeHelper(root);
}

// Удаление

bool FullBinaryTree::remove(int key) {
    if (!root) return false;
    
    BNode* node = findPlaceNode(root, key);
    if (!node || node->key != key) {
        return false;
    }
    
    // Узел найден, выполняем удаление
    if (!node->left && !node->right) {
        // Лист
        if (node->parent) {
            if (node->parent->left == node) {
                node->parent->left = nullptr;
            } else {
                node->parent->right = nullptr;
            }
        } else {
            root = nullptr;
        }
        delete node;
    } else if (node->left && !node->right) {
        // Только левый ребенок
        if (node->parent) {
            if (node->parent->left == node) {
                node->parent->left = node->left;
            } else {
                node->parent->right = node->left;
            }
        } else {
            root = node->left;
        }
        node->left->parent = node->parent;
        delete node;
    } else if (!node->left && node->right) {
        // Только правый ребенок
        if (node->parent) {
            if (node->parent->left == node) {
                node->parent->left = node->right;
            } else {
                node->parent->right = node->right;
            }
        } else {
            root = node->right;
        }
        node->right->parent = node->parent;
        delete node;
    } else {
        // Два ребенка
        BNode* successor = findMinNode(node->right);
        node->key = successor->key;
        
        // Рекурсивно удаляем successor
        if (successor->parent->left == successor) {
            successor->parent->left = successor->right;
        } else {
            successor->parent->right = successor->right;
        }
        
        if (successor->right) {
            successor->right->parent = successor->parent;
        }
        
        delete successor;
    }
    
    return true;
}

// Дополнительные операции

int FullBinaryTree::countNodes() const {
    return countNodesHelper(root);
}

void FullBinaryTree::clear() {
    deleteNode(root);
    root = nullptr;
}

// Обходы дерева

void FullBinaryTree::inorderTraversal(std::function<void(int)> visit) const {
    function<void(BNode*)> inorder = [&](BNode* node) {
        if (node) {
            inorder(node->left);
            visit(node->key);
            inorder(node->right);
        }
    };
    inorder(root);
}

void FullBinaryTree::preorderTraversal(std::function<void(int)> visit) const {
    function<void(BNode*)> preorder = [&](BNode* node) {
        if (node) {
            visit(node->key);
            preorder(node->left);
            preorder(node->right);
        }
    };
    preorder(root);
}

void FullBinaryTree::postorderTraversal(std::function<void(int)> visit) const {
    function<void(BNode*)> postorder = [&](BNode* node) {
        if (node) {
            postorder(node->left);
            postorder(node->right);
            visit(node->key);
        }
    };
    postorder(root);
}

// Приватные методы для сериализации

void FullBinaryTree::serializeHelper(ofstream& file, BNode* node) const {
    if (!node) {
        int marker = -1;
        file.write(reinterpret_cast<const char*>(&marker), sizeof(marker));
        return;
    }
    
    file.write(reinterpret_cast<const char*>(&node->key), sizeof(node->key));
    serializeHelper(file, node->left);
    serializeHelper(file, node->right);
}

FullBinaryTree::BNode* FullBinaryTree::deserializeHelper(ifstream& file) {
    int key;
    file.read(reinterpret_cast<char*>(&key), sizeof(key));
    
    if (key == -1) {
        return nullptr;
    }
    
    BNode* node = new BNode;
    node->key = key;
    node->left = deserializeHelper(file);
    node->right = deserializeHelper(file);
    
    if (node->left) {
        node->left->parent = node;
    }
    if (node->right) {
        node->right->parent = node;
    }
    
    return node;
}

// Сериализация/десериализация

void FullBinaryTree::serialize(const std::string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Невозможно открыть файл для записи: " + filename);
    }
    
    serializeHelper(file, root);
    file.close();
}

FullBinaryTree FullBinaryTree::deserialize(const std::string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Невозможно открыть файл: " + filename);
    }
    
    FullBinaryTree tree;
    tree.root = tree.deserializeHelper(file);
    file.close();
    return tree;
}
