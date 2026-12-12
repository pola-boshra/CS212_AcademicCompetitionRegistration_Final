#pragma once
#include <iostream>
#include <string>
using namespace std;

int queueArr[5];
int qFront = -1, qRear = -1;
int qn = 5;

bool isQueueEmpty() {
    return qFront == -1;
}

bool isQueueFull() {
    return (qRear + 1) % qn == qFront;
}

int queueSize() {
    if (isQueueEmpty())
        return 0;
    if (qRear >= qFront)
        return qRear - qFront + 1;
    return qn - qFront + qRear + 1;
}

void enqueue(int val) {
    if (isQueueFull()) {
        cout << "Queue is Full" << endl;
        return;
    }
    if (qFront == -1)
        qFront = 0;
    qRear = (qRear + 1) % qn;
    queueArr[qRear] = val;
}

int dequeue() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty" << endl;
        return -1;
    }
    int val = queueArr[qFront];
    if (qFront == qRear) {
        qFront = -1;
        qRear = -1;
    }
    else {
        qFront = (qFront + 1) % qn;
    }
    return val;
}

int queueFront() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty" << endl;
        return -1;
    }
    return queueArr[qFront];
}

bool inQueue(int id) {
    if (isQueueEmpty())
        return false;
    int i = qFront;
    while (true) {
        if (queueArr[i] == id)
            return true;
        if (i == qRear)
            break;
        i = (i + 1) % qn;
    }
    return false;
}

void displayQueue() {
    if (isQueueEmpty()) {
        cout << "No teams waiting for verification" << endl;
        return;
    }
    cout << "Front -> ";
    int i = qFront;
    while (true) {
        cout << queueArr[i] << " ";
        if (i == qRear)
            break;
        i = (i + 1) % qn;
    }
    cout << "<- Rear" << endl;
    cout << "Waiting: " << queueSize() << " of " << qn << endl;
}
