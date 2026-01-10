package serializers

import (
	"encoding/json"
	"fmt"
	"go-lab3/internal/array"
	"go-lab3/internal/hashtable"
	"go-lab3/internal/list"
	"go-lab3/internal/queue"
	"go-lab3/internal/stack"
	"go-lab3/internal/tree"
	"os"
)

// ArrayJSONWrapper для JSON сериализации Array
type ArrayJSONWrapper struct {
	Elements []string `json:"elements"`
	Length   int      `json:"length"`
}

func MarshalArrayToJSON(arr *array.Array) ([]byte, error) {
	elements := make([]string, arr.GetLength())
	for i := 0; i < arr.GetLength(); i++ {
		elem, err := arr.GetElement(i)
		if err != nil {
			return nil, err
		}
		elements[i] = elem
	}
	
	wrapper := ArrayJSONWrapper{
		Elements: elements,
		Length:   arr.GetLength(),
	}
	
	return json.Marshal(wrapper)
}

func UnmarshalArrayFromJSON(data []byte) (*array.Array, error) {
	var wrapper ArrayJSONWrapper
	if err := json.Unmarshal(data, &wrapper); err != nil {
		return nil, err
	}
	
	arr := array.NewArray(len(wrapper.Elements))
	for _, elem := range wrapper.Elements {
		arr.AddElementEnd(elem)
	}
	
	return arr, nil
}

// DoublyLinkedListJSONWrapper для JSON сериализации DFList
type DoublyLinkedListJSONWrapper struct {
	Keys []string `json:"keys"`
}

func MarshalDoublyLinkedListToJSON(lst *list.DFList) ([]byte, error) {
	keys := lst.GetAllKeys()
	wrapper := DoublyLinkedListJSONWrapper{Keys: keys}
	return json.Marshal(wrapper)
}

func UnmarshalDoublyLinkedListFromJSON(data []byte) (*list.DFList, error) {
	var wrapper DoublyLinkedListJSONWrapper
	if err := json.Unmarshal(data, &wrapper); err != nil {
		return nil, err
	}
	
	lst := list.NewDFList()
	for _, key := range wrapper.Keys {
		lst.AddNodeTail(key)
	}
	
	return lst, nil
}

// SinglyLinkedListJSONWrapper для JSON сериализации ForwardList
type SinglyLinkedListJSONWrapper struct {
	Keys []string `json:"keys"`
}

func MarshalSinglyLinkedListToJSON(lst *list.ForwardList) ([]byte, error) {
	keys := lst.GetAllKeys()
	wrapper := SinglyLinkedListJSONWrapper{Keys: keys}
	return json.Marshal(wrapper)
}

func UnmarshalSinglyLinkedListFromJSON(data []byte) (*list.ForwardList, error) {
	var wrapper SinglyLinkedListJSONWrapper
	if err := json.Unmarshal(data, &wrapper); err != nil {
		return nil, err
	}
	
	lst := list.NewForwardList()
	for _, key := range wrapper.Keys {
		lst.PushBack(key)
	}
	
	return lst, nil
}

// StackJSONWrapper для JSON сериализации Stack
type StackJSONWrapper struct {
	Keys []string `json:"keys"`
}

func MarshalStackToJSON(st *stack.Stack) ([]byte, error) {
	keys := st.GetAllKeys()
	wrapper := StackJSONWrapper{Keys: keys}
	return json.Marshal(wrapper)
}

func UnmarshalStackFromJSON(data []byte) (*stack.Stack, error) {
	var wrapper StackJSONWrapper
	if err := json.Unmarshal(data, &wrapper); err != nil {
		return nil, err
	}
	
	st := stack.NewStack()
	// Важно добавлять в обратном порядке для сохранения порядка стека (LIFO)
	for i := len(wrapper.Keys) - 1; i >= 0; i-- {
		if err := st.Push(wrapper.Keys[i]); err != nil {
			return nil, err
		}
	}
	
	return st, nil
}

// QueueJSONWrapper для JSON сериализации Queue
type QueueJSONWrapper struct {
	Keys []string `json:"keys"`
}

func MarshalQueueToJSON(q *queue.Queue) ([]byte, error) {
	keys := q.GetAllKeys()
	wrapper := QueueJSONWrapper{Keys: keys}
	return json.Marshal(wrapper)
}

func UnmarshalQueueFromJSON(data []byte) (*queue.Queue, error) {
	var wrapper QueueJSONWrapper
	if err := json.Unmarshal(data, &wrapper); err != nil {
		return nil, err
	}
	
	q := queue.NewQueue()
	for _, key := range wrapper.Keys {
		if err := q.Enqueue(key); err != nil {
			return nil, err
		}
	}
	
	return q, nil
}

// BinaryTreeJSONWrapper для JSON сериализации BTree
type BinaryTreeJSONWrapper struct {
	Keys []int `json:"keys"`
}

func MarshalBinaryTreeToJSON(bt *tree.BTree) ([]byte, error) {
	keys := bt.GetAllKeysBFS()
	wrapper := BinaryTreeJSONWrapper{Keys: keys}
	return json.Marshal(wrapper)
}

func UnmarshalBinaryTreeFromJSON(data []byte) (*tree.BTree, error) {
	var wrapper BinaryTreeJSONWrapper
	if err := json.Unmarshal(data, &wrapper); err != nil {
		return nil, err
	}
	
	bt := tree.NewBTree()
	for _, key := range wrapper.Keys {
		if err := bt.AddNode(key); err != nil && err.Error() != "ключ уже существует в дереве" {
			fmt.Printf("Warning: %v\n", err)
		}
	}
	
	return bt, nil
}

// HashTableJSONWrapper для JSON сериализации HashTable
type HashTableJSONWrapper struct {
	Items []hashtable.Item `json:"items"`
	Size  int              `json:"size"`
}

func MarshalHashTableToJSON(ht *hashtable.HashTable) ([]byte, error) {
	wrapper := HashTableJSONWrapper{
		Items: ht.GetAllItems(),
		Size:  ht.Size(),
	}
	
	return json.Marshal(wrapper)
}

func UnmarshalHashTableFromJSON(data []byte) (*hashtable.HashTable, error) {
	var wrapper HashTableJSONWrapper
	if err := json.Unmarshal(data, &wrapper); err != nil {
		return nil, err
	}
	
	// Начальная емкость в 2 раза больше количества элементов
	initialCapacity := len(wrapper.Items) * 2
	if initialCapacity < 16 {
		initialCapacity = 16
	}
	
	ht := hashtable.NewHashTable(initialCapacity)
	for _, item := range wrapper.Items {
		ht.Insert(item.Key, item.Value)
	}
	
	return ht, nil
}

// SaveToJSONFile сохраняет любую структуру данных в JSON файл
func SaveToJSONFile(filename string, data interface{}) error {
	jsonData, err := json.MarshalIndent(data, "", "  ")
	if err != nil {
		return fmt.Errorf("json marshal error: %v", err)
	}
	
	// Используем WriteFile из os пакета
	err = os.WriteFile(filename, jsonData, 0644)
	if err != nil {
		return fmt.Errorf("file write error: %v", err)
	}
	
	return nil
}

// LoadFromJSONFile загружает любую структуру данных из JSON файла
func LoadFromJSONFile(filename string, data interface{}) error {
	fileData, err := os.ReadFile(filename)
	if err != nil {
		return fmt.Errorf("file read error: %v", err)
	}
	
	if err := json.Unmarshal(fileData, data); err != nil {
		return fmt.Errorf("json unmarshal error: %v", err)
	}
	
	return nil
}

// CompareSizes сравнивает размеры JSON и Gob сериализации
func CompareSizes(jsonData []byte, gobData []byte) (int, int, float64) {
	jsonSize := len(jsonData)
	gobSize := len(gobData)
	
	percentage := 0.0
	if jsonSize > 0 {
		percentage = float64(gobSize) / float64(jsonSize) * 100
	}
	
	return jsonSize, gobSize, percentage
}

// SaveHashTableToJSONFile сохраняет хеш-таблицу в JSON файл
func SaveHashTableToJSONFile(ht *hashtable.HashTable, filename string) error {
	jsonData, err := MarshalHashTableToJSON(ht)
	if err != nil {
		return err
	}
	
	return os.WriteFile(filename, jsonData, 0644)
}

// LoadHashTableFromJSONFile загружает хеш-таблицу из JSON файла
func LoadHashTableFromJSONFile(filename string) (*hashtable.HashTable, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}
	
	return UnmarshalHashTableFromJSON(data)
}

// SaveArrayToJSONFile сохраняет массив в JSON файл
func SaveArrayToJSONFile(arr *array.Array, filename string) error {
	jsonData, err := MarshalArrayToJSON(arr)
	if err != nil {
		return err
	}
	
	return os.WriteFile(filename, jsonData, 0644)
}

// LoadArrayFromJSONFile загружает массив из JSON файла
func LoadArrayFromJSONFile(filename string) (*array.Array, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}
	
	return UnmarshalArrayFromJSON(data)
}
