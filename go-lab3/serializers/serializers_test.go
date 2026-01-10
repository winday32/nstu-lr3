package serializers

import (
	"testing"
	"go-lab3/internal/array"
	"go-lab3/internal/hashtable"
	"go-lab3/internal/list"
	"go-lab3/internal/queue"
	"go-lab3/internal/stack"
	"go-lab3/internal/tree"
	"os"
)

// === Дополнительные тесты для Gob сериализации ===

func TestArrayGobSerialization(t *testing.T) {
	arr := array.NewArray(5)
	arr.AddElementEnd("hello")
	arr.AddElementEnd("world")
	arr.AddElementEnd("test")

	gobData, err := MarshalArrayToGob(arr)
	if err != nil {
		t.Fatalf("MarshalArrayToGob error: %v", err)
	}
	if len(gobData) == 0 {
		t.Error("Gob data is empty")
	}

	newArr, err := UnmarshalArrayFromGob(gobData)
	if err != nil {
		t.Fatalf("UnmarshalArrayFromGob error: %v", err)
	}
	if arr.GetLength() != newArr.GetLength() {
		t.Errorf("Length mismatch: %d vs %d", arr.GetLength(), newArr.GetLength())
	}

	// Проверяем значения
	for i := 0; i < arr.GetLength(); i++ {
		origVal, _ := arr.GetElement(i)
		newVal, _ := newArr.GetElement(i)
		if origVal != newVal {
			t.Errorf("Element %d mismatch: %s vs %s", i, origVal, newVal)
		}
	}
}

func TestHashTableGobSerialization(t *testing.T) {
	ht := hashtable.NewHashTable(10)
	ht.Insert("name", "Alice")
	ht.Insert("age", 30)
	ht.Insert("active", true)
	ht.Insert("score", 95.5)

	gobData, err := MarshalHashTableToGob(ht)
	if err != nil {
		t.Fatalf("MarshalHashTableToGob error: %v", err)
	}
	if len(gobData) == 0 {
		t.Error("Gob data is empty")
	}

	newHt, err := UnmarshalHashTableFromGob(gobData)
	if err != nil {
		t.Fatalf("UnmarshalHashTableFromGob error: %v", err)
	}
	if ht.Size() != newHt.Size() {
		t.Errorf("Size mismatch: %d vs %d", ht.Size(), newHt.Size())
	}

	// Проверяем значения
	val1, err1 := ht.Get("name")
	val2, err2 := newHt.Get("name")
	if err1 != nil || err2 != nil || val1 != val2 {
		t.Errorf("Value mismatch for 'name': %v vs %v", val1, val2)
	}
}

func TestFileOperationsGob(t *testing.T) {
	// Тестируем сохранение и загрузку в файл
	testFilename := "test_gob.bin"
	defer os.Remove(testFilename) // Удаляем файл после теста

	// Создаем и сохраняем хеш-таблицу
	ht := hashtable.NewHashTable(5)
	ht.Insert("key1", "value1")
	ht.Insert("key2", 123)
	ht.Insert("key3", true)

	err := SaveHashTableToGobFile(ht, testFilename)
	if err != nil {
		t.Fatalf("SaveHashTableToGobFile error: %v", err)
	}

	// Загружаем из файла
	loadedHt, err := LoadHashTableFromGobFile(testFilename)
	if err != nil {
		t.Fatalf("LoadHashTableFromGobFile error: %v", err)
	}

	if ht.Size() != loadedHt.Size() {
		t.Errorf("Size mismatch after file save/load: %d vs %d", ht.Size(), loadedHt.Size())
	}

	// Проверяем все значения
	keys := []string{"key1", "key2", "key3"}
	for _, key := range keys {
		val1, err1 := ht.Get(key)
		val2, err2 := loadedHt.Get(key)
		if err1 != nil || err2 != nil || val1 != val2 {
			t.Errorf("Value mismatch for %s: %v vs %v", key, val1, val2)
		}
	}
}

func TestCompareGobAndJsonSizes(t *testing.T) {
	ht := hashtable.NewHashTable(10)
	for i := 0; i < 100; i++ {
		key := fmt.Sprintf("key%d", i)
		ht.Insert(key, fmt.Sprintf("value%d", i))
	}

	// Получаем размеры
	jsonSize := 0
	gobSize := 0
	
	// JSON
	jsonData, err := MarshalHashTableToJSON(ht)
	if err != nil {
		t.Fatalf("MarshalHashTableToJSON error: %v", err)
	}
	jsonSize = len(jsonData)
	
	// Gob
	gobData, err := MarshalHashTableToGob(ht)
	if err != nil {
		t.Fatalf("MarshalHashTableToGob error: %v", err)
	}
	gobSize = len(gobData)
	
	t.Logf("JSON size: %d bytes, Gob size: %d bytes", jsonSize, gobSize)
	t.Logf("Gob is %.2f%% of JSON size", float64(gobSize)/float64(jsonSize)*100)
	
	// Обычно Gob должен быть меньше JSON
	if gobSize > jsonSize*2 {
		t.Log("Warning: Gob size is unexpectedly large compared to JSON")
	}
}

// Добавим тест для MarshalHashTableToJSON (если его еще нет)
func TestHashTableJSONSerialization(t *testing.T) {
	ht := hashtable.NewHashTable(10)
	ht.Insert("test1", "value1")
	ht.Insert("test2", 42)
	ht.Insert("test3", true)

	jsonData, err := MarshalHashTableToJSON(ht)
	if err != nil {
		t.Fatalf("MarshalHashTableToJSON error: %v", err)
	}
	if len(jsonData) == 0 {
		t.Error("JSON data is empty")
	}
}

// Обновим существующий тест BinaryTreeJSONSerialization для полного покрытия
func TestAllSerializationTypes(t *testing.T) {
	// Тестируем все структуры данных
	structures := []struct {
		name string
		test func(*testing.T)
	}{
		{"Array", TestArrayJSONSerialization},
		{"DoublyLinkedList", TestDoublyLinkedListJSONSerialization},
		{"SinglyLinkedList", TestSinglyLinkedListJSONSerialization},
		{"Stack", TestStackJSONSerialization},
		{"Queue", TestQueueJSONSerialization},
		{"BinaryTree", TestBinaryTreeJSONSerialization},
		{"ArrayGob", TestArrayGobSerialization},
		{"HashTableGob", TestHashTableGobSerialization},
		{"FileOperations", TestFileOperationsGob},
		{"HashTableJSON", TestHashTableJSONSerialization},
	}
	
	for _, s := range structures {
		t.Run(s.name, s.test)
	}
}
