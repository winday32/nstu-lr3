package serializers

import (
	"encoding/json"
	"fmt"
	"go-lab3/internal/array"
	"go-lab3/internal/list"
	"go-lab3/internal/queue"
	"go-lab3/internal/stack"
	"go-lab3/internal/tree"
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
