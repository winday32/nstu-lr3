package main

import (
	"fmt"
	"go-lab3/internal/array"
	"go-lab3/internal/hashtable"
	"go-lab3/internal/list"
	"go-lab3/internal/queue"
	"go-lab3/internal/stack"
	"go-lab3/internal/tree"
	"go-lab3/serializers"
	"os"
)

func main() {
	fmt.Println("=== Лабораторная работа №3 ===")
	fmt.Println("Реализация структур данных и сериализации")
	
	// 1. Array
	fmt.Println("\n1. Array:")
	arr := array.NewArray(5)
	arr.AddElementEnd("Hello")
	arr.AddElementEnd("World")
	arr.AddElementEnd("Go")
	arr.Print()
	
	// 2. Doubly Linked List
	fmt.Println("\n2. Doubly Linked List:")
	dl := list.NewDFList()
	dl.AddNodeHead("First")
	dl.AddNodeTail("Second")
	dl.AddNodeTail("Third")
	dl.Print()
	
	// 3. Singly Linked List
	fmt.Println("\n3. Singly Linked List:")
	sl := list.NewForwardList()
	sl.PushFront("Front")
	sl.PushBack("Back")
	sl.PushBack("Middle")
	sl.Print()
	
	// 4. Stack
	fmt.Println("\n4. Stack:")
	st := stack.NewStack()
	st.Push("Bottom")
	st.Push("Middle")
	st.Push("Top")
	st.Print()
	
	// 5. Queue
	fmt.Println("\n5. Queue:")
	q := queue.NewQueue()
	q.Enqueue("First")
	q.Enqueue("Second")
	q.Enqueue("Third")
	q.Print()
	
	// 6. Binary Tree
	fmt.Println("\n6. Binary Tree:")
	bt := tree.NewBTree()
	bt.AddNode(50)
	bt.AddNode(30)
	bt.AddNode(70)
	bt.AddNode(20)
	bt.AddNode(40)
	bt.AddNode(60)
	bt.AddNode(80)
	bt.Print()
	
	// 7. Hash Table (НОВАЯ СТРУКТУРА!)
	fmt.Println("\n7. Hash Table (реализация с массивом и односвязными списками):")
	ht := hashtable.NewHashTable(5)
	
	// Добавляем элементы разных типов
	ht.Insert("name", "Alice")
	ht.Insert("age", 30)
	ht.Insert("score", 95.5)
	ht.Insert("active", true)
	ht.Insert("city", "Moscow")
	ht.Insert("country", "Russia")
	
	// Демонстрация коллизий (принудительно добавляем элементы, которые могут попасть в один бакет)
	fmt.Println("Добавлены элементы: name, age, score, active, city, country")
	ht.Print()
	
	// Получение элементов
	val, err := ht.Get("name")
	if err == nil {
		fmt.Printf("Получение значения по ключу 'name': %v\n", val)
	}
	
	val, err = ht.Get("age")
	if err == nil {
		fmt.Printf("Получение значения по ключу 'age': %v\n", val)
	}
	
	// Проверка наличия ключа
	if ht.Contains("city") {
		fmt.Println("Ключ 'city' найден в таблице")
	}
	
	// Удаление элемента
	err = ht.Delete("score")
	if err == nil {
		fmt.Println("Элемент с ключом 'score' удален")
		ht.Print()
	}
	
	// Статистика таблицы
	fmt.Printf("Размер таблицы: %d, Емкость: %d, Коэффициент загрузки: %.2f\n",
		ht.Size(), ht.Capacity(), float64(ht.Size())/float64(ht.Capacity()))
	
	// JSON сериализация
	fmt.Println("\n8. JSON Сериализация:")
	
	jsonData, _ := serializers.MarshalArrayToJSON(arr)
	fmt.Printf("Array JSON (размер: %d байт): %s\n", len(jsonData), string(jsonData))
	
	jsonData, _ = serializers.MarshalDoublyLinkedListToJSON(dl)
	fmt.Printf("DoublyLinkedList JSON (размер: %d байт): %s\n", len(jsonData), string(jsonData))
	
	jsonData, _ = serializers.MarshalHashTableToJSON(ht)
	fmt.Printf("HashTable JSON (размер: %d байт): %s\n", len(jsonData), string(jsonData))
	
	// Бинарная (Gob) сериализация (НОВАЯ ФУНКЦИОНАЛЬНОСТЬ!)
	fmt.Println("\n9. Бинарная (Gob) Сериализация:")
	
	// Сериализация хеш-таблицы в Gob
	gobData, err := serializers.MarshalHashTableToGob(ht)
	if err == nil {
		fmt.Printf("HashTable Gob (размер: %d байт) - бинарные данные\n", len(gobData))
		
		// Десериализация
		newHt, err := serializers.UnmarshalHashTableFromGob(gobData)
		if err == nil {
			fmt.Println("Хеш-таблица успешно десериализована из Gob")
			fmt.Printf("Размер восстановленной таблицы: %d\n", newHt.Size())
			
			// Проверяем, что данные совпадают
			val1, _ := ht.Get("name")
			val2, _ := newHt.Get("name")
			if val1 == val2 {
				fmt.Println("✓ Данные корректно восстановлены")
			}
		}
	}
	
	// Сравнение размеров JSON и Gob
	fmt.Println("\n10. Сравнение размеров JSON и Gob:")
	
	// Для массива
	arrJson, _ := serializers.MarshalArrayToJSON(arr)
	arrGob, _ := serializers.MarshalArrayToGob(arr)
	fmt.Printf("Array: JSON=%d байт, Gob=%d байт (Gob/JSON=%.1f%%)\n",
		len(arrJson), len(arrGob), float64(len(arrGob))/float64(len(arrJson))*100)
	
	// Для хеш-таблицы
	htJson, _ := serializers.MarshalHashTableToJSON(ht)
	htGob, _ := serializers.MarshalHashTableToGob(ht)
	fmt.Printf("HashTable: JSON=%d байт, Gob=%d байт (Gob/JSON=%.1f%%)\n",
		len(htJson), len(htGob), float64(len(htGob))/float64(len(htJson))*100)
	
	// Работа с файлами
	fmt.Println("\n11. Работа с файлами (сериализация в файлы):")
	
	// Создаем временную директорию для тестов
	os.MkdirAll("test_data", 0755)
	
	// Сохраняем хеш-таблицу в файлы разными форматами
	jsonFile := "test_data/hashtable.json"
	gobFile := "test_data/hashtable.bin"
	
	// JSON файл
	jsonData, _ = serializers.MarshalHashTableToJSON(ht)
	os.WriteFile(jsonFile, jsonData, 0644)
	jsonInfo, _ := os.Stat(jsonFile)
	
	// Gob файл
	gobData, _ = serializers.MarshalHashTableToGob(ht)
	os.WriteFile(gobFile, gobData, 0644)
	gobInfo, _ := os.Stat(gobFile)
	
	fmt.Printf("Сохранено в файлы:\n")
	fmt.Printf("  JSON: %s (%d байт)\n", jsonFile, jsonInfo.Size())
	fmt.Printf("  Gob:  %s (%d байт)\n", gobFile, gobInfo.Size())
	fmt.Printf("  Экономия места: %.1f%%\n",
		(float64(jsonInfo.Size())-float64(gobInfo.Size()))/float64(jsonInfo.Size())*100)
	
	// Загрузка из файлов
	loadedFromJson, _ := serializers.UnmarshalHashTableFromJSON(jsonData)
	loadedFromGob, _ := serializers.UnmarshalHashTableFromGob(gobData)
	
	fmt.Printf("Загружено из файлов:\n")
	fmt.Printf("  Из JSON: %d элементов\n", loadedFromJson.Size())
	fmt.Printf("  Из Gob:  %d элементов\n", loadedFromGob.Size())
	
	// Демонстрация всех методов хеш-таблицы
	fmt.Println("\n12. Демонстрация всех методов HashTable:")
	demoHashTable := hashtable.NewHashTable(3)
	
	fmt.Println("Методы:")
	fmt.Println("  Insert(key, value) - добавить/обновить элемент")
	demoHashTable.Insert("key1", "value1")
	demoHashTable.Insert("key2", 123)
	demoHashTable.Insert("key3", []string{"a", "b", "c"})
	demoHashTable.Print()
	
	fmt.Println("\n  Get(key) - получить элемент")
	val, err = demoHashTable.Get("key2")
	if err == nil {
		fmt.Printf("    key2 = %v\n", val)
	}
	
	fmt.Println("\n  Contains(key) - проверить наличие")
	fmt.Printf("    Contains('key1'): %v\n", demoHashTable.Contains("key1"))
	fmt.Printf("    Contains('key4'): %v\n", demoHashTable.Contains("key4"))
	
	fmt.Println("\n  Delete(key) - удалить элемент")
	demoHashTable.Delete("key1")
	fmt.Printf("    После удаления 'key1', Contains('key1'): %v\n", demoHashTable.Contains("key1"))
	demoHashTable.Print()
	
	fmt.Println("\n  Keys() - получить все ключи")
	keys := demoHashTable.Keys()
	fmt.Printf("    Все ключи: %v\n", keys)
	
	fmt.Println("\n  Values() - получить все значения")
	values := demoHashTable.Values()
	fmt.Printf("    Все значения: %v\n", values)
	
	fmt.Println("\n  GetAllItems() - получить все элементы")
	items := demoHashTable.GetAllItems()
	fmt.Printf("    Все элементы (%d):\n", len(items))
	for _, item := range items {
		fmt.Printf("      %s: %v\n", item.Key, item.Value)
	}
	
	fmt.Println("\n  Clear() - очистить таблицу")
	demoHashTable.Clear()
	fmt.Printf("    После Clear(), размер: %d, пустая: %v\n",
		demoHashTable.Size(), demoHashTable.IsEmpty())
	
	// Очистка тестовых файлов
	fmt.Println("\n13. Очистка тестовых данных...")
	os.RemoveAll("test_data")
	
	fmt.Println("\n=== Готово! ===")
	fmt.Println("\nРеализовано:")
	fmt.Println("1. Хеш-таблица с использованием массива и односвязных списков")
	fmt.Println("2. Бинарная сериализация (Gob) для всех структур данных")
	fmt.Println("3. Сравнение JSON и Gob сериализации")
	fmt.Println("4. Работа с файлами (сохранение/загрузка)")
	fmt.Println("5. Полный набор методов для хеш-таблицы")
}
