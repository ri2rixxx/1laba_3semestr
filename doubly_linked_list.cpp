#include "doubly_linked_list.h"
#include <iostream>
using namespace std;

void initDList(DoublyLinkedList& list) {
    list.head = nullptr;
    list.tail = nullptr;
}

void freeDList(DoublyLinkedList& list) {
    while (list.head) {
        removeFromHead(list);
    }
}

void addToHead(DoublyLinkedList& list, const string& value) {
    DNode* newNode = new DNode;
    newNode->data = value;
    newNode->next = list.head;
    newNode->prev = nullptr;
    
    if (!list.head) {
        list.head = list.tail = newNode;
    } else {
        list.head->prev = newNode;
        list.head = newNode;
    }
}

void addToTail(DoublyLinkedList& list, const string& value) {
    DNode* newNode = new DNode;
    newNode->data = value;
    newNode->next = nullptr;
    newNode->prev = list.tail;
    
    if (!list.tail) {
        list.head = list.tail = newNode;
    } else {
        list.tail->next = newNode;
        list.tail = newNode;
    }
}

void addAfter(DoublyLinkedList& list, const string& afterValue, const string& newValue) {
    DNode* current = list.head;
    while (current && current->data != afterValue) {
        current = current->next;
    }
    
    if (current) {
        DNode* newNode = new DNode;
        newNode->data = newValue;
        newNode->next = current->next;
        newNode->prev = current;
        
        if (current->next) {
            current->next->prev = newNode;
        }
        current->next = newNode;
        
        if (current == list.tail) {
            list.tail = newNode;
        }
    }
}

void addBefore(DoublyLinkedList& list, const string& beforeValue, const string& newValue) {
    DNode* current = list.head;
    while (current && current->data != beforeValue) {
        current = current->next;
    }
    
    if (current) {
        DNode* newNode = new DNode;
        newNode->data = newValue;
        newNode->next = current;
        newNode->prev = current->prev;
        
        if (current->prev) {
            current->prev->next = newNode;
        } else {
            list.head = newNode;
        }
        current->prev = newNode;
    }
}

void removeFromHead(DoublyLinkedList& list) {
    if (!list.head) return;
    
    DNode* temp = list.head;
    list.head = list.head->next;
    if (list.head) {
        list.head->prev = nullptr;
    } else {
        list.tail = nullptr;
    }
    delete temp;
}

void removeFromTail(DoublyLinkedList& list) {
    if (!list.tail) return;
    
    DNode* temp = list.tail;
    list.tail = list.tail->prev;
    if (list.tail) {
        list.tail->next = nullptr;
    } else {
        list.head = nullptr;
    }
    delete temp;
}

void removeAfter(DoublyLinkedList& list, const string& afterValue) {
    DNode* current = list.head;
    while (current && current->data != afterValue) {
        current = current->next;
    }
    
    if (current && current->next) {
        DNode* toDelete = current->next;
        current->next = toDelete->next;
        if (toDelete->next) {
            toDelete->next->prev = current;
        } else {
            list.tail = current;
        }
        delete toDelete;
    }
}

void removeBefore(DoublyLinkedList& list, const string& beforeValue) {
    DNode* current = list.head;
    while (current && current->data != beforeValue) {
        current = current->next;
    }
    
    if (current && current->prev) {
        DNode* toDelete = current->prev;
        if (toDelete->prev) {
            toDelete->prev->next = current;
        } else {
            list.head = current;
        }
        current->prev = toDelete->prev;
        delete toDelete;
    }
}

void removeByValue(DoublyLinkedList& list, const string& value) {
    DNode* current = list.head;
    while (current && current->data != value) {
        current = current->next;
    }
    
    if (current) {
        if (current->prev) {
            current->prev->next = current->next;
        } else {
            list.head = current->next;
        }
        
        if (current->next) {
            current->next->prev = current->prev;
        } else {
            list.tail = current->prev;
        }
        delete current;
    }
}

bool searchDList(const DoublyLinkedList& list, const string& value) {
    DNode* current = list.head;
    while (current) {
        if (current->data == value) return true;
        current = current->next;
    }
    return false;
}

void printForward(const DoublyLinkedList& list) {
    DNode* current = list.head;
    cout << "Список (прямой порядок): ";
    while (current) {
        cout << "\"" << current->data << "\"";
        if (current->next) cout << " <-> ";
        current = current->next;
    }
    cout << endl;
}

void printBackward(const DoublyLinkedList& list) {
    DNode* current = list.tail;
    cout << "Список (обратный порядок): ";
    while (current) {
        cout << "\"" << current->data << "\"";
        if (current->prev) cout << " <-> ";
        current = current->prev;
    }
    cout << endl;
}

DNode* getDHead(const DoublyLinkedList& list) {
    return list.head;
}

DNode* getDTail(const DoublyLinkedList& list) {
    return list.tail;
}
