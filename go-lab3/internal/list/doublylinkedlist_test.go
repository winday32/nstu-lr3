package list

import "testing"

func TestDoublyLinkedListCreation(t *testing.T) {
	dl := NewDFList()
	if dl == nil {
		t.Fatal("NewDFList returned nil")
	}
	if !dl.IsEmpty() {
		t.Error("Expected empty list")
	}
	if dl.GetLength() != 0 {
		t.Errorf("Expected length 0, got %d", dl.GetLength())
	}
}

func TestDoublyLinkedListAddNodeHead(t *testing.T) {
	dl := NewDFList()
	dl.AddNodeHead("first")
	
	if dl.IsEmpty() {
		t.Error("List should not be empty")
	}
	if dl.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", dl.GetLength())
	}
}

func TestDoublyLinkedListAddNodeTail(t *testing.T) {
	dl := NewDFList()
	dl.AddNodeTail("first")
	dl.AddNodeTail("second")
	
	if dl.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", dl.GetLength())
	}
}

func TestDoublyLinkedListDeleteNodeHead(t *testing.T) {
	dl := NewDFList()
	dl.AddNodeHead("first")
	dl.AddNodeTail("second")
	
	err := dl.DeleteNodeHead()
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if dl.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", dl.GetLength())
	}
}

// === ДОПОЛНИТЕЛЬНЫЕ ТЕСТЫ ДЛЯ ПОКРЫТИЯ ===

func TestDoublyLinkedListAddNodeAfter(t *testing.T) {
	dl := NewDFList()
	dl.AddNodeHead("a")
	dl.AddNodeTail("c")
	
	err := dl.AddNodeAfter("b", 0)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if dl.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", dl.GetLength())
	}
	
	val, err := dl.GetElement(1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "b" {
		t.Errorf("Expected 'b', got '%s'", val)
	}
}

func TestDoublyLinkedListAddNodeBefore(t *testing.T) {
	dl := NewDFList()
	dl.AddNodeHead("b")
	dl.AddNodeTail("c")
	
	err := dl.AddNodeBefore("a", 0)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if dl.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", dl.GetLength())
	}
	
	val, err := dl.GetElement(0)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "a" {
		t.Errorf("Expected 'a', got '%s'", val)
	}
}

func TestDoublyLinkedListDeleteNodeTail(t *testing.T) {
	dl := NewDFList()
	dl.AddNodeHead("first")
	dl.AddNodeTail("second")
	
	err := dl.DeleteNodeTail()
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if dl.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", dl.GetLength())
	}
	
	val, err := dl.GetElement(0)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "first" {
		t.Errorf("Expected 'first', got '%s'", val)
	}
}

func TestDoublyLinkedListDeleteNodeAt(t *testing.T) {
	dl := NewDFList()
	dl.AddNodeTail("a")
	dl.AddNodeTail("b")
	dl.AddNodeTail("c")
	
	err := dl.DeleteNodeAt(1) // delete "b"
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if dl.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", dl.GetLength())
	}
	
	val, err := dl.GetElement(0)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "a" {
		t.Errorf("Expected 'a', got '%s'", val)
	}
	
	val, err = dl.GetElement(1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "c" {
		t.Errorf("Expected 'c', got '%s'", val)
	}
}

func TestDoublyLinkedListDeleteNodeByValue(t *testing.T) {
	dl := NewDFList()
	dl.AddNodeTail("a")
	dl.AddNodeTail("b")
	dl.AddNodeTail("c")
	
	err := dl.DeleteNodeByValue("b")
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if dl.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", dl.GetLength())
	}
}

func TestDoublyLinkedListGetElement(t *testing.T) {
	dl := NewDFList()
	dl.AddNodeTail("a")
	dl.AddNodeTail("b")
	dl.AddNodeTail("c")
	
	val, err := dl.GetElement(1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "b" {
		t.Errorf("Expected 'b', got '%s'", val)
	}
}

func TestDoublyLinkedListGetAllKeys(t *testing.T) {
	dl := NewDFList()
	dl.AddNodeTail("a")
	dl.AddNodeTail("b")
	dl.AddNodeTail("c")
	
	keys := dl.GetAllKeys()
	if len(keys) != 3 {
		t.Errorf("Expected 3 keys, got %d", len(keys))
	}
	if keys[0] != "a" || keys[1] != "b" || keys[2] != "c" {
		t.Errorf("Keys mismatch: %v", keys)
	}
}

func TestDoublyLinkedListPrint(t *testing.T) {
	dl := NewDFList()
	// Не должно паниковать на пустом списке
	dl.Print()
	
	dl.AddNodeHead("test")
	dl.Print()
}

// === ТЕСТЫ ГРАНИЧНЫХ СЛУЧАЕВ ===

func TestDoublyLinkedListAddNodeAfterInvalid(t *testing.T) {
	dl := NewDFList()
	
	// Неверный индекс на пустом списке
	err := dl.AddNodeAfter("test", 0)
	if err == nil {
		t.Error("Expected error for empty list")
	}
	
	dl.AddNodeHead("a")
	// Неверный индекс
	err = dl.AddNodeAfter("b", 5)
	if err == nil {
		t.Error("Expected error for invalid index")
	}
	
	err = dl.AddNodeAfter("b", -1)
	if err == nil {
		t.Error("Expected error for negative index")
	}
}

func TestDoublyLinkedListAddNodeBeforeInvalid(t *testing.T) {
	dl := NewDFList()
	
	// Добавление перед индексом 0 на пустом списке должно работать через AddNodeHead
	// Но прямой вызов AddNodeBefore с индексом 0 должен дать ошибку
	dl.AddNodeHead("a")
	// Неверный индекс
	err := dl.AddNodeBefore("b", 5)
	if err == nil {
		t.Error("Expected error for invalid index")
	}
	
	err = dl.AddNodeBefore("b", -1)
	if err == nil {
		t.Error("Expected error for negative index")
	}
}

func TestDoublyLinkedListDeleteNodeAtInvalid(t *testing.T) {
	dl := NewDFList()
	
	// Удаление из пустого списка
	err := dl.DeleteNodeAt(0)
	if err == nil {
		t.Error("Expected error for empty list")
	}
	
	dl.AddNodeHead("a")
	// Неверный индекс
	err = dl.DeleteNodeAt(5)
	if err == nil {
		t.Error("Expected error for invalid index")
	}
	
	err = dl.DeleteNodeAt(-1)
	if err == nil {
		t.Error("Expected error for negative index")
	}
}

func TestDoublyLinkedListDeleteNodeHeadEmpty(t *testing.T) {
	dl := NewDFList()
	
	err := dl.DeleteNodeHead()
	if err == nil {
		t.Error("Expected error for empty list")
	}
}

func TestDoublyLinkedListDeleteNodeTailEmpty(t *testing.T) {
	dl := NewDFList()
	
	err := dl.DeleteNodeTail()
	if err == nil {
		t.Error("Expected error for empty list")
	}
}

func TestDoublyLinkedListDeleteNodeByValueNotFound(t *testing.T) {
	dl := NewDFList()
	dl.AddNodeHead("a")
	
	err := dl.DeleteNodeByValue("b")
	if err == nil {
		t.Error("Expected error for value not found")
	}
}

func TestDoublyLinkedListGetElementInvalid(t *testing.T) {
	dl := NewDFList()
	
	// Пустой список
	_, err := dl.GetElement(0)
	if err == nil {
		t.Error("Expected error for empty list")
	}
	
	dl.AddNodeHead("a")
	// Неверный индекс
	_, err = dl.GetElement(5)
	if err == nil {
		t.Error("Expected error for invalid index")
	}
	
	_, err = dl.GetElement(-1)
	if err == nil {
		t.Error("Expected error for negative index")
	}
}

func TestDoublyLinkedListComplexOperations(t *testing.T) {
	dl := NewDFList()
	
	// Добавляем в начало и конец
	dl.AddNodeHead("b")
	dl.AddNodeHead("a")
	dl.AddNodeTail("c")
	
	if dl.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", dl.GetLength())
	}
	
	// Добавляем в середину
	dl.AddNodeAfter("b2", 1)
	dl.AddNodeBefore("a2", 1)
	
	if dl.GetLength() != 5 {
		t.Errorf("Expected length 5, got %d", dl.GetLength())
	}
	
	// Удаляем из разных позиций
	dl.DeleteNodeHead()
	dl.DeleteNodeTail()
	dl.DeleteNodeAt(1)
	
	if dl.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", dl.GetLength())
	}
	
	// Проверяем оставшиеся элементы
	keys := dl.GetAllKeys()
	if len(keys) != 2 {
		t.Errorf("Expected 2 keys, got %d", len(keys))
	}
}

// === BENCHMARK ТЕСТЫ ===

func BenchmarkDoublyLinkedListAddNodeTail(b *testing.B) {
	dl := NewDFList()
	for i := 0; i < b.N; i++ {
		dl.AddNodeTail("node")
	}
}

func BenchmarkDoublyLinkedListAddNodeHead(b *testing.B) {
	dl := NewDFList()
	for i := 0; i < b.N; i++ {
		dl.AddNodeHead("node")
	}
}

func BenchmarkDoublyLinkedListGetElement(b *testing.B) {
	dl := NewDFList()
	for i := 0; i < 1000; i++ {
		dl.AddNodeTail("node")
	}
	
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		dl.GetElement(i % 1000)
	}
}

func BenchmarkDoublyLinkedListDeleteNodeHead(b *testing.B) {
	dl := NewDFList()
	for i := 0; i < b.N+1; i++ {
		dl.AddNodeTail("node")
	}
	
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		dl.DeleteNodeHead()
	}
}
