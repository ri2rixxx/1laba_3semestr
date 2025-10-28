package array

import "fmt"

type Array struct {
	data []string
	size int
}

func NewArray() *Array {
	return &Array{
		data: make([]string, 10),
		size: 0,
	}
}

func (a *Array) resize() {
	newCapacity := len(a.data) * 2
	if newCapacity == 0 {
		newCapacity = 10
	}
	newData := make([]string, newCapacity)
	copy(newData, a.data)
	a.data = newData
}

func (a *Array) Add(value string) {
	if a.size == len(a.data) {
		a.resize()
	}
	a.data[a.size] = value
	a.size++
}

func (a *Array) Insert(index int, value string) {
	if index < 0 || index > a.size {
		return
	}

	if a.size == len(a.data) {
		a.resize()
	}

	for i := a.size; i > index; i-- {
		a.data[i] = a.data[i-1]
	}
	a.data[index] = value
	a.size++
}

func (a *Array) Get(index int) (string, bool) {
	if index < 0 || index >= a.size {
		return "", false
	}
	return a.data[index], true
}

func (a *Array) Remove(index int) {
	if index < 0 || index >= a.size {
		return
	}

	for i := index; i < a.size-1; i++ {
		a.data[i] = a.data[i+1]
	}
	a.size--
}

func (a *Array) Change(index int, value string) {
	if index < 0 || index >= a.size {
		return
	}
	a.data[index] = value
}

func (a *Array) Length() int {
	return a.size
}

func (a *Array) Print() {
	for i := 0; i < a.size; i++ {
		fmt.Printf("\"%s\" ", a.data[i])
	}
	fmt.Println()
}
