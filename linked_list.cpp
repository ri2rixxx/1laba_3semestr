#include "linked_list.h"
#include <iostream>
#include <stack>
using namespace std;

void initList(LinkedList& list) {
    list.head = nullptr;
}

void freeList(LinkedList& list) {
    while (list.head) {
        removeFirst(list);
    }
}

void addFirst(LinkedList& list, const string& val) {
    Node* newNode = new Node;
    newNode->data = val;
    newNode->next = list.head;
    list.head = newNode;
    cout << "Элемент \"" << val << "\" добавлен в начало списка" << endl;
}

void addLast(LinkedList& list, const string& val) {
    Node* newNode = new Node;
    newNode->data = val;
    newNode->next = nullptr;
    
    if (!list.head) {
        list.head = newNode;
        cout << "Элемент \"" << val << "\" добавлен в конец списка" << endl;
        return;
    }
    
    Node* temp = list.head;
    while (temp->next) {
        temp = temp->next;
    }
    temp->next = newNode;
    cout << "Элемент \"" << val << "\" добавлен в конец списка" << endl;
}

void addAfter(LinkedList& list, const string& afterValue, const string& newValue) {
    if (!list.head) {
        cout << "Список пуст! Невозможно добавить после элемента." << endl;
        return;
    }
    
    Node* current = list.head;
    while (current && current->data != afterValue) {
        current = current->next;
    }
    
    if (current) {
        Node* newNode = new Node;
        newNode->data = newValue;
        newNode->next = current->next;
        current->next = newNode;
        cout << "Элемент \"" << newValue << "\" добавлен после \"" << afterValue << "\"" << endl;
    } else {
        cout << "Элемент \"" << afterValue << "\" не найден в списке!" << endl;
    }
}

void addBefore(LinkedList& list, const string& beforeValue, const string& newValue) {
    if (!list.head) {
        cout << "Список пуст! Невозможно добавить перед элементом." << endl;
        return;
    }
    
    if (list.head->data == beforeValue) {
        addFirst(list, newValue);
        return;
    }
    
    Node* current = list.head;
    while (current->next && current->next->data != beforeValue) {
        current = current->next;
    }
    
    if (current->next) {
        Node* newNode = new Node;
        newNode->data = newValue;
        newNode->next = current->next;
        current->next = newNode;
        cout << "Элемент \"" << newValue << "\" добавлен перед \"" << beforeValue << "\"" << endl;
    } else {
        cout << "Элемент \"" << beforeValue << "\" не найден в списке!" << endl;
    }
}

void removeFirst(LinkedList& list) {
    if (!list.head) {
        cout << "Список пуст! Невозможно удалить из начала." << endl;
        return;
    }
    
    Node* temp = list.head;
    list.head = list.head->next;
    cout << "Элемент \"" << temp->data << "\" удален из начала списка" << endl;
    delete temp;
}

void removeLast(LinkedList& list) {
    if (!list.head) {
        cout << "Список пуст! Невозможно удалить из конца." << endl;
        return;
    }
    
    if (!list.head->next) {
        cout << "Элемент \"" << list.head->data << "\" удален из конца списка" << endl;
        delete list.head;
        list.head = nullptr;
        return;
    }
    
    Node* temp = list.head;
    while (temp->next->next) {
        temp = temp->next;
    }
    
    cout << "Элемент \"" << temp->next->data << "\" удален из конца списка" << endl;
    delete temp->next;
    temp->next = nullptr;
}

void removeAfter(LinkedList& list, const string& afterValue) {
    if (!list.head) {
        cout << "Список пуст! Невозможно удалить после элемента." << endl;
        return;
    }
    
    Node* current = list.head;
    while (current && current->data != afterValue) {
        current = current->next;
    }
    
    if (current && current->next) {
        Node* toDelete = current->next;
        current->next = current->next->next;
        cout << "Элемент \"" << toDelete->data << "\" удален после \"" << afterValue << "\"" << endl;
        delete toDelete;
    } else if (current && !current->next) {
        cout << "После элемента \"" << afterValue << "\" нет элементов для удаления!" << endl;
    } else {
        cout << "Элемент \"" << afterValue << "\" не найден в списке!" << endl;
    }
}

void removeBefore(LinkedList& list, const string& beforeValue) {
    if (!list.head || !list.head->next) {
        cout << "Список слишком короткий! Невозможно удалить перед элементом." << endl;
        return;
    }
    
    if (list.head->next->data == beforeValue) {
        removeFirst(list);
        return;
    }
    
    Node* current = list.head;
    while (current->next && current->next->next && current->next->next->data != beforeValue) {
        current = current->next;
    }
    
    if (current->next && current->next->next && current->next->next->data == beforeValue) {
        Node* toDelete = current->next;
        current->next = current->next->next;
        cout << "Элемент \"" << toDelete->data << "\" удален перед \"" << beforeValue << "\"" << endl;
        delete toDelete;
    } else {
        cout << "Элемент \"" << beforeValue << "\" не найден или нет элемента перед ним!" << endl;
    }
}

void removeValue(LinkedList& list, const string& val) {
    if (!list.head) {
        cout << "Список пуст! Невозможно удалить элемент." << endl;
        return;
    }
    
    if (list.head->data == val) {
        removeFirst(list);
        return;
    }
    
    Node* temp = list.head;
    while (temp->next && temp->next->data != val) {
        temp = temp->next;
    }
    
    if (temp->next) {
        Node* toDelete = temp->next;
        temp->next = temp->next->next;
        cout << "Элемент \"" << toDelete->data << "\" удален из списка" << endl;
        delete toDelete;
    } else {
        cout << "Элемент \"" << val << "\" не найден в списке!" << endl;
    }
}

bool findInList(const LinkedList& list, const string& val) {
    Node* temp = list.head;
    while (temp) {
        if (temp->data == val) return true;
        temp = temp->next;
    }
    return false;
}

void printForward(const LinkedList& list) {
    Node* temp = list.head;
    if (!temp) {
        cout << "Список пуст!" << endl;
        return;
    }
    
    cout << "Список (прямой порядок): ";
    while (temp) {
        cout << "\"" << temp->data << "\"";
        if (temp->next) cout << " -> ";
        temp = temp->next;
    }
    cout << " -> null" << endl;
}

void printBackward(const LinkedList& list) {
    if (!list.head) {
        cout << "Список пуст!" << endl;
        return;
    }
    
    stack<string> st;
    Node* temp = list.head;
    while (temp) {
        st.push(temp->data);
        temp = temp->next;
    }
    
    cout << "Список (обратный порядок): ";
    while (!st.empty()) {
        cout << "\"" << st.top() << "\"";
        st.pop();
        if (!st.empty()) cout << " <- ";
    }
    cout << " <- null" << endl;
}

Node* getHead(const LinkedList& list) {
    return list.head;
}
