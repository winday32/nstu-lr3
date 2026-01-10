package hashtable

import (
	"errors"
	"fmt"
	"go-lab3/internal/list"
	"hash/fnv"
)

// Item - элемент хеш-таблицы
type Item struct {
	Key   string
	Value interface{}
}

// HashTable - хеш-таблица с методом цепочек
type HashTable struct {
	buckets  []*list.ForwardList // Массив указателей на односвязные списки
	size     int                 // Количество элементов в таблице
	capacity int                 // Емкость таблицы
}

// NewHashTable создает новую хеш-таблицу с заданной емкостью
func NewHashTable(capacity int) *HashTable {
	if capacity <= 0 {
		capacity = 16
	}
	
	buckets := make([]*list.ForwardList, capacity)
	for i := range buckets {
		buckets[i] = list.NewForwardList()
	}
	
	return &HashTable{
		buckets:  buckets,
		size:     0,
		capacity: capacity,
	}
}

// hash вычисляет хеш-код для ключа
func (ht *HashTable) hash(key string) int {
	h := fnv.New32a()
	h.Write([]byte(key))
	return int(h.Sum32()) % ht.capacity
}

// loadFactor возвращает коэффициент загрузки
func (ht *HashTable) loadFactor() float64 {
	return float64(ht.size) / float64(ht.capacity)
}

// rehash увеличивает емкость таблицы и перераспределяет элементы
func (ht *HashTable) rehash() {
	newCapacity := ht.capacity * 2
	newBuckets := make([]*list.ForwardList, newCapacity)
	
	for i := range newBuckets {
		newBuckets[i] = list.NewForwardList()
	}
	
	// Перехеширование всех элементов
	for i := 0; i < ht.capacity; i++ {
		current := ht.buckets[i].Head
		for current != nil {
			if item, ok := current.Data.(*Item); ok {
				newIndex := ht.hashWithCapacity(item.Key, newCapacity)
				newBuckets[newIndex].PushFront(item)
			}
			current = current.Next
		}
	}
	
	ht.buckets = newBuckets
	ht.capacity = newCapacity
}

// hashWithCapacity вычисляет хеш с заданной емкостью
func (ht *HashTable) hashWithCapacity(key string, capacity int) int {
	h := fnv.New32a()
	h.Write([]byte(key))
	return int(h.Sum32()) % capacity
}

// Insert добавляет или обновляет элемент в хеш-таблице
func (ht *HashTable) Insert(key string, value interface{}) {
	index := ht.hash(key)
	bucket := ht.buckets[index]
	
	// Проверяем, существует ли уже такой ключ
	current := bucket.Head
	for current != nil {
		if item, ok := current.Data.(*Item); ok && item.Key == key {
			item.Value = value // Обновляем значение
			return
		}
		current = current.Next
	}
	
	// Добавляем новый элемент
	bucket.PushFront(&Item{Key: key, Value: value})
	ht.size++
	
	// Проверяем необходимость рехеширования
	if ht.loadFactor() > 0.75 {
		ht.rehash()
	}
}

// Get возвращает значение по ключу
func (ht *HashTable) Get(key string) (interface{}, error) {
	index := ht.hash(key)
	bucket := ht.buckets[index]
	
	current := bucket.Head
	for current != nil {
		if item, ok := current.Data.(*Item); ok && item.Key == key {
			return item.Value, nil
		}
		current = current.Next
	}
	
	return nil, errors.New("ключ не найден")
}

// Delete удаляет элемент по ключу
func (ht *HashTable) Delete(key string) error {
	index := ht.hash(key)
	bucket := ht.buckets[index]
	
	// Если бакет пуст
	if bucket.Head == nil {
		return errors.New("ключ не найден")
	}
	
	// Проверяем первый элемент
	if item, ok := bucket.Head.Data.(*Item); ok && item.Key == key {
		bucket.PopFront()
		ht.size--
		return nil
	}
	
	// Ищем в остальной части списка
	current := bucket.Head
	for current.Next != nil {
		if item, ok := current.Next.Data.(*Item); ok && item.Key == key {
			// Удаляем элемент
			if current.Next.Next != nil {
				current.Next = current.Next.Next
			} else {
				current.Next = nil
			}
			ht.size--
			return nil
		}
		current = current.Next
	}
	
	return errors.New("ключ не найден")
}

// Contains проверяет наличие ключа в таблице
func (ht *HashTable) Contains(key string) bool {
	index := ht.hash(key)
	bucket := ht.buckets[index]
	
	current := bucket.Head
	for current != nil {
		if item, ok := current.Data.(*Item); ok && item.Key == key {
			return true
		}
		current = current.Next
	}
	
	return false
}

// Size возвращает количество элементов в таблице
func (ht *HashTable) Size() int {
	return ht.size
}

// Capacity возвращает емкость таблицы
func (ht *HashTable) Capacity() int {
	return ht.capacity
}

// IsEmpty проверяет, пуста ли таблица
func (ht *HashTable) IsEmpty() bool {
	return ht.size == 0
}

// Clear очищает таблицу
func (ht *HashTable) Clear() {
	for i := 0; i < ht.capacity; i++ {
		ht.buckets[i] = list.NewForwardList()
	}
	ht.size = 0
}

// Print выводит таблицу на экран
func (ht *HashTable) Print() {
	fmt.Printf("HashTable (size: %d, capacity: %d, load factor: %.2f):\n", 
		ht.size, ht.capacity, ht.loadFactor())
	
	for i := 0; i < ht.capacity; i++ {
		bucket := ht.buckets[i]
		if bucket.Head != nil {
			fmt.Printf("  Bucket %d: ", i)
			current := bucket.Head
			for current != nil {
				if item, ok := current.Data.(*Item); ok {
					fmt.Printf("[%s: %v] ", item.Key, item.Value)
				}
				current = current.Next
			}
			fmt.Println()
		}
	}
}

// GetAllItems возвращает все элементы таблицы
func (ht *HashTable) GetAllItems() []Item {
	items := make([]Item, 0, ht.size)
	
	for i := 0; i < ht.capacity; i++ {
		current := ht.buckets[i].Head
		for current != nil {
			if item, ok := current.Data.(*Item); ok {
				items = append(items, *item)
			}
			current = current.Next
		}
	}
	
	return items
}

// Keys возвращает все ключи таблицы
func (ht *HashTable) Keys() []string {
	keys := make([]string, 0, ht.size)
	
	for i := 0; i < ht.capacity; i++ {
		current := ht.buckets[i].Head
		for current != nil {
			if item, ok := current.Data.(*Item); ok {
				keys = append(keys, item.Key)
			}
			current = current.Next
		}
	}
	
	return keys
}

// Values возвращает все значения таблицы
func (ht *HashTable) Values() []interface{} {
	values := make([]interface{}, 0, ht.size)
	
	for i := 0; i < ht.capacity; i++ {
		current := ht.buckets[i].Head
		for current != nil {
			if item, ok := current.Data.(*Item); ok {
				values = append(values, item.Value)
			}
			current = current.Next
		}
	}
	
	return values
}
