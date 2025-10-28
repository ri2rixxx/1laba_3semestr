#include "queue.h"
#include <iostream>
using namespace std;

void initQueue(Queue& queue) {
    queue.capacity = 10;
    queue.data = new string[queue.capacity];
    queue.front = 0;
    queue.rear = 0;
    queue.size = 0;
}

void freeQueue(Queue& queue) {
    delete[] queue.data;
    queue.data = nullptr;
    queue.front = 0;
    queue.rear = 0;
    queue.size = 0;
    queue.capacity = 0;
}

void resizeQueue(Queue& queue) {
    queue.capacity *= 2;
    string* newData = new string[queue.capacity];
    for (int i = 0; i < queue.size; i++) {
        newData[i] = queue.data[(queue.front + i) % (queue.capacity / 2)];
    }
    delete[] queue.data;
    queue.data = newData;
    queue.front = 0;
    queue.rear = queue.size;
}

void pushQueue(Queue& queue, const string& value) {
    if (queue.size == queue.capacity) {
        resizeQueue(queue);
    }
    queue.data[queue.rear] = value;
    queue.rear = (queue.rear + 1) % queue.capacity;
    queue.size++;
}

void popQueue(Queue& queue) {
    if (queue.size > 0) {
        queue.front = (queue.front + 1) % queue.capacity;
        queue.size--;
    }
}

string peekQueue(const Queue& queue) {
    if (queue.size > 0) {
        return queue.data[queue.front];
    }
    return "";
}

bool isEmptyQueue(const Queue& queue) {
    return queue.size == 0;
}

void printQueue(const Queue& queue) {
    cout << "Очередь: ";
    for (int i = 0; i < queue.size; i++) {
        int index = (queue.front + i) % queue.capacity;
        cout << "\"" << queue.data[index] << "\" ";
    }
    cout << endl;
}
