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


// 3) QUEUE using a LINKED LIST  
// Use in project: dispatcher's pending emergency requests (first come, first served)
class QNode {
public:
    EmergencyRequest data;
    QNode* next;
    QNode(const EmergencyRequest& r) { data = r; next = NULL; }
};

class LinkedQueue {
private:
    QNode* front;
    QNode* rear;
    int size;
public:
    LinkedQueue() { front = rear = NULL; size = 0; }
    ~LinkedQueue() { while (front != NULL) { QNode* t = front; front = front->next; delete t; } }

    bool isEmpty() const { return front == NULL; }
    int getSize() const { return size; }

    void enqueue(const EmergencyRequest& r) {    // add at the rear, O(1)
        QNode* n = new QNode(r);
        if (rear == NULL) front = rear = n;
        else { rear->next = n; rear = n; }
        size++;
    }
    bool dequeue(EmergencyRequest& out) {        // remove from the front, O(1)
        if (front == NULL) return false;
        QNode* t = front;
        out = t->data;
        front = front->next;
        if (front == NULL) rear = NULL;
        delete t;
        size--;
        return true;
    }
    void display() const {
        if (front == NULL) { cout << "(no pending requests)\n"; return; }
        int i = 1;
        for (QNode* c = front; c != NULL; c = c->next) {
            cout << i++ << ". ";
            c->data.display();
        }
    }
};
//4) QUEUE using an ARRAY (circular)  
// Use in project: the "Recent Notifications" board (keeps only the last 5)
const int QUEUE_SIZE = 5;

class ArrayQueue {
private:
    string items[QUEUE_SIZE];
    int front;                     // index of the oldest item
    int count;                     // how many items are stored
public:
    ArrayQueue() { front = 0; count = 0; }
    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == QUEUE_SIZE; }

    bool dequeue(string& out) {
        if (isEmpty()) return false;
        out = items[front];
        front = (front + 1) % QUEUE_SIZE;        // wrap around (circular)
        count--;
        return true;
    }
    void enqueue(const string& s) {
        if (isFull()) { string dropped; dequeue(dropped); }   // drop the oldest
        int rear = (front + count) % QUEUE_SIZE;
        items[rear] = s;
        count++;
    }
    void display() const {
        if (isEmpty()) { cout << "(no notifications)\n"; return; }
        for (int i = 0; i < count; i++)
            cout << i + 1 << ". " << items[(front + i) % QUEUE_SIZE] << endl;
    }
};

#endif
