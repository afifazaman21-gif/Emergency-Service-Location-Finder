#ifndef FACILITY_H
#define FACILITY_H

#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
using namespace std;

const int MAX_FACILITIES = 200;

// Converts a string to lowercase so "Hospital" and "hospital" match
inline string toLower(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] + 32;
    }
    return s;
}

// Straight-line distance between two points (in km on our city map)
inline double calcDistance(double x1, double y1, double x2, double y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

// One emergency facility 
class Facility {
public:
    int id;
    string name;
    string type;        // Hospital, Police, Fire, Ambulance
    string phone;
    double x, y;        // location on the city map (km)
    int node;           // which map landmark (graph node) it belongs to
    bool available;     // Open / Closed
    double distance;    // distance from the user (filled during a search)

    Facility() {
        id = 0; name = ""; type = ""; phone = "";
        x = 0; y = 0; node = 0; available = true; distance = 0;
    }

    Facility(int i, string n, string t, string p, double px, double py, int nd) {
        id = i; name = n; type = t; phone = p;
        x = px; y = py; node = nd; available = true; distance = 0;
    }

    void display(bool showDistance = true) const {
        cout << left << setw(5) << id << setw(28) << name
             << setw(11) << type << setw(14) << phone;
        if (showDistance)
            cout << right << setw(7) << fixed << setprecision(2) << distance << " km  ";
        cout << left << (available ? "Open" : "Closed") << endl;
    }

    static void printHeader(bool showDistance = true) {
        cout << left << setw(5) << "ID" << setw(28) << "Name"
             << setw(11) << "Type" << setw(14) << "Phone";
        if (showDistance) cout << right << setw(7) << "Dist" << "     ";
        cout << left << "Status" << endl;
        cout << string(showDistance ? 80 : 65, '-') << endl;
    }
};

// One emergency call/request 
class EmergencyRequest {
public:
    int id;
    string callerName;
    string type;        // which service is needed
    string location;    // landmark name where the caller is
    int node;           // landmark number

    EmergencyRequest() { id = 0; callerName = ""; type = ""; location = ""; node = 0; }

    void display() const {
        cout << "Request #" << id << " | Caller: " << callerName
             << " | Needs: " << type << " | Location: " << location << endl;
    }
};

#endif
