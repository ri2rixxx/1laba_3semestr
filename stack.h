#ifndef STACK_H
#define STACK_H

#include <string>
using namespace std;

struct Stack {
    string* data;
    int size;
    int capacity;
};

// Прототипы функций
void initStack(Stack& stack);
void freeStack(Stack& stack);
void resizeStack(Stack& stack);
void pushStack(Stack& stack, const string& value);
void popStack(Stack& stack);
string topStack(const Stack& stack);
bool isEmptyStack(const Stack& stack);
void printStack(const Stack& stack);

#endif
