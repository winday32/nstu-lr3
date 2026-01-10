package main

import (
	"testing"
	"go-lab3/internal/array"
	"go-lab3/internal/hashtable"
	"go-lab3/internal/list"
	"go-lab3/internal/queue"
	"go-lab3/internal/stack"
	"go-lab3/internal/tree"
	"go-lab3/serializers"
)

func TestAllDataStructuresIntegration(t *testing.T) {
	// Просто тестируем создание и базовые операции
	
	// 1. Array
	arr := array.NewArray(10)
	arr.AddElementEnd("array_item_1")
	if arr.GetLength() != 1 {
		t.Errorf("Array length should be 1, got %d", arr.GetLength())
	}

	// 2. Doubly Linked List
	dlist := list.NewDFList()
	dlist.AddNodeTail("node1")
	if dlist.GetLength() != 1 {
		t.Errorf("DList length should be 1, got %d", dlist.GetLength())
	}

	// 3. Singly Linked List
	slist := list.NewForwardList()
	slist.PushBack("forward1")
	if slist.GetSize() != 1 {
		t.Errorf("SList size should be 1, got %d", slist.GetSize())
	}

	// 4. Stack
	st := stack.NewStack()
	st.Push("stack1")
	if st.GetSize() != 1 {
		t.Errorf("Stack size should be 1, got %d", st.GetSize())
	}

	// 5. Queue
	q := queue.NewQueue()
	q.Enqueue("queue1")
	if q.GetSize() != 1 {
		t.Errorf("Queue size should be 1, got %d", q.GetSize())
	}

	// 6. Binary Tree
	bt := tree.NewBTree()
	err := bt.AddNode(42)
	if err != nil {
		t.Errorf("Tree add error: %v", err)
	}
	val, err := bt.Get(42)
	if err != nil {
		t.Errorf("Tree get error: %v", err)
	}
	if val != 42 {
		t.Errorf("Tree value should be 42, got %d", val)
	}
	
	// 7. Hash Table (НОВАЯ СТРУКТУРА!)
	ht := hashtable.NewHashTable(10)
	ht.Insert("test_key", "test_value")
	if ht.Size() != 1 {
		t.Errorf("HashTable size should be 1, got %d", ht.Size())
	}
	
	val2, err := ht.Get("test_key")
	if err != nil {
		t.Errorf("HashTable get error: %v", err)
	}
	if val2 != "test_value" {
		t.Errorf("HashTable value should be 'test_value', got %v", val2)
	}
	
	// 8. Тестируем сериализацию хеш-таблицы
	jsonData, err := serializers.MarshalHashTableToJSON(ht)
	if err != nil {
		t.Errorf("HashTable JSON serialization error: %v", err)
	}
	if len(jsonData) == 0 {
		t.Error("HashTable JSON data is empty")
	}
	
	gobData, err := serializers.MarshalHashTableToGob(ht)
	if err != nil {
		t.Errorf("HashTable Gob serialization error: %v", err)
	}
	if len(gobData) == 0 {
		t.Error("HashTable Gob data is empty")
	}
	
	// 9. Тестируем десериализацию
	htFromJSON, err := serializers.UnmarshalHashTableFromJSON(jsonData)
	if err != nil {
		t.Errorf("HashTable JSON deserialization error: %v", err)
	}
	if htFromJSON.Size() != ht.Size() {
		t.Errorf("Deserialized HashTable size mismatch: %d vs %d", htFromJSON.Size(), ht.Size())
	}
	
	htFromGob, err := serializers.UnmarshalHashTableFromGob(gobData)
	if err != nil {
		t.Errorf("HashTable Gob deserialization error: %v", err)
	}
	if htFromGob.Size() != ht.Size() {
		t.Errorf("Deserialized HashTable size mismatch: %d vs %d", htFromGob.Size(), ht.Size())
	}
}

func TestHashTableCollisionHandling(t *testing.T) {
	// Тестируем обработку коллизий
	ht := hashtable.NewHashTable(2) // Маленькая емкость для гарантированных коллизий
	
	ht.Insert("a", 1)
	ht.Insert("b", 2)
	ht.Insert("c", 3)
	ht.Insert("d", 4)
	
	if ht.Size() != 4 {
		t.Errorf("Expected size 4, got %d", ht.Size())
	}
	
	// Проверяем все значения
	testCases := []struct {
		key   string
		value interface{}
	}{
		{"a", 1},
		{"b", 2},
		{"c", 3},
		{"d", 4},
	}
	
	for _, tc := range testCases {
		val, err := ht.Get(tc.key)
		if err != nil {
			t.Errorf("Error getting key %s: %v", tc.key, err)
		}
		if val != tc.value {
			t.Errorf("Value mismatch for key %s: expected %v, got %v", tc.key, tc.value, val)
		}
	}
}

func TestHashTableRehashing(t *testing.T) {
	ht := hashtable.NewHashTable(4) // Начальная маленькая емкость
	
	// Добавляем много элементов для вызова рехеширования
	for i := 0; i < 20; i++ {
		key := fmt.Sprintf("key%d", i)
		ht.Insert(key, i)
	}
	
	if ht.Size() != 20 {
		t.Errorf("Expected size 20 after insertions, got %d", ht.Size())
	}
	
	// Проверяем, что емкость увеличилась
	if ht.Capacity() <= 4 {
		t.Errorf("Expected capacity > 4 after rehashing, got %d", ht.Capacity())
	}
	
	// Проверяем, что все элементы доступны
	for i := 0; i < 20; i++ {
		key := fmt.Sprintf("key%d", i)
		val, err := ht.Get(key)
		if err != nil {
			t.Errorf("Error getting key %s after rehashing: %v", key, err)
		}
		if val != i {
			t.Errorf("Value mismatch for key %s after rehashing: expected %d, got %v", key, i, val)
		}
	}
}
