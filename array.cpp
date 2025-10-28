#include "array.h"
#include <iostream>
using namespace std;

void initArray(Array& arr) {
    arr.capacity = 10;
    arr.size = 0;
    arr.data = new string[arr.capacity];
}

void freeArray(Array& arr) {
    delete[] arr.data;
    arr.data = nullptr;
    arr.size = 0;
    arr.capacity = 0;
}

void resizeArray(Array& arr) {
    arr.capacity *= 2;
    string* newData = new string[arr.capacity];
    for (int i = 0; i < arr.size; i++) {
        newData[i] = arr.data[i];
    }
    delete[] arr.data;
    arr.data = newData;
}

void addToArray(Array& arr, const string& value) {
    if (arr.size == arr.capacity) {
        resizeArray(arr);
    }
    arr.data[arr.size] = value;
    arr.size++;
}

void insertToArray(Array& arr, int index, const string& value) {
    if (index < 0 || index > arr.size) return;
    
    if (arr.size == arr.capacity) {
        resizeArray(arr);
    }
    
    for (int i = arr.size; i > index; i--) {
        arr.data[i] = arr.data[i-1];
    }
    arr.data[index] = value;
    arr.size++;
}

string getFromArray(const Array& arr, int index) {
    if (index < 0 || index >= arr.size) return "";
    return arr.data[index];
}

void removeFromArray(Array& arr, int index) {
    if (index < 0 || index >= arr.size) return;
    
    for (int i = index; i < arr.size - 1; i++) {
        arr.data[i] = arr.data[i+1];
    }
    arr.size--;
}

void changeInArray(Array& arr, int index, const string& value) {
    if (index < 0 || index >= arr.size) return;
    arr.data[index] = value;
}

int arrayLength(const Array& arr) {
    return arr.size;
}

void printArray(const Array& arr) {
    for (int i = 0; i < arr.size; i++) {
        cout << "\"" << arr.data[i] << "\" ";
    }
    cout << endl;
}
