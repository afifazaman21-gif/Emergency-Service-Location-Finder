
// LinkedLists.h  
// Concepts: Singly, Doubly and Circular Linked Lists, Nodes, Classes

#ifndef LINKEDLISTS_H
#define LINKEDLISTS_H

#include "Facility.h"

// ===================== 1) SINGLY LINKED LIST =====================
// Use in project: the citizen's "Saved Emergency Contacts"
class SNode {
public:
    Facility data;
    SNode* next;
    SNode(const Facility& f) { data = f; next = NULL; }
};

class SinglyLinkedList {
private:
    SNode* head;
    int size;
public:
    SinglyLinkedList() { head = NULL; size = 0; }
    ~SinglyLinkedList() { clear(); }

    void insertAtFront(const Facility& f) {          // O(1)
        SNode* n = new SNode(f);
        n->next = head;
        head = n;
        size++;
    }

    void insertAtEnd(const Facility& f) {            // O(n)
        SNode* n = new SNode(f);
        if (head == NULL) head = n;
        else {
            SNode* cur = head;
            while (cur->next != NULL) cur = cur->next;
            cur->next = n;
        }
        size++;
    }

    bool contains(int id) {
        SNode* cur = head;
        while (cur != NULL) { if (cur->data.id == id) return true; cur = cur->next; }
        return false;
    }

    bool deleteById(int id) {
        SNode* cur = head;
        SNode* prev = NULL;
        while (cur != NULL && cur->data.id != id) { prev = cur; cur = cur->next; }
        if (cur == NULL) return false;               // not found
        if (prev == NULL) head = cur->next;          // deleting the first node
        else prev->next = cur->next;
        delete cur;
        size--;
        return true;
    }

    void display() {
        if (head == NULL) { cout << "(list is empty)\n"; return; }
        Facility::printHeader(false);
        SNode* cur = head;
        while (cur != NULL) { cur->data.display(false); cur = cur->next; }
    }

    int getSize() { return size; }

    void clear() {
        while (head != NULL) { SNode* t = head; head = head->next; delete t; }
        size = 0;
    }
};

// ===================== 2) DOUBLY LINKED LIST =====================
// Use in project: browse search results with Next / Previous
class DNode {
public:
    Facility data;
    DNode* prev;
    DNode* next;
    DNode(const Facility& f) { data = f; prev = NULL; next = NULL; }
};

class DoublyLinkedList {
private:
    DNode* head;
    DNode* tail;
    DNode* current;     // the result the user is looking at right now
    int size;
    int pos;            // position of current (1-based)
public:
    DoublyLinkedList() { head = tail = current = NULL; size = 0; pos = 0; }
    ~DoublyLinkedList() { clear(); }

    void insertAtEnd(const Facility& f) {            // O(1) because we keep a tail
        DNode* n = new DNode(f);
        if (head == NULL) { head = tail = current = n; pos = 1; }
        else { tail->next = n; n->prev = tail; tail = n; }
        size++;
    }

    bool moveNext() {
        if (current == NULL || current->next == NULL) return false;
        current = current->next; pos++;
        return true;
    }

    bool movePrev() {
        if (current == NULL || current->prev == NULL) return false;
        current = current->prev; pos--;
        return true;
    }

    void resetToStart() { current = head; pos = (head == NULL) ? 0 : 1; }

    void showCurrent() {
        if (current == NULL) { cout << "(no results)\n"; return; }
        cout << "\nResult " << pos << " of " << size << ":\n";
        Facility::printHeader(true);
        current->data.display(true);
    }

    void displayForward() {
        DNode* cur = head;
        while (cur != NULL) { cur->data.display(true); cur = cur->next; }
    }

    void displayBackward() {
        DNode* cur = tail;
        while (cur != NULL) { cur->data.display(true); cur = cur->prev; }
    }

    int getSize() { return size; }

    void clear() {
        while (head != NULL) { DNode* t = head; head = head->next; delete t; }
        head = tail = current = NULL; size = 0; pos = 0;
    }
};

// ===================== 3) CIRCULAR LINKED LIST =====================
// Use in project: round-robin dispatch of ambulances (fair rotation)
class CNode {
public:
    Facility data;
    CNode* next;
    CNode(const Facility& f) { data = f; next = NULL; }
};

class CircularLinkedList {
private:
    CNode* first;       // first node of the ring
    CNode* last;        // last node; last->next points back to first (circular!)
    CNode* turn;        // whose turn it is to be dispatched
    int size;
public:
    CircularLinkedList() { first = NULL; last = NULL; turn = NULL; size = 0; }
    ~CircularLinkedList() { clear(); }

    void insert(const Facility& f) {
        CNode* n = new CNode(f);
        if (first == NULL) { first = last = turn = n; n->next = n; }
        else { last->next = n; n->next = first; last = n; }
        size++;
    }

    // Gives the next AVAILABLE ambulance and moves the turn forward
    bool dispatchNext(Facility& out) {
        if (first == NULL) return false;
        CNode* start = turn;
        do {
            if (turn->data.available) {
                out = turn->data;
                turn = turn->next;       // next call goes to the next ambulance
                return true;
            }
            turn = turn->next;
        } while (turn != start);
        return false;                    // nobody is available
    }

    void display() {
        if (first == NULL) { cout << "(no ambulances)\n"; return; }
        CNode* cur = first;
        for (int i = 0; i < size; i++) {
            cout << (cur == turn ? "  --> " : "      ");
            cur->data.display(false);
            cur = cur->next;
        }
    }

    int getSize() { return size; }

    void clear() {
        if (first == NULL) return;
        last->next = NULL;               // break the circle first
        while (first != NULL) { CNode* t = first; first = first->next; delete t; }
        last = NULL; turn = NULL; size = 0;
    }
};

#endif
