package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"

	"1laba_go/array"
	"1laba_go/doublylinkedlist"
	"1laba_go/linkedlist"
	"1laba_go/queue"
	"1laba_go/stack"
	"1laba_go/tree"
)

func toUpper(s string) string {
	return strings.ToUpper(s)
}

func saveArrayToFile(filename string, arr *array.Array) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Println("Ошибка открытия файла для записи!", err)
		return
	}
	defer file.Close()

	file.WriteString("ARRAY ")
	for i := 0; i < arr.Length(); i++ {
		value, _ := arr.Get(i)
		file.WriteString(value + " ")
	}
	file.WriteString("\n")
	fmt.Println("Данные массива сохранены в", filename)
}

func loadArrayFromFile(filename string, arr *array.Array) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Println("Ошибка открытия файла для чтения!", err)
		return
	}
	defer file.Close()

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		parts := strings.Fields(line)
		if len(parts) > 0 && parts[0] == "ARRAY" {
			for i := 1; i < len(parts); i++ {
				arr.Add(parts[i])
			}
		}
	}
	fmt.Println("Данные массива загружены из", filename)
}

func saveLinkedListToFile(filename string, list *linkedlist.LinkedList) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Println("Ошибка открытия файла для записи!", err)
		return
	}
	defer file.Close()

	file.WriteString("LINKED_LIST ")
	current := list.GetHead()
	for current != nil {
		file.WriteString(current.Data + " ")
		current = current.Next
	}
	file.WriteString("\n")
	fmt.Println("Данные списка сохранены в", filename)
}

func loadLinkedListFromFile(filename string, list *linkedlist.LinkedList) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Println("Ошибка открытия файла для чтения!", err)
		return
	}
	defer file.Close()

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		parts := strings.Fields(line)
		if len(parts) > 0 && parts[0] == "LINKED_LIST" {
			for i := 1; i < len(parts); i++ {
				list.AddLast(parts[i])
			}
		}
	}
	fmt.Println("Данные списка загружены из", filename)
}

func saveDoublyLinkedListToFile(filename string, dlist *doublylinkedlist.DoublyLinkedList) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Println("Ошибка открытия файла для записи!", err)
		return
	}
	defer file.Close()

	file.WriteString("DOUBLY_LINKED_LIST ")
	current := dlist.GetHead()
	for current != nil {
		file.WriteString(current.Data + " ")
		current = current.Next
	}
	file.WriteString("\n")
	fmt.Println("Данные двусвязного списка сохранены в", filename)
}

func loadDoublyLinkedListFromFile(filename string, dlist *doublylinkedlist.DoublyLinkedList) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Println("Ошибка открытия файла для чтения!", err)
		return
	}
	defer file.Close()

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		parts := strings.Fields(line)
		if len(parts) > 0 && parts[0] == "DOUBLY_LINKED_LIST" {
			for i := 1; i < len(parts); i++ {
				dlist.AddToTail(parts[i])
			}
		}
	}
	fmt.Println("Данные двусвязного списка загружены из", filename)
}

func saveStackToFile(filename string, s *stack.Stack) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Println("Ошибка открытия файла для записи!", err)
		return
	}
	defer file.Close()

	file.WriteString("STACK ")
	
	// Копируем элементы во временный срез
	tempSlice := make([]string, 0)
	tempStack := stack.NewStack()
	
	// Создаем копию стека для обхода
	for !s.IsEmpty() {
		value, _ := s.Top()
		tempSlice = append([]string{value}, tempSlice...)
		tempStack.Push(value)
		s.Pop()
	}
	
	// Восстанавливаем оригинальный стек
	for !tempStack.IsEmpty() {
		value, _ := tempStack.Top()
		s.Push(value)
		tempStack.Pop()
	}
	
	// Записываем в файл (от дна к вершине)
	for _, value := range tempSlice {
		file.WriteString(value + " ")
	}
	file.WriteString("\n")
	fmt.Println("Данные стека сохранены в", filename)
}

func loadStackFromFile(filename string, s *stack.Stack) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Println("Ошибка открытия файла для чтения!", err)
		return
	}
	defer file.Close()

	for !s.IsEmpty() {
		s.Pop()
	}

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		parts := strings.Fields(line)
		if len(parts) > 0 && parts[0] == "STACK" {
			// Восстанавливаем стек в правильном порядке
			for i := len(parts) - 1; i >= 1; i-- {
				s.Push(parts[i])
			}
		}
	}
	fmt.Println("Данные стека загружены из", filename)
}

func saveQueueToFile(filename string, q *queue.Queue) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Println("Ошибка открытия файла для записи!", err)
		return
	}
	defer file.Close()

	file.WriteString("QUEUE ")
	
	// Создаем временную очередь для копирования
	tempSlice := make([]string, 0)
	tempQueue := queue.NewQueue()
	
	// Копируем элементы
	for !q.IsEmpty() {
		value, _ := q.Peek()
		tempSlice = append(tempSlice, value)
		tempQueue.Push(value)
		q.Pop()
	}
	
	// Восстанавливаем оригинальную очередь
	for !tempQueue.IsEmpty() {
		value, _ := tempQueue.Peek()
		q.Push(value)
		tempQueue.Pop()
	}
	
	for _, value := range tempSlice {
		file.WriteString(value + " ")
	}
	file.WriteString("\n")
	fmt.Println("Данные очереди сохранены в", filename)
}

func loadQueueFromFile(filename string, q *queue.Queue) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Println("Ошибка открытия файла для чтения!", err)
		return
	}
	defer file.Close()

	for !q.IsEmpty() {
		q.Pop()
	}

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		parts := strings.Fields(line)
		if len(parts) > 0 && parts[0] == "QUEUE" {
			for i := 1; i < len(parts); i++ {
				q.Push(parts[i])
			}
		}
	}
	fmt.Println("Данные очереди загружены из", filename)
}

func saveTreeToFile(filename string, t *tree.CompleteBinaryTree) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Println("Ошибка открытия файла для записи!", err)
		return
	}
	defer file.Close()

	file.WriteString("TREE_LEVEL_ORDER ")
	if t.Root != nil {
		levelOrder := t.LevelOrder()
		for _, value := range levelOrder {
			file.WriteString(strconv.Itoa(value) + " ")
		}
	}
	file.WriteString("\n")
	fmt.Println("Данные дерева сохранены в", filename)
}

func loadTreeFromFile(filename string, t *tree.CompleteBinaryTree) {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Println("Ошибка открытия файла для чтения!", err)
		return
	}
	defer file.Close()

	t.Clear()

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		parts := strings.Fields(line)
		if len(parts) > 0 && parts[0] == "TREE_LEVEL_ORDER" {
			for i := 1; i < len(parts); i++ {
				if value, err := strconv.Atoi(parts[i]); err == nil {
					t.Insert(value)
				}
			}
		}
	}
	fmt.Println("Данные дерева загружены из", filename)
}

func arrayMenu() {
	scanner := bufio.NewScanner(os.Stdin)
	arr := array.NewArray()

	for {
		fmt.Println("\n=== МАССИВ ===")
		fmt.Println("Доступные команды: MPUSH, MINSERT, MGET, MDEL, MCHANGE, MLEN, PRINT M, SAVE, LOAD, BACK")
		fmt.Print("Введите команду: ")
		scanner.Scan()
		command := scanner.Text()

		if command == "" {
			continue
		}

		parts := strings.Fields(command)
		mainCommand := toUpper(parts[0])

		switch mainCommand {
		case "MPUSH":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение для добавления")
				continue
			}
			arr.Add(parts[1])
			fmt.Println("MPUSH выполнено")

		case "MINSERT":
			if len(parts) < 3 {
				fmt.Println("Ошибка: укажите индекс и значение")
				continue
			}
			index, err := strconv.Atoi(parts[1])
			if err != nil {
				fmt.Println("Ошибка: неверный индекс")
				continue
			}
			arr.Insert(index, parts[2])
			fmt.Println("MINSERT выполнено")

		case "MGET":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите индекс")
				continue
			}
			index, err := strconv.Atoi(parts[1])
			if err != nil {
				fmt.Println("Ошибка: неверный индекс")
				continue
			}
			value, ok := arr.Get(index)
			if ok {
				fmt.Println("MGET:", value)
			} else {
				fmt.Println("Неверный индекс!")
			}

		case "MDEL":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите индекс")
				continue
			}
			index, err := strconv.Atoi(parts[1])
			if err != nil {
				fmt.Println("Ошибка: неверный индекс")
				continue
			}
			arr.Remove(index)
			fmt.Println("MDEL выполнено")

		case "MCHANGE":
			if len(parts) < 3 {
				fmt.Println("Ошибка: укажите индекс и значение")
				continue
			}
			index, err := strconv.Atoi(parts[1])
			if err != nil {
				fmt.Println("Ошибка: неверный индекс")
				continue
			}
			arr.Change(index, parts[2])
			fmt.Println("MCHANGE выполнено")

		case "MLEN":
			fmt.Println("MLEN:", arr.Length())

		case "PRINT":
			if len(parts) > 1 && toUpper(parts[1]) == "M" {
				fmt.Print("Массив: ")
				arr.Print()
			}

		case "SAVE":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите имя файла")
				continue
			}
			saveArrayToFile(parts[1], arr)

		case "LOAD":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите имя файла")
				continue
			}
			loadArrayFromFile(parts[1], arr)

		case "BACK":
			fmt.Println("Возврат в главное меню...")
			return

		default:
			fmt.Println("Неизвестная команда!")
		}
	}
}

func linkedListMenu() {
	scanner := bufio.NewScanner(os.Stdin)
	list := linkedlist.NewLinkedList()

	for {
		fmt.Println("\n=== ОДНОСВЯЗНЫЙ СПИСОК ===")
		fmt.Println("Доступные команды: FPUSH_HEAD, FPUSH_TAIL, FINSERT_AFTER, FINSERT_BEFORE, FDEL_HEAD, FDEL_TAIL, FDEL_AFTER, FDEL_BEFORE, FDEL_VALUE, FSEARCH, PRINT F FORWARD, PRINT F BACKWARD, SAVE, LOAD, BACK")
		fmt.Print("Введите команду: ")
		scanner.Scan()
		command := scanner.Text()

		if command == "" {
			continue
		}

		parts := strings.Fields(command)
		mainCommand := toUpper(parts[0])

		switch mainCommand {
		case "FPUSH_HEAD":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение")
				continue
			}
			list.AddFirst(parts[1])

		case "FPUSH_TAIL":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение")
				continue
			}
			list.AddLast(parts[1])

		case "FINSERT_AFTER":
			if len(parts) < 3 {
				fmt.Println("Ошибка: укажите значение после которого вставить и новое значение")
				continue
			}
			list.AddAfter(parts[1], parts[2])

		case "FINSERT_BEFORE":
			if len(parts) < 3 {
				fmt.Println("Ошибка: укажите значение перед которым вставить и новое значение")
				continue
			}
			list.AddBefore(parts[1], parts[2])

		case "FDEL_HEAD":
			list.RemoveFirst()

		case "FDEL_TAIL":
			list.RemoveLast()

		case "FDEL_AFTER":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение после которого удалить")
				continue
			}
			list.RemoveAfter(parts[1])

		case "FDEL_BEFORE":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение перед которым удалить")
				continue
			}
			list.RemoveBefore(parts[1])

		case "FDEL_VALUE":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение для удаления")
				continue
			}
			list.RemoveValue(parts[1])

		case "FSEARCH":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение для поиска")
				continue
			}
			if list.Find(parts[1]) {
				fmt.Println("Элемент \"" + parts[1] + "\" найден")
			} else {
				fmt.Println("Элемент \"" + parts[1] + "\" не найден")
			}

		case "PRINT":
			if len(parts) > 1 && toUpper(parts[1]) == "F" {
				if len(parts) > 2 && toUpper(parts[2]) == "BACKWARD" {
					list.PrintBackward()
				} else {
					list.PrintForward()
				}
			}

		case "SAVE":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите имя файла")
				continue
			}
			saveLinkedListToFile(parts[1], list)

		case "LOAD":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите имя файла")
				continue
			}
			loadLinkedListFromFile(parts[1], list)

		case "BACK":
			fmt.Println("Возврат в главное меню...")
			return

		default:
			fmt.Println("Неизвестная команда!")
		}
	}
}

func doublyLinkedListMenu() {
	scanner := bufio.NewScanner(os.Stdin)
	dlist := doublylinkedlist.NewDoublyLinkedList()

	for {
		fmt.Println("\n=== ДВУСВЯЗНЫЙ СПИСОК ===")
		fmt.Println("Доступные команды: LPUSH_HEAD, LPUSH_TAIL, LINSERT_AFTER, LINSERT_BEFORE, LDEL_HEAD, LDEL_TAIL, LDEL_AFTER, LDEL_BEFORE, LDEL_VALUE, LSEARCH, PRINT L FORWARD, PRINT L BACKWARD, SAVE, LOAD, BACK")
		fmt.Print("Введите команду: ")
		scanner.Scan()
		command := scanner.Text()

		if command == "" {
			continue
		}

		parts := strings.Fields(command)
		mainCommand := toUpper(parts[0])

		switch mainCommand {
		case "LPUSH_HEAD":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение")
				continue
			}
			dlist.AddToHead(parts[1])

		case "LPUSH_TAIL":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение")
				continue
			}
			dlist.AddToTail(parts[1])

		case "LINSERT_AFTER":
			if len(parts) < 3 {
				fmt.Println("Ошибка: укажите значение после которого вставить и новое значение")
				continue
			}
			dlist.AddAfter(parts[1], parts[2])

		case "LINSERT_BEFORE":
			if len(parts) < 3 {
				fmt.Println("Ошибка: укажите значение перед которым вставить и новое значение")
				continue
			}
			dlist.AddBefore(parts[1], parts[2])

		case "LDEL_HEAD":
			dlist.RemoveFromHead()

		case "LDEL_TAIL":
			dlist.RemoveFromTail()

		case "LDEL_AFTER":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение после которого удалить")
				continue
			}
			dlist.RemoveAfter(parts[1])

		case "LDEL_BEFORE":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение перед которым удалить")
				continue
			}
			dlist.RemoveBefore(parts[1])

		case "LDEL_VALUE":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение для удаления")
				continue
			}
			dlist.RemoveByValue(parts[1])

		case "LSEARCH":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение для поиска")
				continue
			}
			if dlist.Search(parts[1]) {
				fmt.Println("Элемент \"" + parts[1] + "\" найден")
			} else {
				fmt.Println("Элемент \"" + parts[1] + "\" не найден")
			}

		case "PRINT":
			if len(parts) > 1 && toUpper(parts[1]) == "L" {
				if len(parts) > 2 && toUpper(parts[2]) == "BACKWARD" {
					dlist.PrintBackward()
				} else {
					dlist.PrintForward()
				}
			}

		case "SAVE":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите имя файла")
				continue
			}
			saveDoublyLinkedListToFile(parts[1], dlist)

		case "LOAD":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите имя файла")
				continue
			}
			loadDoublyLinkedListFromFile(parts[1], dlist)

		case "BACK":
			fmt.Println("Возврат в главное меню...")
			return

		default:
			fmt.Println("Неизвестная команда!")
		}
	}
}

func stackMenu() {
	scanner := bufio.NewScanner(os.Stdin)
	s := stack.NewStack()

	for {
		fmt.Println("\n=== СТЕК ===")
		fmt.Println("Доступные команды: SPUSH, SPOP, STOP, SISEMPTY, PRINT S, SAVE, LOAD, BACK")
		fmt.Print("Введите команду: ")
		scanner.Scan()
		command := scanner.Text()

		if command == "" {
			continue
		}

		parts := strings.Fields(command)
		mainCommand := toUpper(parts[0])

		switch mainCommand {
		case "SPUSH":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение")
				continue
			}
			s.Push(parts[1])
			fmt.Println("SPUSH выполнено")

		case "SPOP":
			s.Pop()
			fmt.Println("SPOP выполнено")

		case "STOP":
			value, ok := s.Top()
			if ok {
				fmt.Println("STOP:", value)
			} else {
				fmt.Println("Стек пуст!")
			}

		case "SISEMPTY":
			if s.IsEmpty() {
				fmt.Println("SISEMPTY: Стек пуст")
			} else {
				fmt.Println("SISEMPTY: Стек не пуст")
			}

		case "PRINT":
			if len(parts) > 1 && toUpper(parts[1]) == "S" {
				s.Print()
			}

		case "SAVE":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите имя файла")
				continue
			}
			saveStackToFile(parts[1], s)

		case "LOAD":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите имя файла")
				continue
			}
			loadStackFromFile(parts[1], s)

		case "BACK":
			fmt.Println("Возврат в главное меню...")
			return

		default:
			fmt.Println("Неизвестная команда!")
		}
	}
}

func queueMenu() {
	scanner := bufio.NewScanner(os.Stdin)
	q := queue.NewQueue()

	for {
		fmt.Println("\n=== ОЧЕРЕДЬ ===")
		fmt.Println("Доступные команды: QPUSH, QPOP, QPEEK, QISEMPTY, PRINT Q, SAVE, LOAD, BACK")
		fmt.Print("Введите команду: ")
		scanner.Scan()
		command := scanner.Text()

		if command == "" {
			continue
		}

		parts := strings.Fields(command)
		mainCommand := toUpper(parts[0])

		switch mainCommand {
		case "QPUSH":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите значение")
				continue
			}
			q.Push(parts[1])
			fmt.Println("QPUSH выполнено")

		case "QPOP":
			q.Pop()
			fmt.Println("QPOP выполнено")

		case "QPEEK":
			value, ok := q.Peek()
			if ok {
				fmt.Println("QPEEK:", value)
			} else {
				fmt.Println("Очередь пуста!")
			}

		case "QISEMPTY":
			if q.IsEmpty() {
				fmt.Println("QISEMPTY: Очередь пуста")
			} else {
				fmt.Println("QISEMPTY: Очередь не пуста")
			}

		case "PRINT":
			if len(parts) > 1 && toUpper(parts[1]) == "Q" {
				q.Print()
			}

		case "SAVE":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите имя файла")
				continue
			}
			saveQueueToFile(parts[1], q)

		case "LOAD":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите имя файла")
				continue
			}
			loadQueueFromFile(parts[1], q)

		case "BACK":
			fmt.Println("Возврат в главное меню...")
			return

		default:
			fmt.Println("Неизвестная команда!")
		}
	}
}

func treeMenu() {
	scanner := bufio.NewScanner(os.Stdin)
	t := tree.NewCompleteBinaryTree()

	for {
		fmt.Println("\n=== ПОЛНОЕ БИНАРНОЕ ДЕРЕВО ===")
		fmt.Println("Доступные команды: TINSERT, TSEARCH, TDELETE, VISUALIZE, TSIZE, TCLEAR, IS_COMPLETE, SAVE, LOAD, BACK")
		fmt.Print("Введите команду: ")
		scanner.Scan()
		command := scanner.Text()

		if command == "" {
			continue
		}

		parts := strings.Fields(command)
		mainCommand := toUpper(parts[0])

		switch mainCommand {
		case "TINSERT":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите число")
				continue
			}
			value, err := strconv.Atoi(parts[1])
			if err != nil {
				fmt.Println("Ошибка: введите целое число!")
				continue
			}
			t.Insert(value)
			fmt.Printf("Элемент %d добавлен.\n", value)

		case "TSEARCH":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите число для поиска")
				continue
			}
			value, err := strconv.Atoi(parts[1])
			if err != nil {
				fmt.Println("Ошибка: введите целое число!")
				continue
			}
			if t.Search(value) {
				fmt.Printf("TSEARCH: Элемент %d найден\n", value)
			} else {
				fmt.Printf("TSEARCH: Элемент %d не найден\n", value)
			}

		case "TDELETE":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите число для удаления")
				continue
			}
			value, err := strconv.Atoi(parts[1])
			if err != nil {
				fmt.Println("Ошибка: введите целое число!")
				continue
			}
			t.Delete(value)

		case "VISUALIZE":
			t.Visualize()

		case "TSIZE":
			fmt.Println("TSIZE:", t.Size())

		case "TCLEAR":
			t.Clear()

		case "IS_COMPLETE":
			t.IsComplete()

		case "SAVE":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите имя файла")
				continue
			}
			saveTreeToFile(parts[1], t)

		case "LOAD":
			if len(parts) < 2 {
				fmt.Println("Ошибка: укажите имя файла")
				continue
			}
			loadTreeFromFile(parts[1], t)

		case "BACK":
			fmt.Println("Возврат в главное меню...")
			return

		default:
			fmt.Println("Неизвестная команда!")
		}
	}
}

func main() {
	scanner := bufio.NewScanner(os.Stdin)

	fmt.Println("=== ГЛАВНОЕ МЕНЮ: СТРУКТУРЫ ДАННЫХ ===")
	fmt.Println("Доступные режимы: ARRAY, LIST, DLIST, STACK, QUEUE, TREE, EXIT")

	for {
		fmt.Print("Введите команду: ")
		scanner.Scan()
		command := scanner.Text()

		if command == "" {
			continue
		}

		mainCommand := toUpper(command)

		switch mainCommand {
		case "ARRAY":
			arrayMenu()
		case "LIST":
			linkedListMenu()
		case "DLIST":
			doublyLinkedListMenu()
		case "STACK":
			stackMenu()
		case "QUEUE":
			queueMenu()
		case "TREE":
			treeMenu()
		case "EXIT":
			fmt.Println("Выход из программы...")
			return
		default:
			fmt.Println("Неизвестная команда!")
			fmt.Println("Доступные команды: ARRAY, LIST, DLIST, STACK, QUEUE, TREE, EXIT")
		}
	}
}
