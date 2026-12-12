#include <iostream>
#include <string>
using namespace std;

#include "teams.h"
#include "registrations.h"
#include "verify.h"
#include "cancels.h"
#include "sortsearch.h"

bool lineIsEmpty() {
    while (cin.peek() == ' ' || cin.peek() == '\t')
        cin.get();
    return cin.peek() == '\n' || cin.eof();
}

int readNumber() {
    int x;
    char ch;
    while (true) {
        cin >> x;
        if (cin.fail() && cin.eof())
            return 0;
        if (!cin.fail() && lineIsEmpty())
            return x;
        cin.clear();
        while (cin.get(ch) && ch != '\n')
            continue;
        cout << "Invalid input, enter a number: ";
    }
}

bool readWord(string& s) {
    char ch;
    if (!(cin >> s))
        return false;
    if (lineIsEmpty())
        return true;
    while (cin.get(ch) && ch != '\n')
        continue;
    cout << "Please enter one word only" << endl;
    return false;
}

string fixName(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (i == 0 && s[i] >= 'a' && s[i] <= 'z')
            s[i] -= 32;
        else if (i > 0 && s[i] >= 'A' && s[i] <= 'Z')
            s[i] += 32;
    }
    return s;
}

bool readMembers(int& count, string names[]) {
    cout << "Enter number of members (1-5): ";
    count = readNumber();
    if (count < 1 || count > 5) {
        cout << "Members must be from 1 to 5" << endl;
        return false;
    }
    for (int i = 0; i < count; i++) {
        cout << "Enter name of member " << i + 1 << ": ";
        if (!readWord(names[i]))
            return false;
        names[i] = fixName(names[i]);
    }
    return true;
}

void addTeam() {
    cout << "Enter team ID: ";
    int id = readNumber();
    if (id <= 0) {
        cout << "ID must be positive" << endl;
        return;
    }
    if (searchTeam(root, id) != nullptr) {
        cout << "This ID already exists" << endl;
        return;
    }
    int count;
    string names[5];
    if (!readMembers(count, names))
        return;
    root = insertTeam(root, id, count, names);
    teamCount++;
    cout << "Team added" << endl;
}

void findTeam() {
    cout << "Enter team ID: ";
    int id = readNumber();
    Team* t = searchTeam(root, id);
    if (t == nullptr) {
        cout << "Team not found" << endl;
        return;
    }
    printTeam(t);
    Reg* r = searchReg(id);
    if (r != nullptr)
        printReg(r);
    else
        cout << "  Not registered in any category" << endl;
}

void updateTeam() {
    cout << "Enter team ID: ";
    int id = readNumber();
    Team* t = searchTeam(root, id);
    if (t == nullptr) {
        cout << "Team not found" << endl;
        return;
    }
    int count;
    string names[5];
    if (!readMembers(count, names))
        return;
    t->count = count;
    for (int i = 0; i < count; i++)
        t->members[i] = names[i];
    cout << "Team updated" << endl;
}

void removeTeam() {
    cout << "Enter team ID: ";
    int id = readNumber();
    if (searchTeam(root, id) == nullptr) {
        cout << "Team not found" << endl;
        return;
    }
    if (searchReg(id) != nullptr) {
        cout << "Team is registered, cancel the registration first" << endl;
        return;
    }
    for (int i = 0; i <= top; i++) {
        if (stackArr[i].teamId == id) {
            cout << "Team has a cancellation in the history, cannot delete" << endl;
            return;
        }
    }
    root = deleteTeam(root, id);
    teamCount--;
    cout << "Team deleted" << endl;
}

void displayTeams() {
    if (root == nullptr) {
        cout << "No teams" << endl;
        return;
    }
    cout << "Inorder:" << endl;
    inorder(root);
    cout << "Preorder:" << endl;
    preorder(root);
    cout << "Postorder:" << endl;
    postorder(root);
    cout << "Total teams: " << teamCount << endl;
}

void registerTeam() {
    if (regCount == maxRegs) {
        cout << "Registration list is full (" << maxRegs << ")" << endl;
        return;
    }
    if (isQueueFull()) {
        cout << "Verification queue is full, verify teams first" << endl;
        return;
    }
    cout << "Enter team ID: ";
    int id = readNumber();
    if (searchTeam(root, id) == nullptr) {
        cout << "Team not found" << endl;
        return;
    }
    if (searchReg(id) != nullptr) {
        cout << "Team is already registered" << endl;
        return;
    }
    string category;
    cout << "Enter category: ";
    if (!readWord(category))
        return;
    category = fixName(category);
    if (countInCategory(category) == catMax) {
        cout << "Category " << category << " is full (" << catMax << " teams)" << endl;
        return;
    }
    insertReg(id, category, false);
    enqueue(id);
    cout << "Team " << id << " registered in " << category << ", waiting for verification" << endl;
}

void cancelRegistration() {
    cout << "Enter team ID: ";
    int id = readNumber();
    Reg* r = searchReg(id);
    if (r == nullptr) {
        cout << "This team is not registered" << endl;
        return;
    }
    if (inQueue(id)) {
        cout << "Team is waiting for verification, cannot cancel" << endl;
        return;
    }
    Cancel c;
    c.teamId = id;
    c.category = r->category;
    if (isStackFull())
        removeOldest();
    push(c);
    deleteReg(id);
    cout << "Registration cancelled" << endl;
}

void findRegistration() {
    cout << "Enter team ID: ";
    int id = readNumber();
    Reg* r = searchReg(id);
    if (r == nullptr)
        cout << "This team is not registered" << endl;
    else
        printReg(r);
}

void teamsInCategory() {
    if (head == nullptr) {
        cout << "No registrations" << endl;
        return;
    }
    string category;
    cout << "Enter category: ";
    if (!readWord(category))
        return;
    searchByCategory(fixName(category));
}

void verifyNext() {
    if (isQueueEmpty()) {
        cout << "No teams waiting for verification" << endl;
        return;
    }
    int id = dequeue();
    Reg* r = searchReg(id);
    if (r != nullptr) {
        r->verified = true;
        cout << "Team " << id << " is verified" << endl;
        printReg(r);
    }
}

void nextTeam() {
    if (isQueueEmpty()) {
        cout << "No teams waiting for verification" << endl;
        return;
    }
    int id = queueFront();
    cout << "Next team to verify:" << endl;
    printTeam(searchTeam(root, id));
    printReg(searchReg(id));
}

void undoCancel() {
    if (isStackEmpty()) {
        cout << "Nothing to undo" << endl;
        return;
    }
    Cancel c = peekStack();
    bool done = false;
    if (searchTeam(root, c.teamId) == nullptr)
        cout << "Cannot undo, team " << c.teamId << " was deleted" << endl;
    else if (searchReg(c.teamId) != nullptr)
        cout << "Cannot undo, team " << c.teamId << " is registered again" << endl;
    else if (regCount == maxRegs)
        cout << "Cannot undo, the registration list is full" << endl;
    else if (countInCategory(c.category) == catMax)
        cout << "Cannot undo, category " << c.category << " is full" << endl;
    else {
        insertReg(c.teamId, c.category, true);
        cout << "Team " << c.teamId << " is back in " << c.category << endl;
        done = true;
    }
    pop();
    if (!done)
        cout << "This cancellation is removed from the history" << endl;
}

void summary() {
    cout << "Teams: " << teamCount << endl;
    cout << "Registrations: " << regCount << endl;
    cout << "Waiting for verification: " << queueSize() << endl;
    cout << "Cancellations in history: " << stackSize() << endl;
    if (!isQueueEmpty())
        cout << "Next team to verify: " << queueFront() << endl;
}

int main() {
    int choice;
    do {
        cout << "\n===== Competition Registration =====\n";
        cout << "Teams         : 1-Add  2-Search  3-Update  4-Delete  5-Display\n";
        cout << "Registrations : 6-Register  7-Cancel  8-Search  9-Display\n";
        cout << "                10-Sort by category  11-Teams in a category\n";
        cout << "Verification  : 12-Verify next  13-Display queue  14-Next team\n";
        cout << "Cancellations : 15-Undo last  16-Display\n";
        cout << "17-Summary  0-Exit\n";
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1: addTeam(); break;
        case 2: findTeam(); break;
        case 3: updateTeam(); break;
        case 4: removeTeam(); break;
        case 5: displayTeams(); break;
        case 6: registerTeam(); break;
        case 7: cancelRegistration(); break;
        case 8: findRegistration(); break;
        case 9: displayRegs(); break;
        case 10: displaySorted(); break;
        case 11: teamsInCategory(); break;
        case 12: verifyNext(); break;
        case 13: displayQueue(); break;
        case 14: nextTeam(); break;
        case 15: undoCancel(); break;
        case 16: displayStack(); break;
        case 17: summary(); break;
        case 0:
            deleteTree(root);
            root = nullptr;
            deleteRegs();
            cout << "Goodbye" << endl;
            break;
        default: cout << "Invalid Choice" << endl;
        }
    } while (choice != 0);

    return 0;
}
