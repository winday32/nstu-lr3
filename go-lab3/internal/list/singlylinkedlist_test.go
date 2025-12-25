package list

import "testing"

func TestSinglyLinkedListCreation(t *testing.T) {
	sl := NewForwardList()
	if sl == nil {
		t.Fatal("NewForwardList returned nil")
	}
	if !sl.IsEmpty() {
		t.Error("Expected empty list")
	}
	if sl.GetSize() != 0 {
		t.Errorf("Expected size 0, got %d", sl.GetSize())
	}
}

func TestSinglyLinkedListPushBack(t *testing.T) {
	sl := NewForwardList()
	sl.PushBack("first")
	
	if sl.IsEmpty() {
		t.Error("List should not be empty")
	}
	if sl.GetSize() != 1 {
		t.Errorf("Expected size 1, got %d", sl.GetSize())
	}
}

func TestSinglyLinkedListPushFront(t *testing.T) {
	sl := NewForwardList()
	sl.PushFront("first")
	sl.PushFront("second")
	
	if sl.GetSize() != 2 {
		t.Errorf("Expected size 2, got %d", sl.GetSize())
	}
}

func TestSinglyLinkedListPopFront(t *testing.T) {
	sl := NewForwardList()
	sl.PushBack("first")
	sl.PushBack("second")
	
	err := sl.PopFront()
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if sl.GetSize() != 1 {
		t.Errorf("Expected size 1, got %d", sl.GetSize())
	}
}

func TestSinglyLinkedListInsertBefore(t *testing.T) {
	sl := NewForwardList()
	sl.PushBack("a")
	sl.PushBack("c")
	
	err := sl.InsertBefore("b", 1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if sl.GetSize() != 3 {
		t.Errorf("Expected size 3, got %d", sl.GetSize())
	}
	
	val, err := sl.GetAt(1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "b" {
		t.Errorf("Expected 'b', got '%s'", val)
	}
}

func TestSinglyLinkedListInsertAfter(t *testing.T) {
	sl := NewForwardList()
	sl.PushBack("a")
	sl.PushBack("c")
	
	err := sl.InsertAfter("b", 0)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if sl.GetSize() != 3 {
		t.Errorf("Expected size 3, got %d", sl.GetSize())
	}
	
	val, err := sl.GetAt(1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "b" {
		t.Errorf("Expected 'b', got '%s'", val)
	}
}

func TestSinglyLinkedListRemoveByValue(t *testing.T) {
	sl := NewForwardList()
	sl.PushBack("a")
	sl.PushBack("b")
	sl.PushBack("c")
	
	removed := sl.RemoveByValue("b")
	if !removed {
		t.Error("Expected true for value found")
	}
	if sl.GetSize() != 2 {
		t.Errorf("Expected size 2, got %d", sl.GetSize())
	}
}

func TestSinglyLinkedListFindByValue(t *testing.T) {
	sl := NewForwardList()
	sl.PushBack("a")
	sl.PushBack("b")
	sl.PushBack("c")
	
	node := sl.FindByValue("b")
	if node == nil {
		t.Error("Expected non-nil node")
	}
	if node.Key != "b" {
		t.Errorf("Expected 'b', got '%s'", node.Key)
	}
}

func TestSinglyLinkedListGetAt(t *testing.T) {
	sl := NewForwardList()
	sl.PushBack("a")
	sl.PushBack("b")
	sl.PushBack("c")
	
	val, err := sl.GetAt(1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "b" {
		t.Errorf("Expected 'b', got '%s'", val)
	}
}

func TestSinglyLinkedListGetAllKeys(t *testing.T) {
	sl := NewForwardList()
	sl.PushBack("a")
	sl.PushBack("b")
	sl.PushBack("c")
	
	keys := sl.GetAllKeys()
	if len(keys) != 3 {
		t.Errorf("Expected 3 keys, got %d", len(keys))
	}
	if keys[0] != "a" || keys[1] != "b" || keys[2] != "c" {
		t.Errorf("Keys mismatch: %v", keys)
	}
}

func TestSinglyLinkedListPrint(t *testing.T) {
	sl := NewForwardList()
	// Не должно паниковать на пустом списке
	sl.Print()
	
	sl.PushBack("test")
	sl.Print()
}

// === ТЕСТЫ ГРАНИЧНЫХ СЛУЧАЕВ ===

func TestSinglyLinkedListInsertBeforeInvalid(t *testing.T) {
	sl := NewForwardList()
	
	// InsertBefore с позицией 0 на пустом списке должно работать (вызывает PushFront)
	err := sl.InsertBefore("test", 0)
	if err != nil {
		t.Errorf("InsertBefore on empty list should work, got error: %v", err)
	}
	if sl.GetSize() != 1 {
		t.Errorf("Expected size 1 after InsertBefore on empty list, got %d", sl.GetSize())
	}
	
	// Сбрасываем
	sl = NewForwardList()
	sl.PushBack("a")
	// Неверная позиция
	err = sl.InsertBefore("b", 5)
	if err == nil {
		t.Error("Expected error for invalid position")
	}
	
	err = sl.InsertBefore("b", -1)
	if err == nil {
		t.Error("Expected error for negative position")
	}
}

func TestSinglyLinkedListInsertAfterInvalid(t *testing.T) {
	sl := NewForwardList()
	
	// Неверная позиция на пустом списке
	err := sl.InsertAfter("test", 0)
	if err == nil {
		t.Error("Expected error for empty list")
	}
	
	sl.PushBack("a")
	// Неверная позиция
	err = sl.InsertAfter("b", 5)
	if err == nil {
		t.Error("Expected error for invalid position")
	}
	
	err = sl.InsertAfter("b", -1)
	if err == nil {
		t.Error("Expected error for negative position")
	}
}

func TestSinglyLinkedListPopFrontEmpty(t *testing.T) {
	sl := NewForwardList()
	
	err := sl.PopFront()
	if err == nil {
		t.Error("Expected error for empty list")
	}
}

func TestSinglyLinkedListRemoveByValueNotFound(t *testing.T) {
	sl := NewForwardList()
	sl.PushBack("a")
	
	removed := sl.RemoveByValue("b")
	if removed {
		t.Error("Expected false for value not found")
	}
}

func TestSinglyLinkedListGetAtInvalid(t *testing.T) {
	sl := NewForwardList()
	
	// Пустой список
	_, err := sl.GetAt(0)
	if err == nil {
		t.Error("Expected error for empty list")
	}
	
	sl.PushBack("a")
	// Неверный индекс
	_, err = sl.GetAt(5)
	if err == nil {
		t.Error("Expected error for invalid index")
	}
	
	_, err = sl.GetAt(-1)
	if err == nil {
		t.Error("Expected error for negative index")
	}
}

func TestSinglyLinkedListFindByValueEmpty(t *testing.T) {
	sl := NewForwardList()
	
	node := sl.FindByValue("test")
	if node != nil {
		t.Error("Expected nil for empty list")
	}
}
