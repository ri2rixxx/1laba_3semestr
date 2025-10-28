package stack

import "fmt"

type Stack struct {
	data []string
	size int
}

func NewStack() *Stack {
	return &Stack{
		data: make([]string, 10),
		size: 0,
	}
}

func (s *Stack) resize() {
	newCapacity := len(s.data) * 2
	if newCapacity == 0 {
		newCapacity = 10
	}
	newData := make([]string, newCapacity)
	copy(newData, s.data)
	s.data = newData
}

func (s *Stack) Push(value string) {
	if s.size == len(s.data) {
		s.resize()
	}
	s.data[s.size] = value
	s.size++
}

func (s *Stack) Pop() {
	if s.size > 0 {
		s.size--
	}
}

func (s *Stack) Top() (string, bool) {
	if s.size > 0 {
		return s.data[s.size-1], true
	}
	return "", false
}

func (s *Stack) IsEmpty() bool {
	return s.size == 0
}

func (s *Stack) Print() {
	fmt.Print("Стек: ")
	for i := s.size - 1; i >= 0; i-- {
		fmt.Printf("\"%s\" ", s.data[i])
	}
	fmt.Println()
}
