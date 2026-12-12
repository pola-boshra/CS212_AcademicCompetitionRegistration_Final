#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Cancel {
    int teamId = 0;
    string category;
};

Cancel stackArr[10];
int top = -1;
int sn = 10;

bool isStackEmpty() {
    return top == -1;
}

bool isStackFull() {
    return top == sn - 1;
}

int stackSize() {
    return top + 1;
}

void push(Cancel c) {
    if (isStackFull()) {
        cout << "Stack Overflow" << endl;
        return;
    }
    top++;
    stackArr[top] = c;
}

Cancel pop() {
    Cancel c;
    if (isStackEmpty()) {
        cout << "Stack Underflow" << endl;
        return c;
    }
    c = stackArr[top];
    top--;
    return c;
}

Cancel peekStack() {
    Cancel c;
    if (isStackEmpty()) {
        cout << "Stack is Empty" << endl;
        return c;
    }
    return stackArr[top];
}

void removeOldest() {
    for (int i = 0; i < top; i++)
        stackArr[i] = stackArr[i + 1];
    top--;
    cout << "History is full, the oldest cancellation is removed" << endl;
}

void displayStack() {
    if (isStackEmpty()) {
        cout << "No cancellations" << endl;
        return;
    }
    for (int i = top; i >= 0; i--)
        cout << "  Team " << stackArr[i].teamId << " cancelled from " << stackArr[i].category << endl;
    cout << "Cancellations: " << stackSize() << " of " << sn << endl;
}
