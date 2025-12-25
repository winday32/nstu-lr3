package queue

import "testing"

func TestQueueCreation(t *testing.T) {
	q := NewQueue()
	if q == nil {
		t.Fatal("NewQueue returned nil")
	}
	if !q.IsEmpty() {
		t.Error("Expected empty queue")
	}
	if q.GetSize() != 0 {
		t.Errorf("Expected size 0, got %d", q.GetSize())
	}
	if q.IsFull() {
		t.Error("Expected not full queue initially")
	}
}

func TestQueueEnqueueDequeue(t *testing.T) {
	q := NewQueue()

	err := q.Enqueue("first")
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if q.GetSize() != 1 {
		t.Errorf("Expected size 1, got %d", q.GetSize())
	}
	if q.IsEmpty() {
		t.Error("Queue should not be empty")
	}

	err = q.Enqueue("second")
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if q.GetSize() != 2 {
		t.Errorf("Expected size 2, got %d", q.GetSize())
	}

	front, err := q.Front()
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if front != "first" {
		t.Errorf("Expected 'first', got '%s'", front)
	}

	val, err := q.Dequeue()
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "first" {
		t.Errorf("Expected 'first', got '%s'", val)
	}
	if q.GetSize() != 1 {
		t.Errorf("Expected size 1, got %d", q.GetSize())
	}

	val, err = q.Dequeue()
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "second" {
		t.Errorf("Expected 'second', got '%s'", val)
	}
	if !q.IsEmpty() {
		t.Error("Queue should be empty")
	}
}

// === ДОПОЛНИТЕЛЬНЫЕ ТЕСТЫ ДЛЯ ПОКРЫТИЯ ===

func TestQueueEmptyDequeue(t *testing.T) {
	q := NewQueue()

	_, err := q.Dequeue()
	if err == nil {
		t.Error("Expected error for empty queue")
	}
}

func TestQueueEmptyFront(t *testing.T) {
	q := NewQueue()

	_, err := q.Front()
	if err == nil {
		t.Error("Expected error for empty queue")
	}
}

func TestQueueClear(t *testing.T) {
	q := NewQueue()
	q.Enqueue("a")
	q.Enqueue("b")
	q.Enqueue("c")

	if q.GetSize() != 3 {
		t.Errorf("Expected size 3, got %d", q.GetSize())
	}

	q.Clear()
	if !q.IsEmpty() {
		t.Error("Expected empty queue after clear")
	}
	if q.GetSize() != 0 {
		t.Errorf("Expected size 0, got %d", q.GetSize())
	}
}

func TestQueueIsFull(t *testing.T) {
	q := NewQueue()

	// Заполняем очередь до MaxSize (1000)
	for i := 0; i < 1000; i++ {
		err := q.Enqueue("item")
		if err != nil {
			t.Errorf("Unexpected error at enqueue %d: %v", i, err)
		}
	}

	if !q.IsFull() {
		t.Error("Expected full queue")
	}
	if q.GetSize() != 1000 {
		t.Errorf("Expected size 1000, got %d", q.GetSize())
	}

	// Попытка добавить ещё один элемент
	err := q.Enqueue("overflow")
	if err == nil {
		t.Error("Expected error for queue overflow")
	}
}

func TestQueueCircularBehavior(t *testing.T) {
	q := NewQueue()

	// Заполняем и опустошаем несколько раз
	for cycle := 0; cycle < 3; cycle++ {
		// Заполняем
		for i := 0; i < 500; i++ {
			err := q.Enqueue("item")
			if err != nil {
				t.Errorf("Cycle %d, enqueue %d: %v", cycle, i, err)
			}
		}

		// Опустошаем
		for i := 0; i < 500; i++ {
			_, err := q.Dequeue()
			if err != nil {
				t.Errorf("Cycle %d, dequeue %d: %v", cycle, i, err)
			}
		}

		if !q.IsEmpty() {
			t.Errorf("Cycle %d: Expected empty queue", cycle)
		}
	}
}

func TestQueueGetAllKeys(t *testing.T) {
	q := NewQueue()
	q.Enqueue("a")
	q.Enqueue("b")
	q.Enqueue("c")

	keys := q.GetAllKeys()
	if len(keys) != 3 {
		t.Errorf("Expected 3 keys, got %d", len(keys))
	}
	// Порядок FIFO: первый добавленный первый
	if keys[0] != "a" || keys[1] != "b" || keys[2] != "c" {
		t.Errorf("Keys order mismatch: %v", keys)
	}
}

func TestQueuePrint(t *testing.T) {
	q := NewQueue()
	// Не должно паниковать на пустой очереди
	q.Print()
	
	q.Enqueue("test")
	q.Print()
}

func TestQueueMultipleOperations(t *testing.T) {
	q := NewQueue()
	
	// Серия операций
	q.Enqueue("a")
	q.Enqueue("b")
	
	front, _ := q.Front()
	if front != "a" {
		t.Errorf("Expected 'a', got '%s'", front)
	}
	
	q.Dequeue()
	
	front, _ = q.Front()
	if front != "b" {
		t.Errorf("Expected 'b', got '%s'", front)
	}
	
	q.Enqueue("c")
	q.Enqueue("d")
	
	if q.GetSize() != 3 {
		t.Errorf("Expected size 3, got %d", q.GetSize())
	}
	
	q.Clear()
	
	if !q.IsEmpty() {
		t.Error("Expected empty queue after clear")
	}
}

func TestQueueEdgeCases(t *testing.T) {
	q := NewQueue()
	
	// Dequeue, Front на пустой очереди
	_, err := q.Dequeue()
	if err == nil {
		t.Error("Expected error for Dequeue on empty queue")
	}
	
	_, err = q.Front()
	if err == nil {
		t.Error("Expected error for Front on empty queue")
	}
	
	// Enqueue до заполнения
	for i := 0; i < 1000; i++ {
		err := q.Enqueue("item")
		if err != nil {
			t.Errorf("Unexpected error at enqueue %d: %v", i, err)
		}
	}
	
	// Попытка enqueue на полную очередь
	err = q.Enqueue("extra")
	if err == nil {
		t.Error("Expected error for Enqueue on full queue")
	}
	
	// Dequeue всех элементов
	for i := 0; i < 1000; i++ {
		_, err := q.Dequeue()
		if err != nil {
			t.Errorf("Unexpected error at dequeue %d: %v", i, err)
		}
	}
	
	if !q.IsEmpty() {
		t.Error("Expected empty queue after dequeuing all")
	}
	
	// Проверка циклического поведения
	q.Enqueue("x")
	q.Dequeue()
	q.Enqueue("y")
	
	front, _ := q.Front()
	if front != "y" {
		t.Errorf("Expected 'y', got '%s'", front)
	}
}

// === BENCHMARK ТЕСТЫ ===

func BenchmarkQueueEnqueue(b *testing.B) {
	q := NewQueue()
	for i := 0; i < b.N; i++ {
		q.Enqueue("item")
	}
}

func BenchmarkQueueDequeue(b *testing.B) {
	q := NewQueue()
	for i := 0; i < 1000; i++ {
		q.Enqueue("item")
	}

	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		q.Dequeue()
		// Чтобы не опустошить очередь полностью
		if i%100 == 0 {
			q.Enqueue("item")
		}
	}
}

func BenchmarkQueueFront(b *testing.B) {
	q := NewQueue()
	q.Enqueue("item")

	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		q.Front()
	}
}

func BenchmarkQueueClear(b *testing.B) {
	q := NewQueue()
	for i := 0; i < 1000; i++ {
		q.Enqueue("item")
	}

	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		q.Clear()
		// Заполняем снова для следующей итерации
		for j := 0; j < 1000; j++ {
			q.Enqueue("item")
		}
	}
}
