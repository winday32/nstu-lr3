package hashtable

import "testing"

func TestHashTableCreation(t *testing.T) {
	ht := NewHashTable(10)
	if ht == nil {
		t.Fatal("NewHashTable returned nil")
	}
	if !ht.IsEmpty() {
		t.Error("Expected empty hash table")
	}
	if ht.Size() != 0 {
		t.Errorf("Expected size 0, got %d", ht.Size())
	}
	if ht.Capacity() != 10 {
		t.Errorf("Expected capacity 10, got %d", ht.Capacity())
	}
}

func TestHashTableInsert(t *testing.T) {
	ht := NewHashTable(5)
	
	// Вставка первого элемента
	ht.Insert("key1", "value1")
	if ht.Size() != 1 {
		t.Errorf("Expected size 1, got %d", ht.Size())
	}
	if ht.IsEmpty() {
		t.Error("Hash table should not be empty")
	}
	
	// Вставка второго элемента
	ht.Insert("key2", 123)
	if ht.Size() != 2 {
		t.Errorf("Expected size 2, got %d", ht.Size())
	}
	
	// Обновление существующего элемента
	ht.Insert("key1", "updated_value")
	if ht.Size() != 2 {
		t.Errorf("Expected size 2 after update, got %d", ht.Size())
	}
}

func TestHashTableGet(t *testing.T) {
	ht := NewHashTable(10)
	
	ht.Insert("name", "Alice")
	ht.Insert("age", 30)
	ht.Insert("active", true)
	
	// Получение существующих элементов
	val, err := ht.Get("name")
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != "Alice" {
		t.Errorf("Expected 'Alice', got %v", val)
	}
	
	val, err = ht.Get("age")
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != 30 {
		t.Errorf("Expected 30, got %v", val)
	}
	
	val, err = ht.Get("active")
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val != true {
		t.Errorf("Expected true, got %v", val)
	}
	
	// Попытка получить несуществующий ключ
	_, err = ht.Get("nonexistent")
	if err == nil {
		t.Error("Expected error for nonexistent key")
	}
}

func TestHashTableDelete(t *testing.T) {
	ht := NewHashTable(10)
	
	ht.Insert("a", 1)
	ht.Insert("b", 2)
	ht.Insert("c", 3)
	
	if ht.Size() != 3 {
		t.Errorf("Expected size 3, got %d", ht.Size())
	}
	
	// Удаление существующего элемента
	err := ht.Delete("b")
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if ht.Size() != 2 {
		t.Errorf("Expected size 2 after deletion, got %d", ht.Size())
	}
	
	// Проверка, что элемент удален
	_, err = ht.Get("b")
	if err == nil {
		t.Error("Expected error for deleted key")
	}
	
	// Попытка удалить несуществующий элемент
	err = ht.Delete("nonexistent")
	if err == nil {
		t.Error("Expected error for nonexistent key")
	}
}

func TestHashTableContains(t *testing.T) {
	ht := NewHashTable(10)
	
	ht.Insert("key1", "value1")
	ht.Insert("key2", "value2")
	
	if !ht.Contains("key1") {
		t.Error("Expected to contain 'key1'")
	}
	if !ht.Contains("key2") {
		t.Error("Expected to contain 'key2'")
	}
	if ht.Contains("key3") {
		t.Error("Expected not to contain 'key3'")
	}
}

func TestHashTableClear(t *testing.T) {
	ht := NewHashTable(10)
	
	ht.Insert("a", 1)
	ht.Insert("b", 2)
	ht.Insert("c", 3)
	
	if ht.Size() != 3 {
		t.Errorf("Expected size 3, got %d", ht.Size())
	}
	
	ht.Clear()
	
	if !ht.IsEmpty() {
		t.Error("Expected empty hash table after clear")
	}
	if ht.Size() != 0 {
		t.Errorf("Expected size 0 after clear, got %d", ht.Size())
	}
	
	// Проверка, что элементы действительно удалены
	if ht.Contains("a") {
		t.Error("Expected not to contain 'a' after clear")
	}
}

func TestHashTableRehash(t *testing.T) {
	ht := NewHashTable(4) // Маленькая начальная емкость
	
	// Добавляем элементы, чтобы вызвать рехеширование
	for i := 0; i < 10; i++ {
		key := fmt.Sprintf("key%d", i)
		ht.Insert(key, i)
	}
	
	if ht.Size() != 10 {
		t.Errorf("Expected size 10, got %d", ht.Size())
	}
	if ht.Capacity() <= 4 {
		t.Errorf("Expected capacity > 4 after rehash, got %d", ht.Capacity())
	}
	
	// Проверяем, что все элементы доступны после рехеширования
	for i := 0; i < 10; i++ {
		key := fmt.Sprintf("key%d", i)
		if !ht.Contains(key) {
			t.Errorf("Expected to contain %s after rehash", key)
		}
		
		val, err := ht.Get(key)
		if err != nil {
			t.Errorf("Unexpected error for %s: %v", key, err)
		}
		if val != i {
			t.Errorf("Expected %d for %s, got %v", i, key, val)
		}
	}
}

func TestHashTableGetAllItems(t *testing.T) {
	ht := NewHashTable(10)
	
	items := []struct {
		key   string
		value interface{}
	}{
		{"name", "Alice"},
		{"age", 25},
		{"city", "Moscow"},
		{"active", true},
	}
	
	for _, item := range items {
		ht.Insert(item.key, item.value)
	}
	
	allItems := ht.GetAllItems()
	if len(allItems) != len(items) {
		t.Errorf("Expected %d items, got %d", len(items), len(allItems))
	}
	
	// Создаем карту для проверки
	itemMap := make(map[string]interface{})
	for _, item := range allItems {
		itemMap[item.Key] = item.Value
	}
	
	// Проверяем, что все элементы присутствуют
	for _, expected := range items {
		val, exists := itemMap[expected.key]
		if !exists {
			t.Errorf("Expected to find key %s", expected.key)
		}
		if val != expected.value {
			t.Errorf("Expected value %v for key %s, got %v", expected.value, expected.key, val)
		}
	}
}

func TestHashTableKeysValues(t *testing.T) {
	ht := NewHashTable(10)
	
	ht.Insert("a", 1)
	ht.Insert("b", 2)
	ht.Insert("c", 3)
	
	keys := ht.Keys()
	if len(keys) != 3 {
		t.Errorf("Expected 3 keys, got %d", len(keys))
	}
	
	values := ht.Values()
	if len(values) != 3 {
		t.Errorf("Expected 3 values, got %d", len(values))
	}
	
	// Проверяем, что все ключи уникальны
	keySet := make(map[string]bool)
	for _, key := range keys {
		keySet[key] = true
	}
	if len(keySet) != 3 {
		t.Error("Expected 3 unique keys")
	}
}

func TestHashTableCollisions(t *testing.T) {
	ht := NewHashTable(1) // Очень маленькая емкость для гарантированных коллизий
	
	ht.Insert("key1", "value1")
	ht.Insert("key2", "value2")
	ht.Insert("key3", "value3")
	
	if ht.Size() != 3 {
		t.Errorf("Expected size 3, got %d", ht.Size())
	}
	
	// Проверяем, что все элементы доступны несмотря на коллизии
	if !ht.Contains("key1") {
		t.Error("Expected to contain 'key1'")
	}
	if !ht.Contains("key2") {
		t.Error("Expected to contain 'key2'")
	}
	if !ht.Contains("key3") {
		t.Error("Expected to contain 'key3'")
	}
	
	// Проверяем значения
	val1, _ := ht.Get("key1")
	if val1 != "value1" {
		t.Errorf("Expected 'value1', got %v", val1)
	}
	
	val2, _ := ht.Get("key2")
	if val2 != "value2" {
		t.Errorf("Expected 'value2', got %v", val2)
	}
	
	val3, _ := ht.Get("key3")
	if val3 != "value3" {
		t.Errorf("Expected 'value3', got %v", val3)
	}
	
	// Удаление элемента при коллизиях
	err := ht.Delete("key2")
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if ht.Contains("key2") {
		t.Error("Expected not to contain 'key2' after deletion")
	}
	if ht.Size() != 2 {
		t.Errorf("Expected size 2 after deletion, got %d", ht.Size())
	}
}

func BenchmarkHashTableInsert(b *testing.B) {
	ht := NewHashTable(100)
	
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		key := fmt.Sprintf("key%d", i)
		ht.Insert(key, i)
	}
}

func BenchmarkHashTableGet(b *testing.B) {
	ht := NewHashTable(100)
	
	// Заполняем таблицу
	for i := 0; i < 1000; i++ {
		key := fmt.Sprintf("key%d", i)
		ht.Insert(key, i)
	}
	
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		key := fmt.Sprintf("key%d", i%1000)
		ht.Get(key)
	}
}

func BenchmarkHashTableDelete(b *testing.B) {
	ht := NewHashTable(100)
	
	// Заполняем таблицу
	for i := 0; i < b.N+1; i++ {
		key := fmt.Sprintf("key%d", i)
		ht.Insert(key, i)
	}
	
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		key := fmt.Sprintf("key%d", i)
		ht.Delete(key)
	}
}
