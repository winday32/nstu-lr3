#ifndef FULLBINARYTREE_H
#define FULLBINARYTREE_H

#include <stdexcept>
#include <string>
#include <cstddef>
#include <fstream>
#include <functional>

class FullBinaryTree {
private:
    struct BNode {
        int key = -1;
        BNode* left = nullptr;
        BNode* right = nullptr;
        BNode* parent = nullptr;
    };
    
    BNode* root = nullptr;
    
    // Приватные вспомогательные методы
    BNode* findPlaceNode(BNode* currentNode, int key) const;
    BNode* findMinNode(BNode* currentNode) const;
    int countNodesHelper(BNode* node) const;
    bool isFullTreeHelper(BNode* node) const;
    void deleteNode(BNode* node);
    BNode* copyTree(BNode* node, BNode* parent = nullptr) const;
    
public:
    // Конструкторы и деструктор
    FullBinaryTree();
    FullBinaryTree(const FullBinaryTree& other);
    FullBinaryTree(FullBinaryTree&& other) noexcept;
    ~FullBinaryTree();
    
    // Операторы присваивания
    FullBinaryTree& operator=(const FullBinaryTree& other);
    FullBinaryTree& operator=(FullBinaryTree&& other) noexcept;
    
    // Основные операции
    bool TINSERT(int key);
    int TGET(int key) const;
    bool contains(int key) const;
    bool TISFULL() const;
    
    // Удаление
    bool remove(int key);
    
    // Дополнительные операции
    int countNodes() const;
    bool isEmpty() const { return root == nullptr; }
    void clear();
    
    // Обходы дерева
    void inorderTraversal(std::function<void(int)> visit) const;
    void preorderTraversal(std::function<void(int)> visit) const;
    void postorderTraversal(std::function<void(int)> visit) const;
    
    // Сериализация/десериализация
    void serialize(const std::string& filename) const;
    static FullBinaryTree deserialize(const std::string& filename);
    
private:
    // Приватные методы для сериализации
    void serializeHelper(std::ofstream& file, BNode* node) const;
    BNode* deserializeHelper(std::ifstream& file);
};

#endif
