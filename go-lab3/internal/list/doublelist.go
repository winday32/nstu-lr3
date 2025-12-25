package list

import (
	"errors"
	"fmt"
)

// DFNode - узел двусвязного списка
type DFNode struct {
	Key  string
	Next *DFNode
	Prev *DFNode
}

// DFList - двусвязный список
type DFList struct {
	Head   *DFNode
	Tail   *DFNode
	Length int
}

// NewDFList создает новый двусвязный список
func NewDFList() *DFList {
	return &DFList{}
}

// validateIndex проверяет корректность индекса
func (l *DFList) validateIndex(index int, allowEnd bool) error {
	maxIndex := l.Length
	if !allowEnd {
		maxIndex = l.Length - 1
	}
	if index < 0 || index > maxIndex {
		return errors.New("индекс больше возможного")
	}
	return nil
}

// getNodeAt возвращает узел по индексу (оптимизированный поиск с середины)
func (l *DFList) getNodeAt(index int) (*DFNode, error) {
	if err := l.validateIndex(index, false); err != nil {
		return nil, err
	}
	
	// Выбор оптимального направления поиска
	if index <= l.Length/2 {
		// Поиск от начала списка
		current := l.Head
		for i := 0; i < index; i++ {
			current = current.Next
		}
		return current, nil
	} else {
		// Поиск от конца списка
		current := l.Tail
		for i := l.Length - 1; i > index; i-- {
			current = current.Prev
		}
		return current, nil
	}
}

// AddNodeAfter добавляет узел после указанного индекса
func (l *DFList) AddNodeAfter(key string, index int) error {
	if err := l.validateIndex(index, false); err != nil {
		return err
	}
	
	current, _ := l.getNodeAt(index)
	newNode := &DFNode{Key: key}
	
	// Вставка нового узла
	newNode.Next = current.Next
	newNode.Prev = current
	
	if current.Next != nil {
		current.Next.Prev = newNode
	} else {
		// Если вставляем после последнего элемента
		l.Tail = newNode
	}
	current.Next = newNode
	
	l.Length++
	return nil
}

// AddNodeBefore добавляет узел перед указанным индексом
func (l *DFList) AddNodeBefore(key string, index int) error {
	if index == 0 {
		l.AddNodeHead(key)
		return nil
	}
	return l.AddNodeAfter(key, index-1)
}

// AddNodeHead добавляет узел в начало списка
func (l *DFList) AddNodeHead(key string) {
	newNode := &DFNode{Key: key, Next: l.Head}
	
	if l.Head != nil {
		l.Head.Prev = newNode
	} else {
		// Если список был пуст
		l.Tail = newNode
	}
	l.Head = newNode
	l.Length++
}

// AddNodeTail добавляет узел в конец списка
func (l *DFList) AddNodeTail(key string) {
	newNode := &DFNode{Key: key, Prev: l.Tail}
	
	if l.Tail != nil {
		l.Tail.Next = newNode
	} else {
		// Если список был пуст
		l.Head = newNode
	}
	l.Tail = newNode
	l.Length++
}

// DeleteNodeAt удаляет узел по индексу
func (l *DFList) DeleteNodeAt(index int) error {
	if err := l.validateIndex(index, false); err != nil {
		return err
	}
	
	if index == 0 {
		return l.DeleteNodeHead()
	} else if index == l.Length-1 {
		return l.DeleteNodeTail()
	}
	
	// Удаление из середины списка
	toDelete, _ := l.getNodeAt(index)
	toDelete.Prev.Next = toDelete.Next
	toDelete.Next.Prev = toDelete.Prev
	l.Length--
	
	return nil
}

// DeleteNodeHead удаляет первый узел
func (l *DFList) DeleteNodeHead() error {
	if l.Head == nil {
		return errors.New("список пустой")
	}
	
	l.Head = l.Head.Next
	if l.Head != nil {
		l.Head.Prev = nil
	} else {
		// Если список стал пустым
		l.Tail = nil
	}
	
	l.Length--
	return nil
}

// DeleteNodeTail удаляет последний узел
func (l *DFList) DeleteNodeTail() error {
	if l.Tail == nil {
		return errors.New("список пустой")
	}
	
	l.Tail = l.Tail.Prev
	if l.Tail != nil {
		l.Tail.Next = nil
	} else {
		// Если список стал пустым
		l.Head = nil
	}
	
	l.Length--
	return nil
}

// DeleteNodeByValue удаляет узел по значению (первое вхождение)
func (l *DFList) DeleteNodeByValue(key string) error {
	current := l.Head
	index := 0
	
	for current != nil {
		if current.Key == key {
			return l.DeleteNodeAt(index)
		}
		current = current.Next
		index++
	}
	return errors.New("ключ не найден")
}

// GetElement возвращает значение узла по индексу
func (l *DFList) GetElement(index int) (string, error) {
	node, err := l.getNodeAt(index)
	if err != nil {
		return "", err
	}
	return node.Key, nil
}

// GetLength возвращает длину списка
func (l *DFList) GetLength() int {
	return l.Length
}

// IsEmpty проверяет, пуст ли список
func (l *DFList) IsEmpty() bool {
	return l.Head == nil
}

// Print выводит список на экран
func (l *DFList) Print() {
	fmt.Printf("DoubleLinkedList (size: %d): [", l.Length)
	current := l.Head
	for current != nil {
		fmt.Print(current.Key)
		if current.Next != nil {
			fmt.Print(", ")
		}
		current = current.Next
	}
	fmt.Println("]")
}

// GetAllKeys возвращает все ключи (для fileio)
func (l *DFList) GetAllKeys() []string {
	keys := make([]string, 0, l.Length)
	current := l.Head
	for current != nil {
		keys = append(keys, current.Key)
		current = current.Next
	}
	return keys
}
