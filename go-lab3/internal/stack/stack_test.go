package stack

import "testing"

func TestStackCreation(t *testing.T) {
	st := NewStack()
	if st == nil {
		t.Fatal("NewStack returned nil")
	}
	if !st.IsEmpty() {
		t.Error("Expected empty stack")
	}
	if st.GetSize() != 0 {
		t.Errorf("Expected size 0, got %d", st.GetSize())
	}
	if st.IsFull() {
		t.Error("Expected not full stack initially")
	}
}

func TestStackPushPop(t *testing.T) {
	st := NewStack()

	err := st.Push("first")
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if st.GetSize() != 1 {
		t.Errorf("Expected size 1, got %d", st.GetSize())
	}
	if st.IsEmpty() {
		t.Error("Stack should not be empty")
	}

	err = st.Push("second")
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if st.GetSize() != 2 {
		t.Errorf("Expected size 2, got %d", st.GetSize())
	}

	top, err := st.Peek()
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if top != "second" {
		t.Errorf("Expected 'second', got '%s'", top)
	}

	val, err := st.Pop()
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "second" {
		t.Errorf("Expected 'second', got '%s'", val)
	}
	if st.GetSize() != 1 {
		t.Errorf("Expected size 1, got %d", st.GetSize())
	}

	val, err = st.Pop()
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "first" {
		t.Errorf("Expected 'first', got '%s'", val)
	}
	if !st.IsEmpty() {
		t.Error("Stack should be empty")
	}
}

// === ДОПОЛНИТЕЛЬНЫЕ ТЕСТЫ ДЛЯ ПОКРЫТИЯ ===

func TestStackEmptyPop(t *testing.T) {
	st := NewStack()

	_, err := st.Pop()
	if err == nil {
		t.Error("Expected error for empty stack")
	}
}

func TestStackEmptyPeek(t *testing.T) {
	st := NewStack()

	_, err := st.Peek()
	if err == nil {
		t.Error("Expected error for empty stack")
	}
}

func TestStackClear(t *testing.T) {
	st := NewStack()
	st.Push("a")
	st.Push("b")
	st.Push("c")

	if st.GetSize() != 3 {
		t.Errorf("Expected size 3, got %d", st.GetSize())
	}

	st.Clear()
	if !st.IsEmpty() {
		t.Error("Expected empty stack after clear")
	}
	if st.GetSize() != 0 {
		t.Errorf("Expected size 0, got %d", st.GetSize())
	}
}

func TestStackIsFull(t *testing.T) {
	st := NewStack()

	// Заполняем стек до MaxSize (1000)
	for i := 0; i < 1000; i++ {
		err := st.Push("item")
		if err != nil {
			t.Errorf("Unexpected error at push %d: %v", i, err)
		}
	}

	if !st.IsFull() {
		t.Error("Expected full stack")
	}
	if st.GetSize() != 1000 {
		t.Errorf("Expected size 1000, got %d", st.GetSize())
	}

	// Попытка добавить ещё один элемент
	err := st.Push("overflow")
	if err == nil {
		t.Error("Expected error for stack overflow")
	}
}

func TestStackGetAllKeys(t *testing.T) {
	st := NewStack()
	st.Push("a")
	st.Push("b")
	st.Push("c")

	keys := st.GetAllKeys()
	if len(keys) != 3 {
		t.Errorf("Expected 3 keys, got %d", len(keys))
	}
	// Порядок LIFO: последний добавленный первый
	if keys[0] != "c" || keys[1] != "b" || keys[2] != "a" {
		t.Errorf("Keys order mismatch: %v", keys)
	}
}

func TestStackPrint(t *testing.T) {
	st := NewStack()
	// Не должно паниковать на пустом стеке
	st.Print()
	
	st.Push("test")
	st.Print()
}

func TestStackMultipleOperations(t *testing.T) {
	st := NewStack()
	
	// Серия операций
	st.Push("a")
	st.Push("b")
	
	top, _ := st.Peek()
	if top != "b" {
		t.Errorf("Expected 'b', got '%s'", top)
	}
	
	st.Pop()
	
	top, _ = st.Peek()
	if top != "a" {
		t.Errorf("Expected 'a', got '%s'", top)
	}
	
	st.Push("c")
	st.Push("d")
	
	if st.GetSize() != 3 {
		t.Errorf("Expected size 3, got %d", st.GetSize())
	}
	
	st.Clear()
	
	if !st.IsEmpty() {
		t.Error("Expected empty stack after clear")
	}
}

func TestStackEdgeCases(t *testing.T) {
	st := NewStack()
	
	// Push, Pop, Peek на пустом стеке
	_, err := st.Pop()
	if err == nil {
		t.Error("Expected error for Pop on empty stack")
	}
	
	_, err = st.Peek()
	if err == nil {
		t.Error("Expected error for Peek on empty stack")
	}
	
	// Push до заполнения
	for i := 0; i < 1000; i++ {
		err := st.Push("item")
		if err != nil {
			t.Errorf("Unexpected error at push %d: %v", i, err)
		}
	}
	
	// Попытка push на полный стек
	err = st.Push("extra")
	if err == nil {
		t.Error("Expected error for Push on full stack")
	}
	
	// Pop всех элементов
	for i := 0; i < 1000; i++ {
		_, err := st.Pop()
		if err != nil {
			t.Errorf("Unexpected error at pop %d: %v", i, err)
		}
	}
	
	if !st.IsEmpty() {
		t.Error("Expected empty stack after popping all")
	}
}

// === BENCHMARK ТЕСТЫ ===

func BenchmarkStackPush(b *testing.B) {
	st := NewStack()
	for i := 0; i < b.N; i++ {
		st.Push("item")
	}
}

func BenchmarkStackPop(b *testing.B) {
	st := NewStack()
	for i := 0; i < 1000; i++ {
		st.Push("item")
	}

	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		st.Pop()
		// Чтобы не опустошить стек полностью
		if i%100 == 0 {
			st.Push("item")
		}
	}
}

func BenchmarkStackPeek(b *testing.B) {
	st := NewStack()
	st.Push("item")

	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		st.Peek()
	}
}

func BenchmarkStackClear(b *testing.B) {
	st := NewStack()
	for i := 0; i < 1000; i++ {
		st.Push("item")
	}

	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		st.Clear()
		// Заполняем снова для следующей итерации
		for j := 0; j < 1000; j++ {
			st.Push("item")
		}
	}
}
