package serializers

import (
	"testing"
	"go-lab3/internal/array"
	"go-lab3/internal/list"
	"go-lab3/internal/queue"
	"go-lab3/internal/stack"
	"go-lab3/internal/tree"
)

func TestArrayJSONSerialization(t *testing.T) {
	arr := array.NewArray(5)
	arr.AddElementEnd("hello")
	arr.AddElementEnd("world")
	arr.AddElementEnd("test")

	jsonData, err := MarshalArrayToJSON(arr)
	if err != nil {
		t.Fatalf("MarshalArrayToJSON error: %v", err)
	}
	if len(jsonData) == 0 {
		t.Error("JSON data is empty")
	}

	newArr, err := UnmarshalArrayFromJSON(jsonData)
	if err != nil {
		t.Fatalf("UnmarshalArrayFromJSON error: %v", err)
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

func TestDoublyLinkedListJSONSerialization(t *testing.T) {
	dl := list.NewDFList()
	dl.AddNodeHead("a")
	dl.AddNodeTail("b")
	dl.AddNodeTail("c")

	jsonData, err := MarshalDoublyLinkedListToJSON(dl)
	if err != nil {
		t.Fatalf("MarshalDoublyLinkedListToJSON error: %v", err)
	}

	newDL, err := UnmarshalDoublyLinkedListFromJSON(jsonData)
	if err != nil {
		t.Fatalf("UnmarshalDoublyLinkedListFromJSON error: %v", err)
	}
	if dl.GetLength() != newDL.GetLength() {
		t.Errorf("Length mismatch: %d vs %d", dl.GetLength(), newDL.GetLength())
	}
}

func TestSinglyLinkedListJSONSerialization(t *testing.T) {
	sl := list.NewForwardList()
	sl.PushBack("x")
	sl.PushBack("y")
	sl.PushBack("z")

	jsonData, err := MarshalSinglyLinkedListToJSON(sl)
	if err != nil {
		t.Fatalf("MarshalSinglyLinkedListToJSON error: %v", err)
	}

	newSL, err := UnmarshalSinglyLinkedListFromJSON(jsonData)
	if err != nil {
		t.Fatalf("UnmarshalSinglyLinkedListFromJSON error: %v", err)
	}
	if sl.GetSize() != newSL.GetSize() {
		t.Errorf("Size mismatch: %d vs %d", sl.GetSize(), newSL.GetSize())
	}
}

func TestStackJSONSerialization(t *testing.T) {
	st := stack.NewStack()
	st.Push("first")
	st.Push("second")
	st.Push("third")

	jsonData, err := MarshalStackToJSON(st)
	if err != nil {
		t.Fatalf("MarshalStackToJSON error: %v", err)
	}

	newSt, err := UnmarshalStackFromJSON(jsonData)
	if err != nil {
		t.Fatalf("UnmarshalStackFromJSON error: %v", err)
	}
	if st.GetSize() != newSt.GetSize() {
		t.Errorf("Size mismatch: %d vs %d", st.GetSize(), newSt.GetSize())
	}

	// Проверяем порядок (LIFO)
	origTop, _ := st.Peek()
	newTop, _ := newSt.Peek()
	if origTop != newTop {
		t.Errorf("Top element mismatch: %s vs %s", origTop, newTop)
	}
}

func TestQueueJSONSerialization(t *testing.T) {
	q := queue.NewQueue()
	q.Enqueue("first")
	q.Enqueue("second")
	q.Enqueue("third")

	jsonData, err := MarshalQueueToJSON(q)
	if err != nil {
		t.Fatalf("MarshalQueueToJSON error: %v", err)
	}

	newQ, err := UnmarshalQueueFromJSON(jsonData)
	if err != nil {
		t.Fatalf("UnmarshalQueueFromJSON error: %v", err)
	}
	if q.GetSize() != newQ.GetSize() {
		t.Errorf("Size mismatch: %d vs %d", q.GetSize(), newQ.GetSize())
	}

	// Проверяем порядок (FIFO)
	origFront, _ := q.Front()
	newFront, _ := newQ.Front()
	if origFront != newFront {
		t.Errorf("Front element mismatch: %s vs %s", origFront, newFront)
	}
}

func TestBinaryTreeJSONSerialization(t *testing.T) {
	bt := tree.NewBTree()
	bt.AddNode(50)
	bt.AddNode(30)
	bt.AddNode(70)
	bt.AddNode(20)
	bt.AddNode(40)
	bt.AddNode(60)
	bt.AddNode(80)

	jsonData, err := MarshalBinaryTreeToJSON(bt)
	if err != nil {
		t.Fatalf("MarshalBinaryTreeToJSON error: %v", err)
	}

	newBt, err := UnmarshalBinaryTreeFromJSON(jsonData)
	if err != nil {
		t.Fatalf("UnmarshalBinaryTreeFromJSON error: %v", err)
	}

	// Проверяем, что все ключи присутствуют
	origKeys := bt.GetAllKeysBFS()
	newKeys := newBt.GetAllKeysBFS()
	
	if len(origKeys) != len(newKeys) {
		t.Errorf("Keys count mismatch: %d vs %d", len(origKeys), len(newKeys))
	}

	// Создаем мапы для проверки
	origMap := make(map[int]bool)
	for _, key := range origKeys {
		origMap[key] = true
	}
	
	for _, key := range newKeys {
		if !origMap[key] {
			t.Errorf("Key %d not found in original tree", key)
		}
	}
}
