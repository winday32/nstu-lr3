package list

import (
	"errors"
	"fmt"
)

// FNode - узел односвязного списка
type FNode struct {
	Key  string
	Next *FNode
}

// ForwardList - односвязный список
type ForwardList struct {
	Head *FNode
	Tail *FNode
	Size int
}

// NewForwardList создает новый односвязный список
func NewForwardList() *ForwardList {
	return &ForwardList{}
}

// validatePosition проверяет корректность позиции
func (l *ForwardList) validatePosition(position int, allowEnd bool) error {
	maxPos := l.Size
	if !allowEnd {
		maxPos = l.Size - 1
	}
	if position < 0 || position > maxPos {
		return errors.New("индекс за пределами списка")
	}
	return nil
}

// getNodeAt возвращает узел по позиции
func (l *ForwardList) getNodeAt(position int) (*FNode, error) {
	if err := l.validatePosition(position, false); err != nil {
		return nil, err
	}
	
	current := l.Head
	for i := 0; i < position; i++ {
		current = current.Next
	}
	return current, nil
}

// PushBack добавляет элемент в конец списка
func (l *ForwardList) PushBack(key string) {
	newNode := &FNode{Key: key}
	
	if l.Head == nil {
		l.Head = newNode
		l.Tail = newNode
	} else {
		l.Tail.Next = newNode
		l.Tail = newNode
	}
	l.Size++
}

// PushFront добавляет элемент в начало списка
func (l *ForwardList) PushFront(key string) {
	newNode := &FNode{Key: key, Next: l.Head}
	
	if l.Head == nil {
		l.Tail = newNode
	}
	l.Head = newNode
	l.Size++
}

// InsertBefore вставляет элемент перед указанной позицией
func (l *ForwardList) InsertBefore(key string, position int) error {
	if position == 0 {
		l.PushFront(key)
		return nil
	}
	
	if err := l.validatePosition(position, false); err != nil {
		return err
	}
	
	// Получаем узел перед позицией вставки
	prev, _ := l.getNodeAt(position - 1)
	newNode := &FNode{Key: key, Next: prev.Next}
	prev.Next = newNode
	
	if newNode.Next == nil {
		l.Tail = newNode
	}
	l.Size++
	return nil
}

// InsertAfter вставляет элемент после указанной позиции
func (l *ForwardList) InsertAfter(key string, position int) error {
	if err := l.validatePosition(position, false); err != nil {
		return err
	}
	
	if position == l.Size-1 {
		l.PushBack(key)
		return nil
	}
	
	current, _ := l.getNodeAt(position)
	newNode := &FNode{Key: key, Next: current.Next}
	current.Next = newNode
	l.Size++
	return nil
}

// PopFront удаляет первый элемент
func (l *ForwardList) PopFront() error {
	if l.Head == nil {
		return errors.New("список пустой")
	}
	
	l.Head = l.Head.Next
	if l.Head == nil {
		l.Tail = nil
	}
	l.Size--
	return nil
}

// RemoveByValue удаляет элемент по значению (первое вхождение)
func (l *ForwardList) RemoveByValue(value string) bool {
	if l.Head == nil {
		return false
	}
	
	// Проверка первого элемента
	if l.Head.Key == value {
		l.Head = l.Head.Next
		if l.Head == nil {
			l.Tail = nil
		}
		l.Size--
		return true
	}
	
	// Поиск элемента в остальной части списка
	current := l.Head
	for current.Next != nil && current.Next.Key != value {
		current = current.Next
	}
	
	if current.Next != nil {
		current.Next = current.Next.Next
		if current.Next == nil {
			l.Tail = current
		}
		l.Size--
		return true
	}
	
	return false
}

// FindByValue ищет узел по значению
func (l *ForwardList) FindByValue(value string) *FNode {
	current := l.Head
	for current != nil {
		if current.Key == value {
			return current
		}
		current = current.Next
	}
	return nil
}

// GetAt возвращает элемент по индексу
func (l *ForwardList) GetAt(index int) (string, error) {
	node, err := l.getNodeAt(index)
	if err != nil {
		return "", err
	}
	return node.Key, nil
}

// GetSize возвращает размер списка
func (l *ForwardList) GetSize() int {
	return l.Size
}

// IsEmpty проверяет, пуст ли список
func (l *ForwardList) IsEmpty() bool {
	return l.Head == nil
}

// Print выводит список на экран
func (l *ForwardList) Print() {
	fmt.Printf("ForwardList (size: %d): [", l.Size)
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
func (l *ForwardList) GetAllKeys() []string {
	keys := make([]string, 0, l.Size)
	current := l.Head
	for current != nil {
		keys = append(keys, current.Key)
		current = current.Next
	}
	return keys
}
