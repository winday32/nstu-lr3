package main

import (
    "fmt"
    "go-lab3/internal/array"
    "go-lab3/internal/list"
    "go-lab3/internal/queue"
    "go-lab3/internal/stack"
    "go-lab3/internal/tree"
    "go-lab3/serializers"
)

func main() {
	fmt.Println("=== Лабораторная работа №3 ===")
	
	// 1. Array
	fmt.Println("\n1. Array:")
	arr := array.NewArray(5)
	arr.AddElementEnd("Hello")
	arr.AddElementEnd("World")
	arr.Print()
	
	// 2. Doubly Linked List
	fmt.Println("\n2. Doubly Linked List:")
	dl := list.NewDFList()
	dl.AddNodeHead("First")
	dl.AddNodeTail("Second")
	dl.Print()
	
	// 3. Singly Linked List
	fmt.Println("\n3. Singly Linked List:")
	sl := list.NewForwardList()
	sl.PushFront("Front")
	sl.PushBack("Back")
	sl.Print()
	
	// 4. Stack
	fmt.Println("\n4. Stack:")
	st := stack.NewStack()
	st.Push("Bottom")
	st.Push("Top")
	st.Print()
	
	// 5. Queue
	fmt.Println("\n5. Queue:")
	q := queue.NewQueue()
	q.Enqueue("First")
	q.Enqueue("Second")
	q.Print()
	
	// 6. Binary Tree
	fmt.Println("\n6. Binary Tree:")
	bt := tree.NewBTree()
	bt.AddNode(50)
	bt.AddNode(30)
	bt.AddNode(70)
	bt.Print()
	
	// JSON сериализация
	fmt.Println("\n7. JSON Сериализация:")
	
	jsonData, _ := serializers.MarshalArrayToJSON(arr)
	fmt.Printf("Array JSON: %s\n", string(jsonData))
	
	jsonData, _ = serializers.MarshalDoublyLinkedListToJSON(dl)
	fmt.Printf("DoublyLinkedList JSON: %s\n", string(jsonData))
	
	fmt.Println("\n=== Готово! ===")
}
