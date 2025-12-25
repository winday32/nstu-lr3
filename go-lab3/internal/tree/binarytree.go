package tree

import (
	"errors"
	"fmt"
)

// BNode - узел бинарного дерева поиска
type BNode struct {
	Key    int
	Left   *BNode
	Right  *BNode
	Parent *BNode
}

// BTree - бинарное дерево поиска
type BTree struct {
	Root *BNode
}

// NewBTree создает новое бинарное дерево
func NewBTree() *BTree {
	return &BTree{}
}

// findPlaceNode находит место для вставки узла или существующий узел
func findPlaceNode(currentNode *BNode, key int) *BNode {
	if currentNode == nil {
		return nil
	}
	if currentNode.Key > key {
		// Если место найдено слева, иначе рекурсивный поиск в левом поддереве
		if currentNode.Left == nil {
			return currentNode
		}
		return findPlaceNode(currentNode.Left, key)
	}
	if currentNode.Key < key {
		// Если место найдено справа, иначе рекурсивный поиск в правом поддереве
		if currentNode.Right == nil {
			return currentNode
		}
		return findPlaceNode(currentNode.Right, key)
	}
	return currentNode // Найден узел с таким же ключом
}

// AddNode добавляет новый узел в дерево
func (t *BTree) AddNode(key int) error {
	newNode := &BNode{Key: key}
	if t.Root == nil {
		t.Root = newNode // Дерево пустое
		return nil
	}
	
	// Поиск места для вставки нового узла
	currentNode := findPlaceNode(t.Root, key)
	if currentNode.Key == key {
		return errors.New("ключ уже существует в дереве")
	}
	
	if currentNode.Key > key {
		// Вставка в левое поддерево
		currentNode.Left = newNode
		newNode.Parent = currentNode
	} else {
		// Вставка в правое поддерево
		currentNode.Right = newNode
		newNode.Parent = currentNode
	}
	
	return nil
}

// findNode ищет узел по ключу в дереве
func (t *BTree) findNode(key int) (*BNode, error) {
	if t.Root == nil {
		return nil, errors.New("дерево пустое")
	}
	
	currentNode := findPlaceNode(t.Root, key)
	if currentNode == nil || currentNode.Key != key {
		return nil, errors.New("ключ не найден в дереве")
	}
	return currentNode, nil
}

// findMinNode находит узел с минимальным ключом в поддереве
func findMinNode(currentNode *BNode) *BNode {
	if currentNode.Left == nil {
		return currentNode
	}
	return findMinNode(currentNode.Left)
}

// DeleteNode удаляет узел по ключу из дереве
func (t *BTree) DeleteNode(key int) error {
	if t.Root == nil {
		return errors.New("дерево пустое")
	}
	
	currentNode, err := t.findNode(key)
	if err != nil {
		return err
	}
	
	// Случай 1: Узел без детей (лист)
	if currentNode.Left == nil && currentNode.Right == nil {
		if currentNode.Parent != nil {
			// Обновление ссылки родителя
			if currentNode.Parent.Left == currentNode {
				currentNode.Parent.Left = nil
			} else {
				currentNode.Parent.Right = nil
			}
		} else {
			// Удаление корня дерева
			t.Root = nil
		}
		
	// Случай 2: Узел с только левым ребенком
	} else if currentNode.Left != nil && currentNode.Right == nil {
		if currentNode.Parent != nil {
			if currentNode.Parent.Left == currentNode {
				currentNode.Parent.Left = currentNode.Left
			} else {
				currentNode.Parent.Right = currentNode.Left
			}
		} else {
			t.Root = currentNode.Left
		}
		currentNode.Left.Parent = currentNode.Parent
		
	// Случай 3: Узел с только правым ребенком
	} else if currentNode.Left == nil && currentNode.Right != nil {
		if currentNode.Parent != nil {
			if currentNode.Parent.Left == currentNode {
				currentNode.Parent.Left = currentNode.Right
			} else {
				currentNode.Parent.Right = currentNode.Right
			}
		} else {
			t.Root = currentNode.Right
		}
		currentNode.Right.Parent = currentNode.Parent
		
	// Случай 4: Узел с двумя детьми
	} else {
		// Находим преемника (минимальный узел в правом поддереве)
		successor := findMinNode(currentNode.Right)
		currentNode.Key = successor.Key // Копируем ключ преемника
		
		// Удаляем преемника из его позиции
		if successor.Parent != nil {
			if successor.Parent.Left == successor {
				successor.Parent.Left = successor.Right
			} else {
				successor.Parent.Right = successor.Right
			}
		}
		
		if successor.Right != nil {
			successor.Right.Parent = successor.Parent
		}
	}
	
	return nil
}

// countInnerNodes подсчитывает количество внутренних узлов (узлов с хотя бы одним ребенком)
func countInnerNodes(currentNode *BNode) int {
	if currentNode == nil || (currentNode.Left == nil && currentNode.Right == nil) {
		return 0
	}
	return countInnerNodes(currentNode.Left) + countInnerNodes(currentNode.Right) + 1
}

// countLeavesNodes подсчитывает количество листьев (узлов без детей)
func countLeavesNodes(currentNode *BNode) int {
	if currentNode == nil {
		return 0
	}
	if currentNode.Left == nil && currentNode.Right == nil {
		return 1
	}
	return countLeavesNodes(currentNode.Left) + countLeavesNodes(currentNode.Right)
}

// IsFull проверяет, является ли дерево полным бинарным деревом
func (t *BTree) IsFull() bool {
	// В полном бинарном дереве количество внутренних узлов + 1 = количество листьев
	return countInnerNodes(t.Root)+1 == countLeavesNodes(t.Root)
}

// Get возвращает значение узла по ключу
func (t *BTree) Get(key int) (int, error) {
	node, err := t.findNode(key)
	if err != nil {
		return 0, err
	}
	return node.Key, nil
}

// printHelper вспомогательная рекурсивная функция для вывода дерева (обход в порядке инфикс)
func printHelper(node *BNode) {
	if node != nil {
		printHelper(node.Left) // Рекурсивный вызов для левого поддерева
		fmt.Printf("%d ", node.Key) // Вывод текущего узла
		printHelper(node.Right) // Рекурсивный вызов для правого поддерева
	}
}

// Print выводит дерево на экран
func (t *BTree) Print() {
	fmt.Print("BTree: [")
	printHelper(t.Root)
	fmt.Println("]")
}

// GetAllKeysBFS возвращает все ключи в порядке обхода в ширину (для fileio)
func (t *BTree) GetAllKeysBFS() []int {
	keys := make([]int, 0)
	if t.Root == nil {
		return keys
	}
	
	queue := []*BNode{t.Root}
	for len(queue) > 0 {
		current := queue[0]
		queue = queue[1:]
		
		keys = append(keys, current.Key)
		
		if current.Left != nil {
			queue = append(queue, current.Left)
		}
		if current.Right != nil {
			queue = append(queue, current.Right)
		}
	}
	
	return keys
}

// IsEmpty проверяет, пусто ли дерево
func (t *BTree) IsEmpty() bool {
	return t.Root == nil
}
