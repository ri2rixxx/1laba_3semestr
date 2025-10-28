#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <string>
using namespace std;

struct Node {
    string data;
    Node* next;
};

struct LinkedList {
    Node* head;
};

// Прототипы функций
void initList(LinkedList& list);
void freeList(LinkedList& list);
void addFirst(LinkedList& list, const string& val);
void addLast(LinkedList& list, const string& val);
void addAfter(LinkedList& list, const string& afterValue, const string& newValue);
void addBefore(LinkedList& list, const string& beforeValue, const string& newValue);
void removeFirst(LinkedList& list);
void removeLast(LinkedList& list);
void removeAfter(LinkedList& list, const string& afterValue);
void removeBefore(LinkedList& list, const string& beforeValue);
void removeValue(LinkedList& list, const string& val);
bool findInList(const LinkedList& list, const string& val);
void printForward(const LinkedList& list);
void printBackward(const LinkedList& list);
Node* getHead(const LinkedList& list);

#endif
