#include "stack.h"
#include <iostream>
using namespace std;

void initStack(Stack& stack) {
    stack.capacity = 10;
    stack.size = 0;
    stack.data = new string[stack.capacity];
}

void freeStack(Stack& stack) {
    delete[] stack.data;
    stack.data = nullptr;
    stack.size = 0;
    stack.capacity = 0;
}

void resizeStack(Stack& stack) {
    stack.capacity *= 2;
    string* newData = new string[stack.capacity];
    for (int i = 0; i < stack.size; i++) {
        newData[i] = stack.data[i];
    }
    delete[] stack.data;
    stack.data = newData;
}

void pushStack(Stack& stack, const string& value) {
    if (stack.size == stack.capacity) {
        resizeStack(stack);
    }
    stack.data[stack.size] = value;
    stack.size++;
}

void popStack(Stack& stack) {
    if (stack.size > 0) {
        stack.size--;
    }
}

string topStack(const Stack& stack) {
    if (stack.size > 0) {
        return stack.data[stack.size - 1];
    }
    return "";
}

bool isEmptyStack(const Stack& stack) {
    return stack.size == 0;
}

void printStack(const Stack& stack) {
    cout << "Стек: ";
    for (int i = stack.size - 1; i >= 0; i--) {
        cout << "\"" << stack.data[i] << "\" ";
    }
    cout << endl;
}
