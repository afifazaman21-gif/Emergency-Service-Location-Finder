// Concepts: Hash Map (separate chaining), Linked Lists inside buckets
// Use in project: instant lookup of a facility by its exact name
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Facility.h"

const int TABLE_SIZE = 13;

class HashNode {
public:
    string key;          // facility name in lowercase
    Facility data;
    HashNode* next;      // next node in the same bucket (collision chain)
    HashNode(const string& k, const Facility& f) { key = k; data = f; next = NULL; }
};

class HashTable {
private:
    HashNode* table[TABLE_SIZE];

    // Hash function: turns a string into a bucket number 0..TABLE_SIZE-1
    int hashFunction(const string& key) const {
        unsigned long h = 0;
        for (int i = 0; i < (int)key.length(); i++) h = h * 31 + key[i];
        return (int)(h % TABLE_SIZE);
    }

public:
    HashTable() { for (int i = 0; i < TABLE_SIZE; i++) table[i] = NULL; }
    ~HashTable() { clear(); }

    void insert(const Facility& f) {                 // O(1) average
        string key = toLower(f.name);
        int idx = hashFunction(key);
        HashNode* cur = table[idx];
        while (cur != NULL) {                        // same key? update it
            if (cur->key == key) { cur->data = f; return; }
            cur = cur->next;
        }
        HashNode* n = new HashNode(key, f);          // otherwise add at front of chain
        n->next = table[idx];
        table[idx] = n;
    }

    Facility* search(const string& name) {           // O(1) average
        string key = toLower(name);
        HashNode* cur = table[hashFunction(key)];
        while (cur != NULL) {
            if (cur->key == key) return &(cur->data);
            cur = cur->next;
        }
        return NULL;
    }

    bool remove(const string& name) {
        string key = toLower(name);
        int idx = hashFunction(key);
        HashNode* cur = table[idx];
        HashNode* prev = NULL;
        while (cur != NULL && cur->key != key) { prev = cur; cur = cur->next; }
        if (cur == NULL) return false;
        if (prev == NULL) table[idx] = cur->next;
        else prev->next = cur->next;
        delete cur;
        return true;
    }

    // Shows how many items are in every bucket (good for the viva!)
    void displayStats() const {
        cout << "Bucket | Items | Names\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            int n = 0;
            string names = "";
            for (HashNode* c = table[i]; c != NULL; c = c->next) { n++; names += c->data.name + "; "; }
            cout << setw(6) << i << " | " << setw(5) << n << " | " << names << endl;
        }
    }

    void clear() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            while (table[i] != NULL) { HashNode* t = table[i]; table[i] = t->next; delete t; }
        }
    }
};

#endif
