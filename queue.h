#ifndef QUEUE_H
#define QUEUE_H

#include <string>
using namespace std;

struct Queue {
    string* data;
    int front;
    int rear;
    int capacity;
    int size;
};

// Прототипы функций
void initQueue(Queue& queue);
void freeQueue(Queue& queue);
void resizeQueue(Queue& queue);
void pushQueue(Queue& queue, const string& value);
void popQueue(Queue& queue);
string peekQueue(const Queue& queue);
bool isEmptyQueue(const Queue& queue);
void printQueue(const Queue& queue);

#endif
