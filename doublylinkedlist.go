package doublylinkedlist

import "fmt"

type DNode struct {
	Data string
	Next *DNode
	Prev *DNode
}

type DoublyLinkedList struct {
	head *DNode
	tail *DNode
}

func NewDoublyLinkedList() *DoublyLinkedList {
	return &DoublyLinkedList{head: nil, tail: nil}
}

func (d *DoublyLinkedList) AddToHead(value string) {
	newNode := &DNode{Data: value, Next: nil, Prev: nil}
	if d.head == nil {
		d.head = newNode
		d.tail = newNode
	} else {
		newNode.Next = d.head
		d.head.Prev = newNode
		d.head = newNode
	}
}

func (d *DoublyLinkedList) AddToTail(value string) {
	newNode := &DNode{Data: value, Next: nil, Prev: nil}
	if d.tail == nil {
		d.head = newNode
		d.tail = newNode
	} else {
		d.tail.Next = newNode
		newNode.Prev = d.tail
		d.tail = newNode
	}
}

func (d *DoublyLinkedList) AddAfter(afterValue string, newValue string) {
	current := d.head
	for current != nil && current.Data != afterValue {
		current = current.Next
	}

	if current != nil {
		newNode := &DNode{Data: newValue, Next: current.Next, Prev: current}
		if current.Next != nil {
			current.Next.Prev = newNode
		}
		current.Next = newNode
		if current == d.tail {
			d.tail = newNode
		}
	}
}

func (d *DoublyLinkedList) AddBefore(beforeValue string, newValue string) {
	current := d.head
	for current != nil && current.Data != beforeValue {
		current = current.Next
	}

	if current != nil {
		newNode := &DNode{Data: newValue, Next: current, Prev: current.Prev}
		if current.Prev != nil {
			current.Prev.Next = newNode
		} else {
			d.head = newNode
		}
		current.Prev = newNode
	}
}

func (d *DoublyLinkedList) RemoveFromHead() {
	if d.head == nil {
		return
	}

	if d.head == d.tail {
		d.head = nil
		d.tail = nil
		return
	}

	d.head = d.head.Next
	d.head.Prev = nil
}

func (d *DoublyLinkedList) RemoveFromTail() {
	if d.tail == nil {
		return
	}

	if d.head == d.tail {
		d.head = nil
		d.tail = nil
		return
	}

	d.tail = d.tail.Prev
	d.tail.Next = nil
}

func (d *DoublyLinkedList) RemoveAfter(afterValue string) {
	current := d.head
	for current != nil && current.Data != afterValue {
		current = current.Next
	}

	if current != nil && current.Next != nil {
		toDelete := current.Next
		current.Next = toDelete.Next
		if toDelete.Next != nil {
			toDelete.Next.Prev = current
		} else {
			d.tail = current
		}
	}
}

func (d *DoublyLinkedList) RemoveBefore(beforeValue string) {
	current := d.head
	for current != nil && current.Data != beforeValue {
		current = current.Next
	}

	if current != nil && current.Prev != nil {
		toDelete := current.Prev
		if toDelete.Prev != nil {
			toDelete.Prev.Next = current
		} else {
			d.head = current
		}
		current.Prev = toDelete.Prev
	}
}

func (d *DoublyLinkedList) RemoveByValue(value string) {
	current := d.head
	for current != nil && current.Data != value {
		current = current.Next
	}

	if current != nil {
		if current.Prev != nil {
			current.Prev.Next = current.Next
		} else {
			d.head = current.Next
		}

		if current.Next != nil {
			current.Next.Prev = current.Prev
		} else {
			d.tail = current.Prev
		}
	}
}

func (d *DoublyLinkedList) Search(value string) bool {
	current := d.head
	for current != nil {
		if current.Data == value {
			return true
		}
		current = current.Next
	}
	return false
}

func (d *DoublyLinkedList) PrintForward() {
	current := d.head
	fmt.Print("Список (прямой порядок): ")
	for current != nil {
		fmt.Printf("\"%s\"", current.Data)
		if current.Next != nil {
			fmt.Print(" <-> ")
		}
		current = current.Next
	}
	fmt.Println()
}

func (d *DoublyLinkedList) PrintBackward() {
	current := d.tail
	fmt.Print("Список (обратный порядок): ")
	for current != nil {
		fmt.Printf("\"%s\"", current.Data)
		if current.Prev != nil {
			fmt.Print(" <-> ")
		}
		current = current.Prev
	}
	fmt.Println()
}

func (d *DoublyLinkedList) GetHead() *DNode {
	return d.head
}

func (d *DoublyLinkedList) GetTail() *DNode {
	return d.tail
}
