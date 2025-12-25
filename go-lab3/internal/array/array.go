package array

import (
	"errors"
	"fmt"
)

// Array - динамический массив строк
type Array struct {
	elements []string
	capacity int
	length   int
}

// NewArray создает новый массив с начальной емкостью
func NewArray(initialCapacity int) *Array {
	if initialCapacity <= 0 {
		initialCapacity = 10
	}
	return &Array{
		elements: make([]string, 0, initialCapacity),
		capacity: initialCapacity,
		length:   0,
	}
}

// extend увеличивает емкость массива в 2 раза
func (a *Array) extend() {
	newCapacity := a.capacity * 2
	if newCapacity == 0 {
		newCapacity = 10
	}
	
	// Создаем новый слайс с увеличенной емкостью
	newElements := make([]string, len(a.elements), newCapacity)
	copy(newElements, a.elements)
	a.elements = newElements
	a.capacity = newCapacity
}

// GetElement возвращает элемент по индексу
func (a *Array) GetElement(index int) (string, error) {
	if index < 0 || index >= a.length {
		return "", errors.New("индекс за пределами массива")
	}
	return a.elements[index], nil
}

// SetKey устанавливает значение элемента по индексу
func (a *Array) SetKey(key string, index int) error {
	if index < 0 || index >= a.length {
		return errors.New("индекс за пределами массива")
	}
	a.elements[index] = key
	return nil
}

// DeleteElement удаляет элемент по индексу со сдвигом
func (a *Array) DeleteElement(index int) error {
	if index < 0 || index >= a.length {
		return errors.New("индекс за пределами массива")
	}
	
	// Удаляем элемент с помощью среза
	a.elements = append(a.elements[:index], a.elements[index+1:]...)
	a.length--
	return nil
}

// AddElementAtIndex добавляет элемент в указанную позицию
func (a *Array) AddElementAtIndex(key string, index int) error {
	if index < 0 || index > a.length {
		return errors.New("индекс за пределами массива")
	}
	
	// Проверяем, нужно ли расширять массив
	if a.length >= len(a.elements) {
		a.extend()
	}
	
	// Если добавляем в конец
	if index == a.length {
		a.elements = append(a.elements, key)
	} else {
		// Вставляем в середину
		a.elements = append(a.elements[:index+1], a.elements[index:]...)
		a.elements[index] = key
	}
	
	a.length++
	return nil
}

// AddElementEnd добавляет элемент в конец массива
func (a *Array) AddElementEnd(key string) {
	a.elements = append(a.elements, key)
	a.length++
	
	// Обновляем capacity если нужно
	if len(a.elements) > a.capacity {
		a.capacity = len(a.elements) * 2
	}
}

// GetLength возвращает текущее количество элементов
func (a *Array) GetLength() int {
	return a.length
}

// Print выводит массив на экран
func (a *Array) Print() {
	fmt.Printf("Array (len: %d): [", a.length)
	for i, elem := range a.elements {
		if i > 0 {
			fmt.Print(", ")
		}
		fmt.Printf("%q", elem)
	}
	fmt.Println("]")
}

// GetElements возвращает все элементы (для fileio)
func (a *Array) GetElements() []string {
	return a.elements[:a.length]
}
