#pragma once
#include <iostream>
#include <string>
#include "registrations.h"
using namespace std;

Reg* arr[100];
int arrSize = 0;

void copyList() {
    arrSize = 0;
    Reg* temp = head;
    while (temp != nullptr && arrSize < 100) {
        arr[arrSize] = temp;
        arrSize++;
        temp = temp->next;
    }
}

void bubbleSort() {
    for (int i = 0; i < arrSize - 1; i++) {
        for (int j = 0; j < arrSize - i - 1; j++) {
            if (arr[j]->category > arr[j + 1]->category) {
                Reg* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int binarySearch(string category) {
    int low = 0, high = arrSize - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid]->category == category)
            return mid;
        else if (arr[mid]->category < category)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

void displaySorted() {
    if (head == nullptr) {
        cout << "No registrations" << endl;
        return;
    }
    copyList();
    bubbleSort();
    cout << "Registrations sorted by category:" << endl;
    for (int i = 0; i < arrSize; i++)
        printReg(arr[i]);
}

void searchByCategory(string category) {
    copyList();
    bubbleSort();
    int index = binarySearch(category);
    if (index == -1) {
        cout << "No teams in " << category << endl;
        return;
    }
    while (index > 0 && arr[index - 1]->category == category)
        index--;
    int c = 0;
    while (index < arrSize && arr[index]->category == category) {
        printReg(arr[index]);
        index++;
        c++;
    }
    cout << "Teams in " << category << ": " << c << " of " << catMax << endl;
}
