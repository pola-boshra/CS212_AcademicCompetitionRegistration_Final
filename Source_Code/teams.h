#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Team {
    int id = 0;
    int count = 0;
    string members[5];
    Team* left = nullptr;
    Team* right = nullptr;
};

Team* root = nullptr;
int teamCount = 0;

Team* createTeam(int id, int count, string names[]) {
    Team* newTeam = new Team;
    newTeam->id = id;
    newTeam->count = count;
    for (int i = 0; i < count; i++)
        newTeam->members[i] = names[i];
    newTeam->left = nullptr;
    newTeam->right = nullptr;
    return newTeam;
}

Team* insertTeam(Team* r, int id, int count, string names[]) {
    if (r == nullptr)
        return createTeam(id, count, names);
    if (id < r->id)
        r->left = insertTeam(r->left, id, count, names);
    else if (id > r->id)
        r->right = insertTeam(r->right, id, count, names);
    return r;
}

Team* searchTeam(Team* r, int id) {
    if (r == nullptr || r->id == id)
        return r;
    if (id < r->id)
        return searchTeam(r->left, id);
    return searchTeam(r->right, id);
}

Team* findMin(Team* r) {
    while (r->left != nullptr)
        r = r->left;
    return r;
}

Team* deleteTeam(Team* r, int id) {
    if (r == nullptr)
        return r;
    if (id < r->id)
        r->left = deleteTeam(r->left, id);
    else if (id > r->id)
        r->right = deleteTeam(r->right, id);
    else {
        if (r->left == nullptr) {
            Team* temp = r->right;
            delete r;
            return temp;
        }
        if (r->right == nullptr) {
            Team* temp = r->left;
            delete r;
            return temp;
        }
        Team* temp = findMin(r->right);
        r->id = temp->id;
        r->count = temp->count;
        for (int i = 0; i < temp->count; i++)
            r->members[i] = temp->members[i];
        r->right = deleteTeam(r->right, temp->id);
    }
    return r;
}

void printTeam(Team* t) {
    cout << "  Team: " << t->id << "  Members (" << t->count << "): ";
    for (int i = 0; i < t->count; i++) {
        cout << t->members[i];
        if (i < t->count - 1)
            cout << ", ";
    }
    cout << endl;
}

void inorder(Team* r) {
    if (r == nullptr)
        return;
    inorder(r->left);
    printTeam(r);
    inorder(r->right);
}

void preorder(Team* r) {
    if (r == nullptr)
        return;
    printTeam(r);
    preorder(r->left);
    preorder(r->right);
}

void postorder(Team* r) {
    if (r == nullptr)
        return;
    postorder(r->left);
    postorder(r->right);
    printTeam(r);
}

void deleteTree(Team* r) {
    if (r == nullptr)
        return;
    deleteTree(r->left);
    deleteTree(r->right);
    delete r;
}
