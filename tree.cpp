#include "tree.h"
#include <iostream>
#include <queue>
#include <cmath>
using namespace std;

// 1. Инициализация дерева
void initTree(CompleteBinaryTree& tree) {
    tree.root = nullptr;
    tree.size = 0;
}

// 2. Рекурсивное удаление дерева
void deleteTreeRecursive(TreeNode* node) {
    if (node == nullptr) return;
    deleteTreeRecursive(node->left);
    deleteTreeRecursive(node->right);
    delete node;
}

// 3. Освобождение памяти дерева
void freeTree(CompleteBinaryTree& tree) {
    deleteTreeRecursive(tree.root);
    tree.root = nullptr;
    tree.size = 0;
}

// 4. Проверка пустоты дерева
bool isEmptyTree(const CompleteBinaryTree& tree) {
    return tree.root == nullptr;
}

// 5. Очистка дерева
void clearTree(CompleteBinaryTree& tree) {
    deleteTreeRecursive(tree.root);
    tree.root = nullptr;
    tree.size = 0;
    cout << "Дерево очищено." << endl;
}

// 6. Поиск родителя последнего узла для вставки
TreeNode* findParentOfLastNode(CompleteBinaryTree& tree) {
    if (tree.root == nullptr) return nullptr;
    
    queue<TreeNode*> q;
    q.push(tree.root);
    
    while (!q.empty()) {
        TreeNode* current = q.front();
        q.pop();
        
        if (current->left == nullptr || current->right == nullptr) {
            return current;
        }
        
        q.push(current->left);
        q.push(current->right);
    }
    return nullptr;
}

// 7. ВСТАВКА В ПОЛНОЕ БИНАРНОЕ ДЕРЕВО
void insertToTree(CompleteBinaryTree& tree, int value) {
    TreeNode* newNode = new TreeNode;
    newNode->data = value;
    newNode->left = nullptr;
    newNode->right = nullptr;
    
    if (tree.root == nullptr) {
        tree.root = newNode;
        tree.size = 1;
        cout << "Элемент " << value << " добавлен в корень." << endl;
        return;
    }
    
    TreeNode* parent = findParentOfLastNode(tree);
    
    if (parent->left == nullptr) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    
    tree.size++;
    cout << "Элемент " << value << " добавлен. Размер: " << tree.size << endl;
}

// 8. Поиск самого глубокого и правого узла
TreeNode* findLastNodeAndParent(CompleteBinaryTree& tree, TreeNode** parent) {
    if (tree.root == nullptr) return nullptr;
    
    queue<TreeNode*> q;
    q.push(tree.root);
    TreeNode* lastNode = tree.root;
    *parent = nullptr;
    
    while (!q.empty()) {
        TreeNode* current = q.front();
        q.pop();
        
        lastNode = current;
        
        if (current->left != nullptr) {
            q.push(current->left);
            *parent = current;
        }
        if (current->right != nullptr) {
            q.push(current->right);
            *parent = current;
        }
    }
    
    return lastNode;
}

// 9. УДАЛЕНИЕ ПОСЛЕДНЕГО УЗЛА
void deleteLastNode(CompleteBinaryTree& tree) {
    if (tree.root == nullptr) {
        cout << "Нельзя удалить из пустого дерева." << endl;
        return;
    }
    
    if (tree.size == 1) {
        delete tree.root;
        tree.root = nullptr;
        tree.size = 0;
        cout << "Корень удален. Дерево пустое." << endl;
        return;
    }
    
    TreeNode* parent = nullptr;
    TreeNode* lastNode = findLastNodeAndParent(tree, &parent);
    
    if (lastNode == nullptr || parent == nullptr) {
        cout << "Ошибка при удалении." << endl;
        return;
    }
    
    int deletedValue = lastNode->data;
    
    if (parent->left == lastNode) {
        parent->left = nullptr;
    } else {
        parent->right = nullptr;
    }
    
    delete lastNode;
    tree.size--;
    cout << "Элемент " << deletedValue << " удален. Размер: " << tree.size << endl;
}

// 10. УДАЛЕНИЕ ПО ЗНАЧЕНИЮ
void deleteFromTree(CompleteBinaryTree& tree, int value) {
    if (isEmptyTree(tree)) {
        cout << "Нельзя удалить из пустого дерева." << endl;
        return;
    }
    
    // Находим узел для удаления
    TreeNode* nodeToDelete = nullptr;
    queue<TreeNode*> q;
    q.push(tree.root);
    
    while (!q.empty()) {
        TreeNode* current = q.front();
        q.pop();
        
        if (current->data == value) {
            nodeToDelete = current;
            break;
        }
        
        if (current->left != nullptr) {
            q.push(current->left);
        }
        if (current->right != nullptr) {
            q.push(current->right);
        }
    }
    
    if (nodeToDelete == nullptr) {
        cout << "Элемент " << value << " не найден." << endl;
        return;
    }
    
    // Находим последний узел
    TreeNode* parentOfLast = nullptr;
    TreeNode* lastNode = findLastNodeAndParent(tree, &parentOfLast);
    
    if (lastNode == nullptr || parentOfLast == nullptr) {
        cout << "Ошибка при поиске последнего узла." << endl;
        return;
    }
    
    // Если удаляемый узел - последний
    if (nodeToDelete == lastNode) {
        if (parentOfLast->left == lastNode) {
            parentOfLast->left = nullptr;
        } else {
            parentOfLast->right = nullptr;
        }
        delete lastNode;
        tree.size--;
        cout << "Элемент " << value << " удален." << endl;
        return;
    }
    
    // Заменяем данные и удаляем последний узел
    nodeToDelete->data = lastNode->data;
    
    if (parentOfLast->left == lastNode) {
        parentOfLast->left = nullptr;
    } else {
        parentOfLast->right = nullptr;
    }
    
    delete lastNode;
    tree.size--;
    cout << "Элемент " << value << " удален." << endl;
}

// 11. ПОИСК В ДЕРЕВЕ
bool searchInTree(const CompleteBinaryTree& tree, int value) {
    if (isEmptyTree(tree)) return false;
    
    queue<TreeNode*> q;
    q.push(tree.root);
    
    while (!q.empty()) {
        TreeNode* current = q.front();
        q.pop();
        
        if (current->data == value) {
            return true;
        }
        
        if (current->left != nullptr) {
            q.push(current->left);
        }
        if (current->right != nullptr) {
            q.push(current->right);
        }
    }
    
    return false;
}

// 12. ПЕЧАТЬ ДЕРЕВА
void printTree(const CompleteBinaryTree& tree) {
    if (isEmptyTree(tree)) {
        cout << "Дерево пустое." << endl;
        return;
    }

    cout << "Дерево (размер: " << tree.size << "): ";
    
    queue<TreeNode*> q;
    q.push(tree.root);
    
    while (!q.empty()) {
        TreeNode* current = q.front();
        q.pop();
        
        cout << current->data << " ";
        
        if (current->left != nullptr) {
            q.push(current->left);
        }
        if (current->right != nullptr) {
            q.push(current->right);
        }
    }
    cout << endl;
}

// 13. ПРОВЕРКА ЯВЛЯЕТСЯ ЛИ ДЕРЕВО ПОЛНЫМ
bool isCompleteTree(const CompleteBinaryTree& tree) {
    if (isEmptyTree(tree)) {
        cout << "Дерево пустое, оно считается полным." << endl;
        return true;
    }

    queue<TreeNode*> q;
    q.push(tree.root);
    bool nullFound = false;

    while (!q.empty()) {
        TreeNode* current = q.front();
        q.pop();

        if (current == nullptr) {
            nullFound = true;
        } else {
            if (nullFound) {
                cout << "Дерево НЕ является полным." << endl;
                return false;
            }
            q.push(current->left);
            q.push(current->right);
        }
    }

    cout << "Дерево является полным." << endl;
    return true;
}
