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

//pick-lists
string chooseType(bool includeAll) {
    cout << "  1. Hospital\n  2. Police\n  3. Fire\n  4. Ambulance\n";
    if (includeAll) cout << "  5. All types\n";
    int c = readInt("Choose type: ");
    if (c == 1) return "Hospital";
    if (c == 2) return "Police";
    if (c == 3) return "Fire";
    if (c == 4) return "Ambulance";
    if (c == 5 && includeAll) return "All";
    cout << "Invalid choice, using Hospital.\n";
    return "Hospital";
}

int chooseLocation() {
    city.printLocations();
    int n = readInt("Choose location number: ");
    if (n < 0 || n >= city.getNumNodes()) { cout << "Invalid, using 0.\n"; return 0; }
    return n;
}

//finds the open facilities of a type, sorted nearest-first, from a given landmark
void nearestOfType(const string& type, int fromNode, FacilityArray& result) {
    facilities.filterByType(type, true, result);
    result.calculateDistances(city.getX(fromNode), city.getY(fromNode));
    result.mergeSortByDistance();
}

//citizen
void citizenFindNearby() {
    string type = chooseType(true);
    FacilityArray result;
    nearestOfType(type, userNode, result);
    if (result.getCount() == 0) { cout << "No open facilities of that type.\n"; return; }

    cout << "\nNearest services from " << city.getName(userNode) << " (merge sort):\n";
    result.displayAll(true);

    browser.clear();                                   // fill the doubly linked list
    for (int i = 0; i < result.getCount(); i++) browser.insertAtEnd(result.get(i));

    string entry = type + " near " + city.getName(userNode);
    if (!searchHistory.push(entry)) cout << "(search history is full)\n";
    writeLog("Search: " + entry);
}

void citizenBrowse() {
    if (browser.getSize() == 0) { cout << "Do a search first (option 2).\n"; return; }
    browser.resetToStart();
    while (true) {
        browser.showCurrent();
        string c = readLine("[n]ext  [p]revious  [b]ack : ");
        if (c == "n") { if (!browser.moveNext()) cout << "That was the last result.\n"; }
        else if (c == "p") { if (!browser.movePrev()) cout << "That was the first result.\n"; }
        else break;
    }
}

void citizenSearchByName() {
    cout << "  1. Exact name (hash table)\n  2. Keyword (linear search)\n"<< "  3. Exact name (binary search on sorted array)\n  4. Exact name (binary search tree)\n";
    int c = readInt("Choose method: ");
    string key = readLine("Enter name/keyword: ");
    if (c == 1) {
        Facility* f = hashTable.search(key);
        if (f == NULL) cout << "Not found.\n";
        else { Facility::printHeader(false); f->display(false); }
    } else if (c == 2) {
        FacilityArray result;
        facilities.searchByKeyword(key, result);
        if (result.getCount() == 0) cout << "No match.\n";
        else result.displayAll(false);
    } else if (c == 3) {
        FacilityArray sorted = facilities;
        sorted.insertionSortByName();
        int idx = binarySearchRecursive(sorted, toLower(key), 0, sorted.getCount() - 1);
        if (idx == -1) cout << "Not found.\n";
        else { Facility::printHeader(false); sorted.get(idx).display(false); }
    } else if (c == 4) {
        Facility* f = bst.search(key);
        if (f == NULL) cout << "Not found.\n";
        else { Facility::printHeader(false); f->display(false); }
    }
}

void citizenRoute() {
    string type = chooseType(false);
    double dist[MAX_NODES];
    int parent[MAX_NODES];
    city.shortestPaths(userNode, dist, parent);        // Dijkstra
    int best = -1;
    for (int i = 0; i < facilities.getCount(); i++) {
        const Facility& f = facilities.get(i);
        if (f.type != type || !f.available || dist[f.node] >= INF_DIST) continue;
        if (best == -1 || dist[f.node] < dist[facilities.get(best).node]) best = i;
    }
    if (best == -1) { cout << "No reachable open facility of that type.\n"; return; }
    const Facility& f = facilities.get(best);
    cout << "\nNearest by ROAD: " << f.name << " (" << f.phone << ")\n";
    cout << "Road distance: " << fixed << setprecision(1) << dist[f.node] << " km\n";
    cout << "Route: ";
    city.printPath(parent, f.node);                    // recursive path printing
    cout << endl;
    writeLog("Route requested to " + f.name);
}

void citizenSavedContacts() {
    cout << "  1. Show saved  2. Save a facility (by ID)  3. Remove (by ID)\n";
    int c = readInt("Choose: ");
    if (c == 1) savedContacts.display();
    else if (c == 2) {
        facilities.displayAll(false);
        int id = readInt("Facility ID to save: ");
        int idx = facilities.linearSearchById(id);
        if (idx == -1) cout << "No such ID.\n";
        else if (savedContacts.contains(id)) cout << "Already saved.\n";
        else { savedContacts.insertAtEnd(facilities.get(idx)); cout << "Saved.\n"; }
    } else if (c == 3) {
        int id = readInt("ID to remove: ");
        cout << (savedContacts.deleteById(id) ? "Removed.\n" : "Not in your list.\n");
    }
}

void citizenHistory() {
    cout << "Search history (newest first):\n";
    searchHistory.display();
    if (!searchHistory.isEmpty() && readLine("Remove the latest entry? (y/n): ") == "y") {
        string removed;
        searchHistory.pop(removed);
        cout << "Removed: " << removed << endl;
    }
}

void citizenMap() {
    cout << "\nRoad map:\n";
    city.displayMap();
    cout << "\nBFS from " << city.getName(userNode) << " (fewest roads first):\n";
    city.bfs(userNode);
    cout << "DFS from " << city.getName(userNode) << " (deepest first):\n";
    city.dfs(userNode);
}

void citizenMenu() {
    while (true) {
        cout << "\n CITIZEN MENU (you are at: " << city.getName(userNode) << ")\n"
             << "1. Set my location\n2. Find nearest facilities\n3. Browse last results (next/previous)\n"
             << "4. Search a facility by name\n5. Road route to nearest facility\n"
             << "6. Saved contacts\n7. My search history\n8. Explore city map (BFS/DFS)\n0. Back\n";
        int c = readInt("Choice: ");
        if (c == 0) return;
        else if (c == 1) userNode = chooseLocation();
        else if (c == 2) citizenFindNearby();
        else if (c == 3) citizenBrowse();
        else if (c == 4) citizenSearchByName();
        else if (c == 5) citizenRoute();
        else if (c == 6) citizenSavedContacts();
        else if (c == 7) citizenHistory();
        else if (c == 8) citizenMap();
    }
}

//dispatcher
void dispatcherReport() {
    EmergencyRequest r;
    r.id = nextRequestId++;
    r.callerName = cleanText(readLine("Caller name: "));
    r.type = chooseType(false);
    r.node = chooseLocation();
    r.location = city.getName(r.node);
    requestQueue.enqueue(r);
    cout << "Request #" << r.id << " added to the queue.\n";
    writeLog("New request #" + to_string(r.id) + " (" + r.type + ") at " + r.location);
}

void dispatcherProcess() {
    EmergencyRequest r;
    if (!requestQueue.dequeue(r)) { cout << "No pending requests.\n"; return; }
    cout << "\nHandling: ";
    r.display();

    Facility chosen;
    bool found = false;
    if (r.type == "Ambulance") {
        found = ambulanceRing.dispatchNext(chosen);    // fair round-robin
        if (found) cout << "(Round-robin dispatch from the ambulance ring)\n";
    } else {
        FacilityArray result;
        nearestOfType(r.type, r.node, result);
        if (result.getCount() > 0) { chosen = result.get(0); found = true; }
    }

    if (!found) {
        cout << "No available unit! Request put back at the end of the queue.\n";
        requestQueue.enqueue(r);
        return;
    }
    cout << "Dispatch: " << chosen.name << " (" << chosen.phone << ")\n";
    string note = "Request #" + to_string(r.id) + " -> " + chosen.name;
    notifications.enqueue(note);
    saveRequest(r, chosen.name);
    writeLog("Dispatched: " + note);
}

void dispatcherMenu() {
    while (true) {
        cout << "\n DISPATCHER MENU \n1. Report new emergency\n2. Handle next request\n"<< "3. View pending requests\n4. Recent notifications\n5. Show ambulance ring\n0. Back\n";
        int c = readInt("Choice: ");
        if (c == 0) return;
        else if (c == 1) dispatcherReport();
        else if (c == 2) dispatcherProcess();
        else if (c == 3) requestQueue.display();
        else if (c == 4) notifications.display();
        else if (c == 5) ambulanceRing.display();
    }
}


//admin
void adminAdd() {
    string name = cleanText(readLine("Facility name: "));
    string type = chooseType(false);
    string phone = cleanText(readLine("Phone: "));
    int node = chooseLocation();
    Facility f(facilities.nextId(), name, type, phone, city.getX(node), city.getY(node), node);
    if (facilities.add(f)) { saveAll(); writeLog("Admin added: " + name); cout << "Added with ID " << f.id << ".\n"; }
    else cout << "Array is full!\n";
}

void adminDelete() {
    facilities.displayAll(false);
    int id = readInt("ID to delete: ");
    Facility removed;
    if (facilities.removeById(id, removed)) {
        undoStack.push(removed);                       // remember it for UNDO
        saveAll();
        writeLog("Admin deleted: " + removed.name);
        cout << "Deleted " << removed.name << " (you can undo).\n";
    } else cout << "No such ID.\n";
}

void adminUndo() {
    Facility f;
    if (undoStack.pop(f)) {
        facilities.add(f);
        saveAll();
        writeLog("Admin restored: " + f.name);
        cout << "Restored " << f.name << ".\n";
    } else cout << "Nothing to undo.\n";
}

void adminToggle() {
    facilities.displayAll(false);
    int id = readInt("ID to open/close: ");
    int idx = facilities.linearSearchById(id);
    if (idx == -1) { cout << "No such ID.\n"; return; }
    facilities.get(idx).available = !facilities.get(idx).available;
    saveAll();
    cout << facilities.get(idx).name << " is now " << (facilities.get(idx).available ? "Open" : "Closed") << ".\n";
    writeLog("Admin toggled: " + facilities.get(idx).name);
}

void adminTreeAndHash() {
    cout << "  1. Inorder (A-Z)  2. Preorder  3. Postorder  4. Tree height/size  5. Hash table buckets\n";
    int c = readInt("Choose: ");
    if (c == 1) bst.inorder();
    else if (c == 2) bst.preorder();
    else if (c == 3) bst.postorder();
    else if (c == 4) cout << "Nodes: " << bst.getCount() << "   Height: " << bst.height() << endl;
    else if (c == 5) hashTable.displayStats();
}

void adminRecursionDemo() {
    int k = readInt("How many facilities will a patrol visit (1-10)? ");
    if (k < 1 || k > 10) { cout << "Out of range.\n"; return; }
    cout << k << "! = " << factorial(k) << " possible visiting orders (recursion).\n";
    double legs[5] = {3.0, 4.0, 10.5, 6.0, 9.0};
    cout << "Total of a sample 5-leg route: " << routeTotalDistance(legs, 5, 0) << " km (recursive sum).\n";
}

void adminSortDemo() {
    FacilityArray copy = facilities;
    copy.calculateDistances(city.getX(userNode), city.getY(userNode));
    cout << "\nBubble sort by distance from " << city.getName(userNode) << ":\n";
    copy.bubbleSortByDistance();
    copy.displayAll(true);
    cout << "Comparisons: " << copy.comparisons << endl;
    copy.insertionSortByName();
    cout << "\nInsertion sort by name  (comparisons: " << copy.comparisons << ")\n";
    copy.displayAll(false);
}

void adminMenu() {
    if (readLine("Admin password: ") != ADMIN_PASSWORD) { cout << "Wrong password.\n"; return; }
    while (true) {
        cout << "\n ADMIN MENU \n1. Add facility\n2. Delete facility\n3. Undo last delete\n"
             << "4. Show all facilities (A-Z)\n5. Open/Close a facility\n6. View activity log\n"
             << "7. Tree traversals / hash table\n8. Recursion demo\n9. Sorting demo (bubble/insertion)\n0. Back\n";
        int c = readInt("Choice: ");
        if (c == 0) return;
        else if (c == 1) adminAdd();
        else if (c == 2) adminDelete();
        else if (c == 3) adminUndo();
        else if (c == 4) { FacilityArray copy = facilities; copy.insertionSortByName(); copy.displayAll(false); }
        else if (c == 5) adminToggle();
        else if (c == 6) showLog();
        else if (c == 7) adminTreeAndHash();
        else if (c == 8) adminRecursionDemo();
        else if (c == 9) adminSortDemo();
    }
}

int main() {
    buildCityMap();
    int loaded = loadFacilities(facilities, DATA_FILE);          // file handling
    if (loaded == 0) { loadSampleData(); saveFacilities(facilities, DATA_FILE); }
    rebuildIndexes();
    writeLog("System started");

    cout << "  EMERGENCY SERVICE LOCATION FINDER\n";
    while (true) {
        cout << "\n MAIN MENU \n1. Citizen\n2. Dispatcher\n3. Admin\n0. Exit\n";
        int c = readInt("Choice: ");
        if (c == 0) { writeLog("System closed"); cout << "Stay safe. Goodbye.\n"; return 0; }
        else if (c == 1) citizenMenu();
        else if (c == 2) dispatcherMenu();
        else if (c == 3) adminMenu();
    }
}