#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Reg {
    int teamId = 0;
    string category;
    bool verified = false;
    Reg* next = nullptr;
};

Reg* head = nullptr;
int regCount = 0;
int maxRegs = 100;
int catMax = 3;

void insertReg(int teamId, string category, bool verified) {
    Reg* newReg = new Reg;
    newReg->teamId = teamId;
    newReg->category = category;
    newReg->verified = verified;
    newReg->next = nullptr;

    if (head == nullptr) {
        head = newReg;
    }
    else {
        Reg* temp = head;
        while (temp->next != nullptr)
            temp = temp->next;
        temp->next = newReg;
    }
    regCount++;
}

Reg* searchReg(int teamId) {
    Reg* temp = head;
    while (temp != nullptr) {
        if (temp->teamId == teamId)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}

int countInCategory(string category) {
    int c = 0;
    Reg* temp = head;
    while (temp != nullptr) {
        if (temp->category == category)
            c++;
        temp = temp->next;
    }
    return c;
}

bool deleteReg(int teamId) {
    if (head == nullptr)
        return false;

    if (head->teamId == teamId) {
        Reg* temp = head;
        head = head->next;
        delete temp;
        regCount--;
        return true;
    }

    Reg* prev = head;
    Reg* curr = head->next;
    while (curr != nullptr) {
        if (curr->teamId == teamId) {
            prev->next = curr->next;
            delete curr;
            regCount--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void printReg(Reg* r) {
    cout << "  Team: " << r->teamId << "  Category: " << r->category << "  Status: ";
    if (r->verified)
        cout << "Verified" << endl;
    else
        cout << "Pending" << endl;
}

void displayRegs() {
    if (head == nullptr) {
        cout << "No registrations" << endl;
        return;
    }
    Reg* temp = head;
    while (temp != nullptr) {
        printReg(temp);
        temp = temp->next;
    }
    cout << "Total registrations: " << regCount << endl;
}

void deleteRegs() {
    while (head != nullptr) {
        Reg* temp = head;
        head = head->next;
        delete temp;
    }
    regCount = 0;
}
