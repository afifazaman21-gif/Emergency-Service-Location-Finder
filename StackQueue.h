#ifndef STACKQUEUE_H
#define STACKQUEUE_H

#include "Facility.h"

// 1) STACK using an ARRAY  
// Use in project: citizen's search history (last search is on top)
const int STACK_SIZE = 20;

class ArrayStack {
private:
    string items[STACK_SIZE];
    int top;                       // index of the top item (-1 = empty)
public:
    ArrayStack() { top = -1; }
    bool isEmpty() const { return top == -1; }
    bool isFull() const { return top == STACK_SIZE - 1; }

    bool push(const string& s) {   // O(1)
        if (isFull()) return false;            // stack overflow
        items[++top] = s;
        return true;
    }
    bool pop(string& out) {        // O(1)
        if (isEmpty()) return false;           // stack underflow
        out = items[top--];
        return true;
    }
    bool peek(string& out) const {
        if (isEmpty()) return false;
        out = items[top];
        return true;
    }
    void display() const {
        if (isEmpty()) { cout << "(history is empty)\n"; return; }
        for (int i = top; i >= 0; i--)
            cout << (i == top ? "  top -> " : "          ") << items[i] << endl;
    }
};

// 2) STACK using a LINKED LIST  
// Use in project: admin "Undo delete" (last deleted facility comes back first)
class StackNode {
public:
    Facility data;
    StackNode* next;
    StackNode(const Facility& f) { data = f; next = NULL; }
};

class LinkedStack {
private:
    StackNode* top;
    int size;
public:
    LinkedStack() { top = NULL; size = 0; }
    ~LinkedStack() { while (top != NULL) { StackNode* t = top; top = top->next; delete t; } }

    bool isEmpty() const { return top == NULL; }
    int getSize() const { return size; }

    void push(const Facility& f) {               // insert at the front
        StackNode* n = new StackNode(f);
        n->next = top;
        top = n;
        size++;
    }
    bool pop(Facility& out) {                    // remove from the front
        if (top == NULL) return false;
        StackNode* t = top;
        out = t->data;
        top = top->next;
        delete t;
        size--;
        return true;
    }
};
