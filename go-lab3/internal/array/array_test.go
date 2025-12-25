package array

import "testing"

func TestArrayCreation(t *testing.T) {
	arr := NewArray(10)
	if arr == nil {
		t.Fatal("NewArray returned nil")
	}
	if arr.GetLength() != 0 {
		t.Errorf("Expected length 0, got %d", arr.GetLength())
	}
}

func TestArrayAddElementEnd(t *testing.T) {
	arr := NewArray(5)
	
	arr.AddElementEnd("first")
	arr.AddElementEnd("second")
	arr.AddElementEnd("third")
	
	if arr.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", arr.GetLength())
	}
	
	val1, err1 := arr.GetElement(0)
	if err1 != nil {
		t.Errorf("Unexpected error: %v", err1)
	}
	if val1 != "first" {
		t.Errorf("Expected 'first', got '%s'", val1)
	}
	
	val3, err3 := arr.GetElement(2)
	if err3 != nil {
		t.Errorf("Unexpected error: %v", err3)
	}
	if val3 != "third" {
		t.Errorf("Expected 'third', got '%s'", val3)
	}
}

func TestArrayGetElementInvalidIndex(t *testing.T) {
	arr := NewArray(5)
	arr.AddElementEnd("test")
	
	_, err := arr.GetElement(-1)
	if err == nil {
		t.Error("Expected error for index -1")
	}
	
	_, err = arr.GetElement(10)
	if err == nil {
		t.Error("Expected error for index 10")
	}
}

func TestArraySetKey(t *testing.T) {
	arr := NewArray(5)
	arr.AddElementEnd("original")
	
	err := arr.SetKey("modified", 0)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	
	val, _ := arr.GetElement(0)
	if val != "modified" {
		t.Errorf("Expected 'modified', got '%s'", val)
	}
}

func TestArrayDeleteElement(t *testing.T) {
	arr := NewArray(5)
	arr.AddElementEnd("a")
	arr.AddElementEnd("b")
	arr.AddElementEnd("c")
	
	err := arr.DeleteElement(1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	
	if arr.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", arr.GetLength())
	}
}

func TestArrayAddElementAtIndex(t *testing.T) {
	arr := NewArray(5)
	arr.AddElementEnd("a")
	arr.AddElementEnd("c")
	
	err := arr.AddElementAtIndex("b", 1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	
	if arr.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", arr.GetLength())
	}
	
	val, _ := arr.GetElement(1)
	if val != "b" {
		t.Errorf("Expected 'b', got '%s'", val)
	}
}

func TestArrayPrint(t *testing.T) {
	arr := NewArray(5)
	arr.AddElementEnd("test")
	// Просто проверяем, что не паникует
	arr.Print()
}

func TestArrayGetElements(t *testing.T) {
	arr := NewArray(5)
	arr.AddElementEnd("a")
	arr.AddElementEnd("b")
	arr.AddElementEnd("c")
	
	elements := arr.GetElements()
	if len(elements) != 3 {
		t.Errorf("Expected 3 elements, got %d", len(elements))
	}
}

// === ДОПОЛНИТЕЛЬНЫЕ ТЕСТЫ ДЛЯ ПОКРЫТИЯ ===

func TestArrayExtend(t *testing.T) {
	arr := NewArray(2) // Маленькая начальная емкость
	arr.AddElementEnd("a")
	arr.AddElementEnd("b")
	arr.AddElementEnd("c") // Должно вызвать extend()
	
	if arr.GetLength() != 3 {
		t.Errorf("Expected length 3 after extend, got %d", arr.GetLength())
	}
}

func TestArrayAddElementAtIndexAtEnd(t *testing.T) {
	arr := NewArray(5)
	arr.AddElementEnd("a")
	arr.AddElementEnd("b")
	
	// Добавление в конец
	err := arr.AddElementAtIndex("c", 2)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if arr.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", arr.GetLength())
	}
}

func TestArrayAddElementAtIndexInvalid(t *testing.T) {
	arr := NewArray(5)
	arr.AddElementEnd("a")
	
	// Неверный индекс
	err := arr.AddElementAtIndex("b", 5)
	if err == nil {
		t.Error("Expected error for invalid index")
	}
	
	err = arr.AddElementAtIndex("b", -1)
	if err == nil {
		t.Error("Expected error for negative index")
	}
	
	// Индекс больше длины на 1 (допустимо для добавления в конец)
	err = arr.AddElementAtIndex("b", 2)
	if err == nil {
		t.Error("Expected error for index > length")
	}
}

func TestArraySetKeyInvalid(t *testing.T) {
	arr := NewArray(5)
	arr.AddElementEnd("a")
	
	// Неверный индекс
	err := arr.SetKey("b", 5)
	if err == nil {
		t.Error("Expected error for invalid index")
	}
	
	err = arr.SetKey("b", -1)
	if err == nil {
		t.Error("Expected error for negative index")
	}
	
	// Индекс равен длине (недопустимо)
	err = arr.SetKey("b", 1)
	if err == nil {
		t.Error("Expected error for index == length")
	}
}

func TestArrayDeleteElementInvalid(t *testing.T) {
	arr := NewArray(5)
	arr.AddElementEnd("a")
	
	// Неверный индекс
	err := arr.DeleteElement(5)
	if err == nil {
		t.Error("Expected error for invalid index")
	}
	
	err = arr.DeleteElement(-1)
	if err == nil {
		t.Error("Expected error for negative index")
	}
	
	// Индекс равен длине (недопустимо)
	err = arr.DeleteElement(1)
	if err == nil {
		t.Error("Expected error for index == length")
	}
}

func TestArrayEmptyOperations(t *testing.T) {
	arr := NewArray(5)
	// Проверка методов на пустом массиве
	_, err := arr.GetElement(0)
	if err == nil {
		t.Error("Expected error for empty array")
	}
	
	err = arr.DeleteElement(0)
	if err == nil {
		t.Error("Expected error for empty array")
	}
	
	err = arr.SetKey("test", 0)
	if err == nil {
		t.Error("Expected error for empty array")
	}
	
	err = arr.AddElementAtIndex("test", 1)
	if err == nil {
		t.Error("Expected error for invalid index on empty array")
	}
	
	// Но добавление в позицию 0 должно работать
	err = arr.AddElementAtIndex("test", 0)
	if err != nil {
		t.Errorf("Should allow insert at position 0: %v", err)
	}
}

func TestArrayMultipleOperations(t *testing.T) {
	arr := NewArray(2)
	
	// Добавляем, удаляем, изменяем
	arr.AddElementEnd("a")
	arr.AddElementEnd("b")
	arr.AddElementEnd("c") // Вызовет extend
	
	if arr.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", arr.GetLength())
	}
	
	arr.DeleteElement(1) // Удаляем "b"
	if arr.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", arr.GetLength())
	}
	
	arr.SetKey("modified", 0)
	val, _ := arr.GetElement(0)
	if val != "modified" {
		t.Errorf("Expected 'modified', got '%s'", val)
	}
	
	arr.AddElementAtIndex("new", 1)
	if arr.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", arr.GetLength())
	}
	
	elements := arr.GetElements()
	if len(elements) != 3 {
		t.Errorf("Expected 3 elements in GetElements, got %d", len(elements))
	}
}

func TestArrayCapacity(t *testing.T) {
	// Тест с нулевой начальной емкостью
	arr := NewArray(0)
	arr.AddElementEnd("test")
	if arr.GetLength() != 1 {
		t.Errorf("Expected length 1 with zero capacity, got %d", arr.GetLength())
	}
	
	// Тест с отрицательной емкостью (должно установиться 10)
	arr2 := NewArray(-5)
	arr2.AddElementEnd("test")
	if arr2.GetLength() != 1 {
		t.Errorf("Expected length 1 with negative capacity, got %d", arr2.GetLength())
	}
}

// === BENCHMARK ТЕСТЫ ===

func BenchmarkArrayAddElementEnd(b *testing.B) {
	arr := NewArray(b.N)
	for i := 0; i < b.N; i++ {
		arr.AddElementEnd("element")
	}
}

func BenchmarkArrayGetElement(b *testing.B) {
	arr := NewArray(1000)
	for i := 0; i < 1000; i++ {
		arr.AddElementEnd("element")
	}
	
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		arr.GetElement(i % 1000)
	}
}

func BenchmarkArrayDeleteElement(b *testing.B) {
	arr := NewArray(b.N + 1)
	for i := 0; i < b.N+1; i++ {
		arr.AddElementEnd("element")
	}
	
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		arr.DeleteElement(0)
	}
}

func BenchmarkArraySetKey(b *testing.B) {
	arr := NewArray(b.N)
	for i := 0; i < b.N; i++ {
		arr.AddElementEnd("element")
	}
	
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		arr.SetKey("modified", i%b.N)
	}
}
