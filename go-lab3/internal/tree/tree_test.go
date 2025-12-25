package tree

import "testing"

func TestBinaryTreeCreation(t *testing.T) {
	bt := NewBTree()
	if bt == nil {
		t.Fatal("NewBTree returned nil")
	}
}

func TestBinaryTreeAddNode(t *testing.T) {
	bt := NewBTree()

	err := bt.AddNode(50)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}

	err = bt.AddNode(30)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}

	err = bt.AddNode(70)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}

	err = bt.AddNode(50) // Дубликат
	if err == nil {
		t.Error("Expected error for duplicate key")
	}
}

func TestBinaryTreeGet(t *testing.T) {
	bt := NewBTree()
	bt.AddNode(50)
	bt.AddNode(30)
	bt.AddNode(70)
	bt.AddNode(20)
	bt.AddNode(40)

	val, err := bt.Get(50)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != 50 {
		t.Errorf("Expected 50, got %d", val)
	}

	val, err = bt.Get(30)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != 30 {
		t.Errorf("Expected 30, got %d", val)
	}

	val, err = bt.Get(20)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != 20 {
		t.Errorf("Expected 20, got %d", val)
	}
}

func TestBinaryTreeDeleteNode(t *testing.T) {
	bt := NewBTree()
	
	bt.AddNode(50)
	bt.AddNode(30)
	bt.AddNode(70)
	bt.AddNode(20)
	bt.AddNode(40)
	bt.AddNode(80)

	err := bt.DeleteNode(20) // Удаление листа
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	
	_, err = bt.Get(20)
	if err == nil {
		t.Error("Expected error for deleted key")
	}

	err = bt.DeleteNode(70) // Узел с одним потомком
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	
	_, err = bt.Get(70)
	if err == nil {
		t.Error("Expected error for deleted key")
	}
	
	val, err := bt.Get(80)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != 80 {
		t.Errorf("Expected 80, got %d", val)
	}
}

func TestBinaryTreeIsFull(t *testing.T) {
	bt := NewBTree()
	
	// Полное бинарное дерево
	bt.AddNode(50)
	bt.AddNode(30)
	bt.AddNode(70)
	bt.AddNode(20)
	bt.AddNode(40)
	bt.AddNode(60)
	bt.AddNode(80)

	if !bt.IsFull() {
		t.Error("Expected full binary tree")
	}

	bt.DeleteNode(80)
	if bt.IsFull() {
		t.Error("Expected not full after deletion")
	}
}

func TestBinaryTreeGetAllKeysBFS(t *testing.T) {
	bt := NewBTree()
	
	bt.AddNode(50)
	bt.AddNode(30)
	bt.AddNode(70)
	bt.AddNode(20)
	bt.AddNode(40)
	bt.AddNode(80)

	keys := bt.GetAllKeysBFS()
	expected := []int{50, 30, 70, 20, 40, 80}
	if len(keys) != len(expected) {
		t.Errorf("Expected %d keys, got %d", len(expected), len(keys))
	}
}

func TestBinaryTreePrint(t *testing.T) {
	bt := NewBTree()
	// Не должно паниковать на пустом дереве
	bt.Print()
	
	bt.AddNode(50)
	bt.AddNode(30)
	bt.Print()
}

func TestBinaryTreeEmptyTree(t *testing.T) {
	bt := NewBTree()

	_, err := bt.Get(50)
	if err == nil {
		t.Error("Expected error for Get on empty tree")
	}

	err = bt.DeleteNode(50)
	if err == nil {
		t.Error("Expected error for DeleteNode on empty tree")
	}

	if bt.IsFull() {
		t.Error("Empty tree should not be full")
	}

	keys := bt.GetAllKeysBFS()
	if len(keys) != 0 {
		t.Errorf("Expected empty keys slice, got %v", keys)
	}
}

func TestBinaryTreeGetNotFound(t *testing.T) {
	bt := NewBTree()
	bt.AddNode(50)
	bt.AddNode(30)
	bt.AddNode(70)

	_, err := bt.Get(100) // Не существует
	if err == nil {
		t.Error("Expected error for key not found")
	}
}

func TestBinaryTreeDeleteNotFound(t *testing.T) {
	bt := NewBTree()
	bt.AddNode(50)
	bt.AddNode(30)
	bt.AddNode(70)

	err := bt.DeleteNode(100) // Не существует
	if err == nil {
		t.Error("Expected error for key not found")
	}
}

func BenchmarkBinaryTreeAddNode(b *testing.B) {
	bt := NewBTree()
	
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		bt.AddNode(i)
	}
}

func BenchmarkBinaryTreeGet(b *testing.B) {
	bt := NewBTree()
	
	// Создаем дерево с 1000 элементами
	for i := 0; i < 1000; i++ {
		bt.AddNode(i * 2)
	}

	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		bt.Get((i % 500) * 2)
	}
}
