#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <string>
using namespace std;

struct DNode {
    string data;
    DNode* next;
    DNode* prev;
};

struct DoublyLinkedList {
    DNode* head;
    DNode* tail;
};

// Прототипы функций
void initDList(DoublyLinkedList& list);
void freeDList(DoublyLinkedList& list);
void addToHead(DoublyLinkedList& list, const string& value);
void addToTail(DoublyLinkedList& list, const string& value);
void addAfter(DoublyLinkedList& list, const string& afterValue, const string& newValue);
void addBefore(DoublyLinkedList& list, const string& beforeValue, const string& newValue);
void removeFromHead(DoublyLinkedList& list);
void removeFromTail(DoublyLinkedList& list);
void removeAfter(DoublyLinkedList& list, const string& afterValue);
void removeBefore(DoublyLinkedList& list, const string& beforeValue);
void removeByValue(DoublyLinkedList& list, const string& value);
bool searchDList(const DoublyLinkedList& list, const string& value);
void printForward(const DoublyLinkedList& list);
void printBackward(const DoublyLinkedList& list);
DNode* getDHead(const DoublyLinkedList& list);
DNode* getDTail(const DoublyLinkedList& list);

#endif
