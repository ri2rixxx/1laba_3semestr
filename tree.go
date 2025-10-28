package tree

import (
	"fmt"
)

type TreeNode struct {
	Data  int
	Left  *TreeNode
	Right *TreeNode
}

type CompleteBinaryTree struct {
	Root *TreeNode
	size int
}

func NewCompleteBinaryTree() *CompleteBinaryTree {
	return &CompleteBinaryTree{Root: nil, size: 0}
}

func findMin(node *TreeNode) *TreeNode {
	for node != nil && node.Left != nil {
		node = node.Left
	}
	return node
}

func deleteNodeRecursive(root *TreeNode, value int, size *int) *TreeNode {
	if root == nil {
		return nil
	}

	if value < root.Data {
		root.Left = deleteNodeRecursive(root.Left, value, size)
	} else if value > root.Data {
		root.Right = deleteNodeRecursive(root.Right, value, size)
	} else {
		if root.Left == nil {
			*size--
			return root.Right
		} else if root.Right == nil {
			*size--
			return root.Left
		}

		successor := findMin(root.Right)
		root.Data = successor.Data
		root.Right = deleteNodeRecursive(root.Right, successor.Data, size)
	}
	return root
}

func (t *CompleteBinaryTree) Insert(value int) {
	newNode := &TreeNode{Data: value, Left: nil, Right: nil}

	if t.Root == nil {
		t.Root = newNode
		t.size++
		fmt.Printf("Элемент %d добавлен.\n", value)
		return
	}

	current := t.Root
	for {
		if value < current.Data {
			if current.Left == nil {
				current.Left = newNode
				t.size++
				fmt.Printf("Элемент %d добавлен.\n", value)
				return
			}
			current = current.Left
		} else if value > current.Data {
			if current.Right == nil {
				current.Right = newNode
				t.size++
				fmt.Printf("Элемент %d добавлен.\n", value)
				return
			}
			current = current.Right
		} else {
			fmt.Printf("Элемент %d уже существует.\n", value)
			return
		}
	}
}

func (t *CompleteBinaryTree) Delete(value int) {
	if t.Root == nil {
		fmt.Println("Нельзя удалить из пустого дерева.")
		return
	}

	initialSize := t.size
	t.Root = deleteNodeRecursive(t.Root, value, &t.size)
	if t.size < initialSize {
		fmt.Printf("Элемент %d удален.\n", value)
	} else {
		fmt.Printf("Элемент %d не найден.\n", value)
	}
}

func (t *CompleteBinaryTree) Search(value int) bool {
	if t.Root == nil {
		return false
	}

	current := t.Root
	for current != nil {
		if current.Data == value {
			return true
		} else if value < current.Data {
			current = current.Left
		} else {
			current = current.Right
		}
	}
	return false
}

func (t *CompleteBinaryTree) Visualize() {
	if t.Root == nil {
		fmt.Println("Дерево пустое.")
		return
	}

	fmt.Println("\n=== ВИЗУАЛИЗАЦИЯ ДЕРЕВА ===")
	fmt.Println("Размер:", t.size)
	t.printTreeUtil(t.Root, "", true, " (ROOT)")
	fmt.Println("============================")
}

func (t *CompleteBinaryTree) printTreeUtil(node *TreeNode, prefix string, isLast bool, direction string) {
	if node == nil {
		return
	}

	fmt.Print(prefix)
	if isLast {
		fmt.Print("└──")
	} else {
		fmt.Print("├──")
	}
	fmt.Println(node.Data, direction)

	childPrefix := prefix
	if isLast {
		childPrefix += "   "
	} else {
		childPrefix += "│  "
	}

	if node.Left != nil || node.Right != nil {
		t.printTreeUtil(node.Left, childPrefix, node.Right == nil, " (LEFT)")
		if node.Right != nil {
			t.printTreeUtil(node.Right, childPrefix, true, " (RIGHT)")
		}
	}
}

func (t *CompleteBinaryTree) Size() int {
	return t.size
}

func (t *CompleteBinaryTree) Clear() {
	t.Root = nil
	t.size = 0
	fmt.Println("Дерево очищено.")
}

func (t *CompleteBinaryTree) IsComplete() bool {
	if t.Root == nil {
		fmt.Println("Дерево пустое, оно считается полным.")
		return true
	}

	queue := []*TreeNode{t.Root}
	nullFound := false

	for len(queue) > 0 {
		current := queue[0]
		queue = queue[1:]

		if current == nil {
			nullFound = true
		} else {
			if nullFound {
				fmt.Println("Дерево НЕ является полным.")
				return false
			}
			queue = append(queue, current.Left)
			queue = append(queue, current.Right)
		}
	}

	fmt.Println("Дерево является полным.")
	return true
}

func (t *CompleteBinaryTree) LevelOrder() []int {
	if t.Root == nil {
		return []int{}
	}

	var result []int
	queue := []*TreeNode{t.Root}

	for len(queue) > 0 {
		current := queue[0]
		queue = queue[1:]
		result = append(result, current.Data)

		if current.Left != nil {
			queue = append(queue, current.Left)
		}
		if current.Right != nil {
			queue = append(queue, current.Right)
		}
	}

	return result
}
