package main

import (
	"testing"
	"go-lab3/internal/array"
	"go-lab3/internal/list"
	"go-lab3/internal/queue"
	"go-lab3/internal/stack"
	"go-lab3/internal/tree"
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
}
