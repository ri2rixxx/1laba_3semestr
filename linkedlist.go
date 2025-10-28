package linkedlist

import "fmt"

type Node struct {
	Data string
	Next *Node
}

type LinkedList struct {
	head *Node
}

func NewLinkedList() *LinkedList {
	return &LinkedList{head: nil}
}

func (l *LinkedList) AddFirst(val string) {
	newNode := &Node{Data: val, Next: l.head}
	l.head = newNode
	fmt.Printf("Элемент \"%s\" добавлен в начало списка\n", val)
}

func (l *LinkedList) AddLast(val string) {
	newNode := &Node{Data: val, Next: nil}
	if l.head == nil {
		l.head = newNode
		fmt.Printf("Элемент \"%s\" добавлен в конец списка\n", val)
		return
	}

	temp := l.head
	for temp.Next != nil {
		temp = temp.Next
	}
	temp.Next = newNode
	fmt.Printf("Элемент \"%s\" добавлен в конец списка\n", val)
}

func (l *LinkedList) AddAfter(afterValue string, newValue string) {
	if l.head == nil {
		fmt.Println("Список пуст! Невозможно добавить после элемента.")
		return
	}

	current := l.head
	for current != nil && current.Data != afterValue {
		current = current.Next
	}

	if current != nil {
		newNode := &Node{Data: newValue, Next: current.Next}
		current.Next = newNode
		fmt.Printf("Элемент \"%s\" добавлен после \"%s\"\n", newValue, afterValue)
	} else {
		fmt.Printf("Элемент \"%s\" не найден в списке!\n", afterValue)
	}
}

func (l *LinkedList) AddBefore(beforeValue string, newValue string) {
	if l.head == nil {
		fmt.Println("Список пуст! Невозможно добавить перед элементом.")
		return
	}

	if l.head.Data == beforeValue {
		l.AddFirst(newValue)
		return
	}

	current := l.head
	for current.Next != nil && current.Next.Data != beforeValue {
		current = current.Next
	}

	if current.Next != nil {
		newNode := &Node{Data: newValue, Next: current.Next}
		current.Next = newNode
		fmt.Printf("Элемент \"%s\" добавлен перед \"%s\"\n", newValue, beforeValue)
	} else {
		fmt.Printf("Элемент \"%s\" не найден в списке!\n", beforeValue)
	}
}

func (l *LinkedList) RemoveFirst() {
	if l.head == nil {
		fmt.Println("Список пуст! Невозможно удалить из начала.")
		return
	}

	temp := l.head
	l.head = l.head.Next
	fmt.Printf("Элемент \"%s\" удален из начала списка\n", temp.Data)
}

func (l *LinkedList) RemoveLast() {
	if l.head == nil {
		fmt.Println("Список пуст! Невозможно удалить из конца.")
		return
	}

	if l.head.Next == nil {
		fmt.Printf("Элемент \"%s\" удален из конца списка\n", l.head.Data)
		l.head = nil
		return
	}

	temp := l.head
	for temp.Next.Next != nil {
		temp = temp.Next
	}

	fmt.Printf("Элемент \"%s\" удален из конца списка\n", temp.Next.Data)
	temp.Next = nil
}

func (l *LinkedList) RemoveAfter(afterValue string) {
	if l.head == nil {
		fmt.Println("Список пуст! Невозможно удалить после элемента.")
		return
	}

	current := l.head
	for current != nil && current.Data != afterValue {
		current = current.Next
	}

	if current != nil && current.Next != nil {
		toDelete := current.Next
		current.Next = current.Next.Next
		fmt.Printf("Элемент \"%s\" удален после \"%s\"\n", toDelete.Data, afterValue)
	} else if current != nil && current.Next == nil {
		fmt.Printf("После элемента \"%s\" нет элементов для удаления!\n", afterValue)
	} else {
		fmt.Printf("Элемент \"%s\" не найден в списке!\n", afterValue)
	}
}

func (l *LinkedList) RemoveBefore(beforeValue string) {
	if l.head == nil || l.head.Next == nil {
		fmt.Println("Список слишком короткий! Невозможно удалить перед элементом.")
		return
	}

	if l.head.Next.Data == beforeValue {
		l.RemoveFirst()
		return
	}

	current := l.head
	for current.Next != nil && current.Next.Next != nil && current.Next.Next.Data != beforeValue {
		current = current.Next
	}

	if current.Next != nil && current.Next.Next != nil && current.Next.Next.Data == beforeValue {
		toDelete := current.Next
		current.Next = current.Next.Next
		fmt.Printf("Элемент \"%s\" удален перед \"%s\"\n", toDelete.Data, beforeValue)
	} else {
		fmt.Printf("Элемент \"%s\" не найден или нет элемента перед ним!\n", beforeValue)
	}
}

func (l *LinkedList) RemoveValue(val string) {
	if l.head == nil {
		fmt.Println("Список пуст! Невозможно удалить элемент.")
		return
	}

	if l.head.Data == val {
		l.RemoveFirst()
		return
	}

	temp := l.head
	for temp.Next != nil && temp.Next.Data != val {
		temp = temp.Next
	}

	if temp.Next != nil {
		toDelete := temp.Next
		temp.Next = temp.Next.Next
		fmt.Printf("Элемент \"%s\" удален из списка\n", toDelete.Data)
	} else {
		fmt.Printf("Элемент \"%s\" не найден в списке!\n", val)
	}
}

func (l *LinkedList) Find(val string) bool {
	temp := l.head
	for temp != nil {
		if temp.Data == val {
			return true
		}
		temp = temp.Next
	}
	return false
}

func (l *LinkedList) PrintForward() {
	temp := l.head
	if temp == nil {
		fmt.Println("Список пуст!")
		return
	}

	fmt.Print("Список (прямой порядок): ")
	for temp != nil {
		fmt.Printf("\"%s\"", temp.Data)
		if temp.Next != nil {
			fmt.Print(" -> ")
		}
		temp = temp.Next
	}
	fmt.Println(" -> null")
}

func (l *LinkedList) PrintBackward() {
	if l.head == nil {
		fmt.Println("Список пуст!")
		return
	}

	// Собираем данные в срез для обратного вывода
	var data []string
	temp := l.head
	for temp != nil {
		data = append(data, temp.Data)
		temp = temp.Next
	}

	fmt.Print("Список (обратный порядок): ")
	for i := len(data) - 1; i >= 0; i-- {
		fmt.Printf("\"%s\"", data[i])
		if i > 0 {
			fmt.Print(" <- ")
		}
	}
	fmt.Println(" <- null")
}

func (l *LinkedList) GetHead() *Node {
	return l.head
}
