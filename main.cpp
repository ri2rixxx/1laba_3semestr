#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <cctype>
#include <vector>
#include <queue>

#include "array/array.h"
#include "linked_list/linked_list.h"
#include "doubly_linked_list/doubly_linked_list.h"
#include "stack/stack.h"
#include "queue/queue.h"
#include "tree/tree.h"

using namespace std;

string toUpper(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

// Функции для работы с файлами
void saveArrayToFile(const string& filename, Array& arr) {
    ofstream file(filename);
    if (!file) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }
    file << "ARRAY ";
    for (int i = 0; i < arrayLength(arr); i++) {
        file << getFromArray(arr, i) << " ";
    }
    file << endl;
    file.close();
    cout << "Данные массива сохранены в " << filename << endl;
}

void loadArrayFromFile(const string& filename, Array& arr) {
    ifstream file(filename);
    if (!file) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }
    while (arrayLength(arr) > 0) {
        removeFromArray(arr, 0);
    }
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string command;
        ss >> command;
        if (command == "ARRAY") {
            string value;
            while (ss >> value) {
                addToArray(arr, value);
            }
        }
    }
    file.close();
    cout << "Данные массива загружены из " << filename << endl;
}

void saveLinkedListToFile(const string& filename, LinkedList& list) {
    ofstream file(filename);
    if (!file) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }
    file << "LINKED_LIST ";
    Node* current = getHead(list);
    while (current) {
        file << current->data << " ";
        current = current->next;
    }
    file << endl;
    file.close();
    cout << "Данные списка сохранены в " << filename << endl;
}

void loadLinkedListFromFile(const string& filename, LinkedList& list) {
    ifstream file(filename);
    if (!file) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }
    while (getHead(list)) {
        removeFirst(list);
    }
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string command;
        ss >> command;
        if (command == "LINKED_LIST") {
            string value;
            while (ss >> value) {
                addLast(list, value);
            }
        }
    }
    file.close();
    cout << "Данные списка загружены из " << filename << endl;
}

void saveDoublyLinkedListToFile(const string& filename, DoublyLinkedList& dlist) {
    ofstream file(filename);
    if (!file) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }
    file << "DOUBLY_LINKED_LIST ";
    DNode* current = getDHead(dlist);
    while (current) {
        file << current->data << " ";
        current = current->next;
    }
    file << endl;
    file.close();
    cout << "Данные двусвязного списка сохранены в " << filename << endl;
}

void loadDoublyLinkedListFromFile(const string& filename, DoublyLinkedList& dlist) {
    ifstream file(filename);
    if (!file) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }
    while (getDHead(dlist)) {
        removeFromHead(dlist);
    }
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string command;
        ss >> command;
        if (command == "DOUBLY_LINKED_LIST") {
            string value;
            while (ss >> value) {
                addToTail(dlist, value);
            }
        }
    }
    file.close();
    cout << "Данные двусвязного списка загружены из " << filename << endl;
}

void saveStackToFile(const string& filename, Stack& stack) {
    ofstream file(filename);
    if (!file) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }
    file << "STACK ";
    Stack tempStack;
    initStack(tempStack);
    
    // Копируем элементы во временный вектор
    vector<string> tempVector;
    Stack stackCopy;
    initStack(stackCopy);
    
    // Копируем стек
    for (int i = 0; i < stack.size; i++) {
        pushStack(stackCopy, stack.data[i]);
    }
    
    while (!isEmptyStack(stackCopy)) {
        tempVector.push_back(topStack(stackCopy));
        popStack(stackCopy);
    }
    
    freeStack(stackCopy);

    // Записываем в файл (от дна к вершине)
    for (int i = tempVector.size() - 1; i >= 0; i--) {
        file << tempVector[i] << " ";
    }
    file << endl;
    file.close();
    freeStack(tempStack);
    cout << "Данные стека сохранены в " << filename << endl;
}

void loadStackFromFile(const string& filename, Stack& stack) {
    ifstream file(filename);
    if (!file) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }
    while (!isEmptyStack(stack)) {
        popStack(stack);
    }
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string command;
        ss >> command;
        if (command == "STACK") {
            string value;
            vector<string> tempVector;
            while (ss >> value) {
                tempVector.push_back(value);
            }
            // Восстанавливаем стек в правильном порядке
            for (int i = tempVector.size() - 1; i >= 0; i--) {
                pushStack(stack, tempVector[i]);
            }
        }
    }
    file.close();
    cout << "Данные стека загружены из " << filename << endl;
}

void saveQueueToFile(const string& filename, Queue& queue) {
    ofstream file(filename);
    if (!file) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }
    file << "QUEUE ";
    // Временное хранение для правильного сохранения
    vector<string> tempVector;
    for (int i = 0; i < queue.size; i++) {
        int index = (queue.front + i) % queue.capacity;
        tempVector.push_back(queue.data[index]);
    }
    for (const string& value : tempVector) {
        file << value << " ";
    }
    file << endl;
    file.close();
    cout << "Данные очереди сохранены в " << filename << endl;
}

void loadQueueFromFile(const string& filename, Queue& queue) {
    ifstream file(filename);
    if (!file) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }
    while (!isEmptyQueue(queue)) {
        popQueue(queue);
    }
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string command;
        ss >> command;
        if (command == "QUEUE") {
            string value;
            while (ss >> value) {
                pushQueue(queue, value);
            }
        }
    }
    file.close();
    cout << "Данные очереди загружены из " << filename << endl;
}

void saveTreeToFile(const string& filename, CompleteBinaryTree& tree) {
    ofstream file(filename);
    if (!file) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }
    file << "TREE_LEVEL_ORDER ";
    if (tree.root != nullptr) {
        queue<TreeNode*> q;
        q.push(tree.root);
        while (!q.empty()) {
            TreeNode* current = q.front();
            q.pop();
            file << current->data << " ";
            if (current->left != nullptr) q.push(current->left);
            if (current->right != nullptr) q.push(current->right);
        }
    }
    file << endl;
    file.close();
    cout << "Данные дерева сохранены в " << filename << endl;
}

void loadTreeFromFile(const string& filename, CompleteBinaryTree& tree) {
    ifstream file(filename);
    if (!file) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }
    clearTree(tree);
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string command;
        ss >> command;
        if (command == "TREE_LEVEL_ORDER") {
            int value;
            while (ss >> value) {
                insertToTree(tree, value);
            }
        }
    }
    file.close();
    cout << "Данные дерева загружены из " << filename << endl;
}

void visualizeTree(CompleteBinaryTree& tree) {
    if (isEmptyTree(tree)) {
        cout << "Дерево пустое." << endl;
        return;
    }
    cout << "\n=== ВИЗУАЛИЗАЦИЯ ДЕРЕВА ===" << endl;
    cout << "Размер: " << tree.size << endl;
    printTree(tree);
    cout << "============================\n" << endl;
}

// Меню для Массива
void arrayMenu() {
    Array arr;
    initArray(arr);
    string command;
    string value;
    int index;
    
    while (true) {
        cout << "\n=== МАССИВ ===" << endl;
        cout << "Доступные команды: MPUSH, MINSERT, MGET, MDEL, MCHANGE, MLEN, PRINT M, SAVE, LOAD, BACK" << endl;
        cout << "Введите команду: ";
        getline(cin, command);
        
        if (command.empty()) continue;
        stringstream ss(command);
        string mainCommand;
        ss >> mainCommand;
        mainCommand = toUpper(mainCommand);
        
        if (mainCommand == "MPUSH") {
            cout << "Введите строку: ";
            getline(cin, value);
            addToArray(arr, value);
            cout << "MPUSH выполнено" << endl;
        }
        else if (mainCommand == "MINSERT") {
            cout << "Введите индекс: ";
            cin >> index;
            cin.ignore();
            cout << "Введите строку: ";
            getline(cin, value);
            insertToArray(arr, index, value);
            cout << "MINSERT выполнено" << endl;
        }
        else if (mainCommand == "MGET") {
            cout << "Введите индекс: ";
            cin >> index;
            cin.ignore();
            value = getFromArray(arr, index);
            if (!value.empty()) {
                cout << "MGET: " << value << endl;
            } else {
                cout << "Неверный индекс!" << endl;
            }
        }
        else if (mainCommand == "MDEL") {
            cout << "Введите индекс: ";
            cin >> index;
            cin.ignore();
            removeFromArray(arr, index);
            cout << "MDEL выполнено" << endl;
        }
        else if (mainCommand == "MCHANGE") {
            cout << "Введите индекс: ";
            cin >> index;
            cin.ignore();
            cout << "Введите новое значение: ";
            getline(cin, value);
            changeInArray(arr, index, value);
            cout << "MCHANGE выполнено" << endl;
        }
        else if (mainCommand == "MLEN") {
            cout << "MLEN: " << arrayLength(arr) << endl;
        }
        else if (mainCommand == "PRINT") {
            string next;
            ss >> next;
            if (toUpper(next) == "M") {
                cout << "Массив: ";
                printArray(arr);
            }
        }
        else if (mainCommand == "SAVE") {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);
            saveArrayToFile(filename, arr);
        }
        else if (mainCommand == "LOAD") {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);
            loadArrayFromFile(filename, arr);
        }
        else if (mainCommand == "BACK") {
            freeArray(arr);
            cout << "Возврат в главное меню..." << endl;
            return;
        }
        else {
            cout << "Неизвестная команда!" << endl;
        }
    }
}

// Меню для Односвязного списка
void linkedListMenu() {
    LinkedList list;
    initList(list);
    string command;
    string value, afterValue, beforeValue;
    
    while (true) {
        cout << "\n=== ОДНОСВЯЗНЫЙ СПИСОК ===" << endl;
        cout << "Доступные команды: FPUSH_HEAD, FPUSH_TAIL, FINSERT_AFTER, FINSERT_BEFORE, FDEL_HEAD, FDEL_TAIL, FDEL_AFTER, FDEL_BEFORE, FDEL_VALUE, FSEARCH, PRINT F FORWARD, PRINT F BACKWARD, SAVE, LOAD, BACK" << endl;
        cout << "Введите команду: ";
        getline(cin, command);
        
        if (command.empty()) continue;
        stringstream ss(command);
        string mainCommand;
        ss >> mainCommand;
        mainCommand = toUpper(mainCommand);
        
        if (mainCommand == "FPUSH_HEAD") {
            cout << "Введите строку: ";
            getline(cin, value);
            addFirst(list, value);
        }
        else if (mainCommand == "FPUSH_TAIL") {
            cout << "Введите строку: ";
            getline(cin, value);
            addLast(list, value);
        }
        else if (mainCommand == "FINSERT_AFTER") {
            cout << "Введите значение, после которого вставить: ";
            getline(cin, afterValue);
            cout << "Введите новую строку: ";
            getline(cin, value);
            addAfter(list, afterValue, value);
        }
        else if (mainCommand == "FINSERT_BEFORE") {
            cout << "Введите значение, перед которым вставить: ";
            getline(cin, beforeValue);
            cout << "Введите новую строку: ";
            getline(cin, value);
            addBefore(list, beforeValue, value);
        }
        else if (mainCommand == "FDEL_HEAD") {
            removeFirst(list);
        }
        else if (mainCommand == "FDEL_TAIL") {
            removeLast(list);
        }
        else if (mainCommand == "FDEL_AFTER") {
            cout << "Введите значение, после которого удалить: ";
            getline(cin, afterValue);
            removeAfter(list, afterValue);
        }
        else if (mainCommand == "FDEL_BEFORE") {
            cout << "Введите значение, перед которым удалить: ";
            getline(cin, beforeValue);
            removeBefore(list, beforeValue);
        }
        else if (mainCommand == "FDEL_VALUE") {
            cout << "Введите значение для удаления: ";
            getline(cin, value);
            removeValue(list, value);
        }
        else if (mainCommand == "FSEARCH") {
            cout << "Введите значение для поиска: ";
            getline(cin, value);
            if (findInList(list, value)) {
                cout << "Элемент \"" << value << "\" найден" << endl;
            } else {
                cout << "Элемент \"" << value << "\" не найден" << endl;
            }
        }
        else if (mainCommand == "PRINT") {
            string next1, next2;
            ss >> next1;
            if (toUpper(next1) == "F") {
                if (ss >> next2 && toUpper(next2) == "BACKWARD") {
                    printBackward(list);
                } else {
                    printForward(list);
                }
            }
        }
        else if (mainCommand == "SAVE") {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);
            saveLinkedListToFile(filename, list);
        }
        else if (mainCommand == "LOAD") {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);
            loadLinkedListFromFile(filename, list);
        }
        else if (mainCommand == "BACK") {
            freeList(list);
            cout << "Возврат в главное меню..." << endl;
            return;
        }
        else {
            cout << "Неизвестная команда!" << endl;
        }
    }
}

// Меню для Двусвязного списка
void doublyLinkedListMenu() {
    DoublyLinkedList dlist;
    initDList(dlist);
    string command;
    string value, afterValue, beforeValue;
    
    while (true) {
        cout << "\n=== ДВУСВЯЗНЫЙ СПИСОК ===" << endl;
        cout << "Доступные команды: LPUSH_HEAD, LPUSH_TAIL, LINSERT_AFTER, LINSERT_BEFORE, LDEL_HEAD, LDEL_TAIL, LDEL_AFTER, LDEL_BEFORE, LDEL_VALUE, LSEARCH, PRINT L FORWARD, PRINT L BACKWARD, SAVE, LOAD, BACK" << endl;
        cout << "Введите команду: ";
        getline(cin, command);
        
        if (command.empty()) continue;
        stringstream ss(command);
        string mainCommand;
        ss >> mainCommand;
        mainCommand = toUpper(mainCommand);
        
        if (mainCommand == "LPUSH_HEAD") {
            cout << "Введите строку: ";
            getline(cin, value);
            addToHead(dlist, value);
        }
        else if (mainCommand == "LPUSH_TAIL") {
            cout << "Введите строку: ";
            getline(cin, value);
            addToTail(dlist, value);
        }
        else if (mainCommand == "LINSERT_AFTER") {
            cout << "Введите значение, после которого вставить: ";
            getline(cin, afterValue);
            cout << "Введите новую строку: ";
            getline(cin, value);
            addAfter(dlist, afterValue, value);
        }
        else if (mainCommand == "LINSERT_BEFORE") {
            cout << "Введите значение, перед которым вставить: ";
            getline(cin, beforeValue);
            cout << "Введите новую строку: ";
            getline(cin, value);
            addBefore(dlist, beforeValue, value);
        }
        else if (mainCommand == "LDEL_HEAD") {
            removeFromHead(dlist);
        }
        else if (mainCommand == "LDEL_TAIL") {
            removeFromTail(dlist);
        }
        else if (mainCommand == "LDEL_AFTER") {
            cout << "Введите значение, после которого удалить: ";
            getline(cin, afterValue);
            removeAfter(dlist, afterValue);
        }
        else if (mainCommand == "LDEL_BEFORE") {
            cout << "Введите значение, перед которым удалить: ";
            getline(cin, beforeValue);
            removeBefore(dlist, beforeValue);
        }
        else if (mainCommand == "LDEL_VALUE") {
            cout << "Введите значение для удаления: ";
            getline(cin, value);
            removeByValue(dlist, value);
        }
        else if (mainCommand == "LSEARCH") {
            cout << "Введите значение для поиска: ";
            getline(cin, value);
            if (searchDList(dlist, value)) {
                cout << "Элемент \"" << value << "\" найден" << endl;
            } else {
                cout << "Элемент \"" << value << "\" не найден" << endl;
            }
        }
        else if (mainCommand == "PRINT") {
            string next1, next2;
            ss >> next1;
            if (toUpper(next1) == "L") {
                if (ss >> next2 && toUpper(next2) == "BACKWARD") {
                    printBackward(dlist);
                } else {
                    printForward(dlist);
                }
            }
        }
        else if (mainCommand == "SAVE") {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);
            saveDoublyLinkedListToFile(filename, dlist);
        }
        else if (mainCommand == "LOAD") {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);
            loadDoublyLinkedListFromFile(filename, dlist);
        }
        else if (mainCommand == "BACK") {
            freeDList(dlist);
            cout << "Возврат в главное меню..." << endl;
            return;
        }
        else {
            cout << "Неизвестная команда!" << endl;
        }
    }
}

// Меню для Стека
void stackMenu() {
    Stack stack;
    initStack(stack);
    string command;
    string value;
    
    while (true) {
        cout << "\n=== СТЕК ===" << endl;
        cout << "Доступные команды: SPUSH, SPOP, STOP, SISEMPTY, PRINT S, SAVE, LOAD, BACK" << endl;
        cout << "Введите команду: ";
        getline(cin, command);
        
        if (command.empty()) continue;
        stringstream ss(command);
        string mainCommand;
        ss >> mainCommand;
        mainCommand = toUpper(mainCommand);
        
        if (mainCommand == "SPUSH") {
            cout << "Введите строку: ";
            getline(cin, value);
            pushStack(stack, value);
            cout << "SPUSH выполнено" << endl;
        }
        else if (mainCommand == "SPOP") {
            popStack(stack);
            cout << "SPOP выполнено" << endl;
        }
        else if (mainCommand == "STOP") {
            value = topStack(stack);
            if (!value.empty()) {
                cout << "STOP: " << value << endl;
            } else {
                cout << "Стек пуст!" << endl;
            }
        }
        else if (mainCommand == "SISEMPTY") {
            if (isEmptyStack(stack)) {
                cout << "SISEMPTY: Стек пуст" << endl;
            } else {
                cout << "SISEMPTY: Стек не пуст" << endl;
            }
        }
        else if (mainCommand == "PRINT") {
            string next;
            ss >> next;
            if (toUpper(next) == "S") {
                printStack(stack);
            }
        }
        else if (mainCommand == "SAVE") {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);
            saveStackToFile(filename, stack);
        }
        else if (mainCommand == "LOAD") {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);
            loadStackFromFile(filename, stack);
        }
        else if (mainCommand == "BACK") {
            freeStack(stack);
            cout << "Возврат в главное меню..." << endl;
            return;
        }
        else {
            cout << "Неизвестная команда!" << endl;
        }
    }
}

// Меню для Очереди
void queueMenu() {
    Queue queue;
    initQueue(queue);
    string command;
    string value;
    
    while (true) {
        cout << "\n=== ОЧЕРЕДЬ ===" << endl;
        cout << "Доступные команды: QPUSH, QPOP, QPEEK, QISEMPTY, PRINT Q, SAVE, LOAD, BACK" << endl;
        cout << "Введите команду: ";
        getline(cin, command);
        
        if (command.empty()) continue;
        stringstream ss(command);
        string mainCommand;
        ss >> mainCommand;
        mainCommand = toUpper(mainCommand);
        
        if (mainCommand == "QPUSH") {
            cout << "Введите строку: ";
            getline(cin, value);
            pushQueue(queue, value);
            cout << "QPUSH выполнено" << endl;
        }
        else if (mainCommand == "QPOP") {
            popQueue(queue);
            cout << "QPOP выполнено" << endl;
        }
        else if (mainCommand == "QPEEK") {
            value = peekQueue(queue);
            if (!value.empty()) {
                cout << "QPEEK: " << value << endl;
            } else {
                cout << "Очередь пуста!" << endl;
            }
        }
        else if (mainCommand == "QISEMPTY") {
            if (isEmptyQueue(queue)) {
                cout << "QISEMPTY: Очередь пуста" << endl;
            } else {
                cout << "QISEMPTY: Очередь не пуста" << endl;
            }
        }
        else if (mainCommand == "PRINT") {
            string next;
            ss >> next;
            if (toUpper(next) == "Q") {
                printQueue(queue);
            }
        }
        else if (mainCommand == "SAVE") {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);
            saveQueueToFile(filename, queue);
        }
        else if (mainCommand == "LOAD") {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);
            loadQueueFromFile(filename, queue);
        }
        else if (mainCommand == "BACK") {
            freeQueue(queue);
            cout << "Возврат в главное меню..." << endl;
            return;
        }
        else {
            cout << "Неизвестная команда!" << endl;
        }
    }
}

// Меню для Дерева
void treeMenu() {
    CompleteBinaryTree tree;
    initTree(tree);
    string command;
    int value;
    
    while (true) {
        cout << "\n=== ПОЛНОЕ БИНАРНОЕ ДЕРЕВО ===" << endl;
        cout << "Доступные команды: TINSERT, TSEARCH, TDELETE, VISUALIZE, TSIZE, TCLEAR, IS_COMPLETE, SAVE, LOAD, BACK" << endl;  // ИЗМЕНИТЬ TDELETE на TDELETE_LAST
        cout << "Введите команду: ";
        getline(cin, command);
        
        if (command.empty()) continue;
        stringstream ss(command);
        string mainCommand;
        ss >> mainCommand;
        mainCommand = toUpper(mainCommand);
        
        if (mainCommand == "TINSERT") {
            cout << "Введите число: ";
            if (cin >> value) {
                cin.ignore();
                insertToTree(tree, value);
            } else {
                cout << "Ошибка: введите целое число!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
        else if (mainCommand == "TSEARCH") {
            cout << "Введите число для поиска: ";
            if (cin >> value) {
                cin.ignore();
                if (searchInTree(tree, value)) {
                    cout << "TSEARCH: Элемент " << value << " найден" << endl;
                } else {
                    cout << "TSEARCH: Элемент " << value << " не найден" << endl;
                }
            } else {
                cout << "Ошибка: введите целое число!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
        else if (mainCommand == "TDELETE") {
            cout << "Введите число для удаления: ";
            if (cin >> value) {
                cin.ignore();
                deleteFromTree(tree, value);  // ← ДОБАВИТЬ value
            } else {
                cout << "Ошибка: введите целое число!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
        else if (mainCommand == "VISUALIZE") {
            visualizeTree(tree);
        }
        else if (mainCommand == "TSIZE") {
            cout << "TSIZE: " << tree.size << endl;
        }
        else if (mainCommand == "TCLEAR") {
            clearTree(tree);
        }
        else if (mainCommand == "IS_COMPLETE") {
            isCompleteTree(tree);
        }
        else if (mainCommand == "SAVE") {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);
            saveTreeToFile(filename, tree);
        }
        else if (mainCommand == "LOAD") {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);
            loadTreeFromFile(filename, tree);
        }
        else if (mainCommand == "BACK") {
            freeTree(tree);
            cout << "Возврат в главное меню..." << endl;
            return;
        }
        else {
            cout << "Неизвестная команда!" << endl;
        }
    }
}

int main() {
    string mainCommand;
    
    cout << "=== ГЛАВНОЕ МЕНЮ: СТРУКТУРЫ ДАННЫХ ===" << endl;
    cout << "Доступные режимы: ARRAY, LIST, DLIST, STACK, QUEUE, TREE, EXIT" << endl;
    
    while (true) {
        cout << "Введите команду: ";
        getline(cin, mainCommand);
        
        if (mainCommand.empty()) continue;
        mainCommand = toUpper(mainCommand);
        
        if (mainCommand == "ARRAY") {
            arrayMenu();
        }
        else if (mainCommand == "LIST") {
            linkedListMenu();
        }
        else if (mainCommand == "DLIST") {
            doublyLinkedListMenu();
        }
        else if (mainCommand == "STACK") {
            stackMenu();
        }
        else if (mainCommand == "QUEUE") {
            queueMenu();
        }
        else if (mainCommand == "TREE") {
            treeMenu();
        }
        else if (mainCommand == "EXIT") {
            cout << "Выход из программы..." << endl;
            break;
        }
        else {
            cout << "Неизвестная команда!" << endl;
            cout << "Доступные команды: ARRAY, LIST, DLIST, STACK, QUEUE, TREE, EXIT" << endl;
        }
    }
    
    return 0;
}
