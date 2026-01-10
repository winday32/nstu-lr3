package serializers

import (
	"bytes"
	"encoding/gob"
	"fmt"
	"go-lab3/internal/array"
	"go-lab3/internal/hashtable"
	"go-lab3/internal/list"
	"go-lab3/internal/queue"
	"go-lab3/internal/stack"
	"go-lab3/internal/tree"
	"os"
)

// Регистрируем типы для gob
func init() {
	// Регистрируем пользовательские типы
	gob.Register(&hashtable.Item{})
	gob.Register([]interface{}{})
}

// === Array ===

// ArrayGobWrapper для Gob сериализации Array
type ArrayGobWrapper struct {
	Elements []string
	Length   int
}

func MarshalArrayToGob(arr *array.Array) ([]byte, error) {
	var buf bytes.Buffer
	encoder := gob.NewEncoder(&buf)
	
	wrapper := ArrayGobWrapper{
		Elements: make([]string, arr.GetLength()),
		Length:   arr.GetLength(),
	}
	
	for i := 0; i < arr.GetLength(); i++ {
		elem, err := arr.GetElement(i)
		if err != nil {
			return nil, err
		}
		wrapper.Elements[i] = elem
	}
	
	if err := encoder.Encode(wrapper); err != nil {
		return nil, fmt.Errorf("gob encode error: %v", err)
	}
	
	return buf.Bytes(), nil
}

func UnmarshalArrayFromGob(data []byte) (*array.Array, error) {
	var wrapper ArrayGobWrapper
	buf := bytes.NewBuffer(data)
	decoder := gob.NewDecoder(buf)
	
	if err := decoder.Decode(&wrapper); err != nil {
		return nil, fmt.Errorf("gob decode error: %v", err)
	}
	
	arr := array.NewArray(len(wrapper.Elements))
	for _, elem := range wrapper.Elements {
		arr.AddElementEnd(elem)
	}
	
	return arr, nil
}

func SaveArrayToGobFile(arr *array.Array, filename string) error {
	data, err := MarshalArrayToGob(arr)
	if err != nil {
		return err
	}
	
	return os.WriteFile(filename, data, 0644)
}

func LoadArrayFromGobFile(filename string) (*array.Array, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}
	
	return UnmarshalArrayFromGob(data)
}

// === DoublyLinkedList ===

// DoublyLinkedListGobWrapper для Gob сериализации DFList
type DoublyLinkedListGobWrapper struct {
	Keys []string
}

func MarshalDoublyLinkedListToGob(lst *list.DFList) ([]byte, error) {
	var buf bytes.Buffer
	encoder := gob.NewEncoder(&buf)
	
	wrapper := DoublyLinkedListGobWrapper{
		Keys: lst.GetAllKeys(),
	}
	
	if err := encoder.Encode(wrapper); err != nil {
		return nil, fmt.Errorf("gob encode error: %v", err)
	}
	
	return buf.Bytes(), nil
}

func UnmarshalDoublyLinkedListFromGob(data []byte) (*list.DFList, error) {
	var wrapper DoublyLinkedListGobWrapper
	buf := bytes.NewBuffer(data)
	decoder := gob.NewDecoder(buf)
	
	if err := decoder.Decode(&wrapper); err != nil {
		return nil, fmt.Errorf("gob decode error: %v", err)
	}
	
	lst := list.NewDFList()
	for _, key := range wrapper.Keys {
		lst.AddNodeTail(key)
	}
	
	return lst, nil
}

func SaveDoublyLinkedListToGobFile(lst *list.DFList, filename string) error {
	data, err := MarshalDoublyLinkedListToGob(lst)
	if err != nil {
		return err
	}
	
	return os.WriteFile(filename, data, 0644)
}

func LoadDoublyLinkedListFromGobFile(filename string) (*list.DFList, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}
	
	return UnmarshalDoublyLinkedListFromGob(data)
}

// === SinglyLinkedList ===

// SinglyLinkedListGobWrapper для Gob сериализации ForwardList
type SinglyLinkedListGobWrapper struct {
	Keys []string
}

func MarshalSinglyLinkedListToGob(lst *list.ForwardList) ([]byte, error) {
	var buf bytes.Buffer
	encoder := gob.NewEncoder(&buf)
	
	wrapper := SinglyLinkedListGobWrapper{
		Keys: lst.GetAllKeys(),
	}
	
	if err := encoder.Encode(wrapper); err != nil {
		return nil, fmt.Errorf("gob encode error: %v", err)
	}
	
	return buf.Bytes(), nil
}

func UnmarshalSinglyLinkedListFromGob(data []byte) (*list.ForwardList, error) {
	var wrapper SinglyLinkedListGobWrapper
	buf := bytes.NewBuffer(data)
	decoder := gob.NewDecoder(buf)
	
	if err := decoder.Decode(&wrapper); err != nil {
		return nil, fmt.Errorf("gob decode error: %v", err)
	}
	
	lst := list.NewForwardList()
	for _, key := range wrapper.Keys {
		lst.PushBack(key)
	}
	
	return lst, nil
}

func SaveSinglyLinkedListToGobFile(lst *list.ForwardList, filename string) error {
	data, err := MarshalSinglyLinkedListToGob(lst)
	if err != nil {
		return err
	}
	
	return os.WriteFile(filename, data, 0644)
}

func LoadSinglyLinkedListFromGobFile(filename string) (*list.ForwardList, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}
	
	return UnmarshalSinglyLinkedListFromGob(data)
}

// === Stack ===

// StackGobWrapper для Gob сериализации Stack
type StackGobWrapper struct {
	Keys []string
}

func MarshalStackToGob(st *stack.Stack) ([]byte, error) {
	var buf bytes.Buffer
	encoder := gob.NewEncoder(&buf)
	
	wrapper := StackGobWrapper{
		Keys: st.GetAllKeys(),
	}
	
	if err := encoder.Encode(wrapper); err != nil {
		return nil, fmt.Errorf("gob encode error: %v", err)
	}
	
	return buf.Bytes(), nil
}

func UnmarshalStackFromGob(data []byte) (*stack.Stack, error) {
	var wrapper StackGobWrapper
	buf := bytes.NewBuffer(data)
	decoder := gob.NewDecoder(buf)
	
	if err := decoder.Decode(&wrapper); err != nil {
		return nil, fmt.Errorf("gob decode error: %v", err)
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

func SaveStackToGobFile(st *stack.Stack, filename string) error {
	data, err := MarshalStackToGob(st)
	if err != nil {
		return err
	}
	
	return os.WriteFile(filename, data, 0644)
}

func LoadStackFromGobFile(filename string) (*stack.Stack, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}
	
	return UnmarshalStackFromGob(data)
}

// === Queue ===

// QueueGobWrapper для Gob сериализации Queue
type QueueGobWrapper struct {
	Keys []string
}

func MarshalQueueToGob(q *queue.Queue) ([]byte, error) {
	var buf bytes.Buffer
	encoder := gob.NewEncoder(&buf)
	
	wrapper := QueueGobWrapper{
		Keys: q.GetAllKeys(),
	}
	
	if err := encoder.Encode(wrapper); err != nil {
		return nil, fmt.Errorf("gob encode error: %v", err)
	}
	
	return buf.Bytes(), nil
}

func UnmarshalQueueFromGob(data []byte) (*queue.Queue, error) {
	var wrapper QueueGobWrapper
	buf := bytes.NewBuffer(data)
	decoder := gob.NewDecoder(buf)
	
	if err := decoder.Decode(&wrapper); err != nil {
		return nil, fmt.Errorf("gob decode error: %v", err)
	}
	
	q := queue.NewQueue()
	for _, key := range wrapper.Keys {
		if err := q.Enqueue(key); err != nil {
			return nil, err
		}
	}
	
	return q, nil
}

func SaveQueueToGobFile(q *queue.Queue, filename string) error {
	data, err := MarshalQueueToGob(q)
	if err != nil {
		return err
	}
	
	return os.WriteFile(filename, data, 0644)
}

func LoadQueueFromGobFile(filename string) (*queue.Queue, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}
	
	return UnmarshalQueueFromGob(data)
}

// === BinaryTree ===

// BinaryTreeGobWrapper для Gob сериализации BTree
type BinaryTreeGobWrapper struct {
	Keys []int
}

func MarshalBinaryTreeToGob(bt *tree.BTree) ([]byte, error) {
	var buf bytes.Buffer
	encoder := gob.NewEncoder(&buf)
	
	wrapper := BinaryTreeGobWrapper{
		Keys: bt.GetAllKeysBFS(),
	}
	
	if err := encoder.Encode(wrapper); err != nil {
		return nil, fmt.Errorf("gob encode error: %v", err)
	}
	
	return buf.Bytes(), nil
}

func UnmarshalBinaryTreeFromGob(data []byte) (*tree.BTree, error) {
	var wrapper BinaryTreeGobWrapper
	buf := bytes.NewBuffer(data)
	decoder := gob.NewDecoder(buf)
	
	if err := decoder.Decode(&wrapper); err != nil {
		return nil, fmt.Errorf("gob decode error: %v", err)
	}
	
	bt := tree.NewBTree()
	for _, key := range wrapper.Keys {
		if err := bt.AddNode(key); err != nil && err.Error() != "ключ уже существует в дереве" {
			fmt.Printf("Warning: %v\n", err)
		}
	}
	
	return bt, nil
}

func SaveBinaryTreeToGobFile(bt *tree.BTree, filename string) error {
	data, err := MarshalBinaryTreeToGob(bt)
	if err != nil {
		return err
	}
	
	return os.WriteFile(filename, data, 0644)
}

func LoadBinaryTreeFromGobFile(filename string) (*tree.BTree, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}
	
	return UnmarshalBinaryTreeFromGob(data)
}

// === HashTable ===

// HashTableGobWrapper для Gob сериализации HashTable
type HashTableGobWrapper struct {
	Items []hashtable.Item
	Size  int
}

func MarshalHashTableToGob(ht *hashtable.HashTable) ([]byte, error) {
	var buf bytes.Buffer
	encoder := gob.NewEncoder(&buf)
	
	wrapper := HashTableGobWrapper{
		Items: ht.GetAllItems(),
		Size:  ht.Size(),
	}
	
	if err := encoder.Encode(wrapper); err != nil {
		return nil, fmt.Errorf("gob encode error: %v", err)
	}
	
	return buf.Bytes(), nil
}

func UnmarshalHashTableFromGob(data []byte) (*hashtable.HashTable, error) {
	var wrapper HashTableGobWrapper
	buf := bytes.NewBuffer(data)
	decoder := gob.NewDecoder(buf)
	
	if err := decoder.Decode(&wrapper); err != nil {
		return nil, fmt.Errorf("gob decode error: %v", err)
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

func SaveHashTableToGobFile(ht *hashtable.HashTable, filename string) error {
	data, err := MarshalHashTableToGob(ht)
	if err != nil {
		return err
	}
	
	return os.WriteFile(filename, data, 0644)
}

func LoadHashTableFromGobFile(filename string) (*hashtable.HashTable, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}
	
	return UnmarshalHashTableFromGob(data)
}

// === Универсальные функции ===

// SaveToGobFile сохраняет любую структуру данных в файл
func SaveToGobFile(data interface{}, filename string) error {
	var buf bytes.Buffer
	encoder := gob.NewEncoder(&buf)
	
	if err := encoder.Encode(data); err != nil {
		return fmt.Errorf("gob encode error: %v", err)
	}
	
	return os.WriteFile(filename, buf.Bytes(), 0644)
}

// LoadFromGobFile загружает любую структуру данных из файла
func LoadFromGobFile(filename string, data interface{}) error {
	fileData, err := os.ReadFile(filename)
	if err != nil {
		return err
	}
	
	buf := bytes.NewBuffer(fileData)
	decoder := gob.NewDecoder(buf)
	
	if err := decoder.Decode(data); err != nil {
		return fmt.Errorf("gob decode error: %v", err)
	}
	
	return nil
}

// CompareGobAndJSON сравнивает размеры бинарной и JSON сериализации
func CompareGobAndJSON(data interface{}, jsonMarshalFunc func() ([]byte, error), gobMarshalFunc func() ([]byte, error)) (int, int, error) {
	jsonData, err := jsonMarshalFunc()
	if err != nil {
		return 0, 0, err
	}
	
	gobData, err := gobMarshalFunc()
	if err != nil {
		return 0, 0, err
	}
	
	return len(jsonData), len(gobData), nil
}
