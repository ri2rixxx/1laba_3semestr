#ifndef ARRAY_H
#define ARRAY_H

#include <string>
using namespace std;

struct Array {
    string* data;
    int size;
    int capacity;
};

// Прототипы функций
void initArray(Array& arr);
void freeArray(Array& arr);
void resizeArray(Array& arr);
void addToArray(Array& arr, const string& value);
void insertToArray(Array& arr, int index, const string& value);
string getFromArray(const Array& arr, int index);
void removeFromArray(Array& arr, int index);
void changeInArray(Array& arr, int index, const string& value);
int arrayLength(const Array& arr);
void printArray(const Array& arr);

#endif
