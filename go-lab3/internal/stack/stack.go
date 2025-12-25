package stack

import (
	"errors"
	"fmt"
)

const MaxSize = 1000

// SNode - узел стека
type SNode struct {
	Key  string
	Next *SNode
}

// Stack - структура стека
type Stack struct {
	Head *SNode
	Size int
}

// NewStack создает новый стек
func NewStack() *Stack {
	return &Stack{}
}

// Push добавляет элемент на вершину стека
func (s *Stack) Push(data string) error {
	if s.Size >= MaxSize {
		return errors.New("переполнение стека")
	}
	
	newNode := &SNode{Key: data, Next: s.Head}
	s.Head = newNode
	s.Size++
	return nil
}

// Pop извлекает элемент с вершины стека
func (s *Stack) Pop() (string, error) {
	if s.Head == nil {
		return "", errors.New("стек пустой")
	}
	
	oldHead := s.Head
	data := oldHead.Key
	s.Head = oldHead.Next
	s.Size--
	
	return data, nil
}

// Peek просматривает элемент на вершине стека без удаления
func (s *Stack) Peek() (string, error) {
	if s.Head == nil {
		return "", errors.New("стек пустой")
	}
	return s.Head.Key, nil
}

// IsEmpty проверяет, пуст ли стек
func (s *Stack) IsEmpty() bool {
	return s.Head == nil
}

// IsFull проверяет, заполнен ли стек
func (s *Stack) IsFull() bool {
	return s.Size >= MaxSize
}

// GetSize возвращает текущий размер стека
func (s *Stack) GetSize() int {
	return s.Size
}

// Clear очищает стек
func (s *Stack) Clear() {
	s.Head = nil
	s.Size = 0
}

// Print выводит стек на экран
func (s *Stack) Print() {
	fmt.Printf("Stack (size: %d): [", s.Size)
	current := s.Head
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
func (s *Stack) GetAllKeys() []string {
	keys := make([]string, 0, s.Size)
	current := s.Head
	for current != nil {
		keys = append(keys, current.Key)
		current = current.Next
	}
	return keys
}
