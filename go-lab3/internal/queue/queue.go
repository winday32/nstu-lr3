package queue

import (
	"errors"
	"fmt"
)

const MaxSize = 1000

// Queue - кольцевая очередь с фиксированным размером
type Queue struct {
	data  []string
	head  int
	tail  int
	size  int
}

// NewQueue создает новую очередь
func NewQueue() *Queue {
	return &Queue{
		data: make([]string, MaxSize),
		head: 0,
		tail: -1,
		size: 0,
	}
}

// Enqueue добавляет элемент в конец очереди
func (q *Queue) Enqueue(value string) error {
	if q.size >= MaxSize {
		return errors.New("переполнение очереди")
	}
	
	// Циклическое перемещение индекса tail
	q.tail = (q.tail + 1) % MaxSize
	q.data[q.tail] = value
	q.size++
	return nil
}

// Dequeue извлекает элемент из начала очереди
func (q *Queue) Dequeue() (string, error) {
	if q.size == 0 {
		return "", errors.New("очередь пустая")
	}
	
	value := q.data[q.head]
	// Циклическое перемещение индекса head
	q.head = (q.head + 1) % MaxSize
	q.size--
	return value, nil
}

// Front возвращает значение первого элемента без удаления
func (q *Queue) Front() (string, error) {
	if q.size == 0 {
		return "", errors.New("очередь пустая")
	}
	return q.data[q.head], nil
}

// IsEmpty проверяет, пуста ли очередь
func (q *Queue) IsEmpty() bool {
	return q.size == 0
}

// IsFull проверяет, заполнена ли очередь
func (q *Queue) IsFull() bool {
	return q.size >= MaxSize
}

// GetSize возвращает текущий размер очереди
func (q *Queue) GetSize() int {
	return q.size
}

// Clear очищает очередь
func (q *Queue) Clear() {
	q.head = 0
	q.tail = -1
	q.size = 0
}

// Print выводит очередь на экран
func (q *Queue) Print() {
	fmt.Printf("Queue (size: %d): [", q.size)
	if q.size > 0 {
		current := q.head
		for i := 0; i < q.size; i++ {
			fmt.Print(q.data[current])
			if i < q.size-1 {
				fmt.Print(", ")
			}
			current = (current + 1) % MaxSize
		}
	}
	fmt.Println("]")
}

// GetAllKeys возвращает все ключи (для fileio)
func (q *Queue) GetAllKeys() []string {
	keys := make([]string, 0, q.size)
	if q.size > 0 {
		current := q.head
		for i := 0; i < q.size; i++ {
			keys = append(keys, q.data[current])
			current = (current + 1) % MaxSize
		}
	}
	return keys
}
