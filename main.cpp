//(menus that connect everything)
#include <iostream>
#include <string>
#include <cstdlib>
#include "Facility.h"
#include "FacilityArray.h"
#include "LinkedLists.h"
#include "HashTable.h"
#include "FileHandler.h"
#include "StackQueue.h"
#include "Recursion.h"
#include "Tree.h"
#include "Graph.h"
using namespace std;

const string DATA_FILE = "facilities.txt";
const string ADMIN_PASSWORD = "admin123";

//all the data structures
FacilityArray facilities; // Array: master list of facilities
FacilityBST bst; // Tree: alphabetical index
HashTable hashTable; // Hash map: fast lookup by name
CityGraph city; // Graph: road map
CircularLinkedList ambulanceRing; // Circular list: round-robin ambulances
LinkedStack undoStack; // Stack (list) : undo delete
LinkedQueue requestQueue;// Queue (list): pending emergency calls
ArrayStack searchHistory; // Stack (array): citizen search history
ArrayQueue notifications; // Queue (array): recent notifications
SinglyLinkedList savedContacts; // Singly list: saved contacts
DoublyLinkedList browser;// Doubly list: next/previous results

int userNode = 0;                  // where the citizen currently is
int nextRequestId = 1;

//small input helpers
string readLine(const string& prompt) {
    string line;
    cout << prompt;
    if (!getline(cin, line)) { cout << endl; exit(0); }
    return line;
}
int readInt(const string& prompt) { return atoi(readLine(prompt).c_str()); }
double readDouble(const string& prompt) { return atof(readLine(prompt).c_str()); }

string cleanText(string s) {       // | our file separator remove it
    for (int i = 0; i < (int)s.length(); i++) if (s[i] == '|') s[i] = ' ';
    return s;
}

//setup
void buildCityMap() {
    city.clear();
    city.addLocation("GIK Institute", 0, 0);        // 0
    city.addLocation("Topi Bazar", 2, 1.5);         // 1
    city.addLocation("Ghazi Road Junction", 5, 3);  // 2
    city.addLocation("Swabi City", 14, 6);          // 3
    city.addLocation("Tarbela Chowk", 8, -5);       // 4
    city.addLocation("Gadoon Amazai", -6, 4);       // 5
    city.addLocation("Mardan Road Chowk", 10, 10);  // 6
    city.addRoad(0, 1, 3.0);
    city.addRoad(1, 2, 4.0);
    city.addRoad(2, 3, 10.5);
    city.addRoad(1, 5, 9.0);
    city.addRoad(2, 4, 7.5);
    city.addRoad(3, 6, 6.0);
    city.addRoad(2, 6, 9.0);
    city.addRoad(0, 5, 8.0);
}

void addSample(int id, const string& name, const string& type, const string& phone, int node) {
    facilities.add(Facility(id, name, type, phone, city.getX(node), city.getY(node), node));
}

//sample data
void loadSampleData() {
    facilities.clear();
    addSample(101, "GIKI Medical Centre", "Hospital", "0938-000101", 0);
    addSample(102, "Topi Civil Hospital", "Hospital", "0938-000102", 1);
    addSample(103, "Swabi DHQ Hospital", "Hospital", "0938-000103", 3);
    addSample(104, "Gadoon Health Unit", "Hospital", "0938-000104", 5);
    addSample(105, "Topi Police Station", "Police", "15", 1);
    addSample(106, "Swabi City Police Station", "Police", "15", 3);
    addSample(107, "Gadoon Police Post", "Police", "15", 5);
    addSample(108, "Rescue 1122 Topi", "Ambulance", "1122", 1);
    addSample(109, "Rescue 1122 Swabi", "Ambulance", "1122", 3);
    addSample(110, "Edhi Ambulance Ghazi", "Ambulance", "115", 2);
    addSample(111, "Fire Station Swabi", "Fire", "16", 3);
    addSample(112, "Tarbela Fire Rescue", "Fire", "16", 4);
}

//rebuild the tree, hash table and ambulance ring from the master array
void rebuildIndexes() {
    bst.clear();
    hashTable.clear();
    ambulanceRing.clear();
    for (int i = 0; i < facilities.getCount(); i++) {
        const Facility& f = facilities.get(i);
        bst.insert(f);
        hashTable.insert(f);
        if (f.type == "Ambulance") ambulanceRing.insert(f);
    }
}

void saveAll() {
    saveFacilities(facilities, DATA_FILE);
    rebuildIndexes();
}