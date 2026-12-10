
// Concepts: File Handling (read, write, append)
// Files used:  facilities.txt (data), log.txt (activity), requests.txt

#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <fstream>
#include <cstdlib>
#include <ctime>
#include "Facility.h"
#include "FacilityArray.h"

// Splits "a|b|c" into parts[0]="a", parts[1]="b", ...  Returns number of parts
inline int splitLine(const string& line, string parts[], int maxParts) {
    int n = 0;
    string cur = "";
    for (int i = 0; i < (int)line.length(); i++) {
        if (line[i] == '|' && n < maxParts - 1) { parts[n++] = cur; cur = ""; }
        else cur += line[i];
    }
    parts[n++] = cur;
    return n;
}

// WRITE every facility to a text file (one line per facility)
inline bool saveFacilities(const FacilityArray& arr, const string& filename) {
    ofstream out(filename.c_str());
    if (!out) return false;
    for (int i = 0; i < arr.getCount(); i++) {
        const Facility& f = arr.get(i);
        out << f.id << "|" << f.name << "|" << f.type << "|" << f.phone << "|"
            << f.x << "|" << f.y << "|" << f.node << "|" << (f.available ? 1 : 0) << "\n";
    }
    out.close();
    return true;
}

// READ facilities from the file into the array. Returns how many were loaded
inline int loadFacilities(FacilityArray& arr, const string& filename) {
    ifstream in(filename.c_str());
    if (!in) return 0;                               // file does not exist yet
    arr.clear();
    string line;
    int loaded = 0;
    while (getline(in, line)) {
        if (line.length() == 0) continue;
        string p[8];
        if (splitLine(line, p, 8) < 8) continue;     // skip damaged lines
        Facility f(atoi(p[0].c_str()), p[1], p[2], p[3],
                   atof(p[4].c_str()), atof(p[5].c_str()), atoi(p[6].c_str()));
        f.available = (atoi(p[7].c_str()) == 1);
        if (arr.add(f)) loaded++;
    }
    in.close();
    return loaded;
}

// APPEND one line (with date/time) to the activity log
inline void writeLog(const string& message) {
    ofstream out("log.txt", ios::app);
    if (!out) return;
    time_t now = time(0);
    string t = ctime(&now);
    if (t.length() > 0) t.erase(t.length() - 1);     // remove trailing newline
    out << "[" << t << "] " << message << "\n";
}

inline void showLog() {
    ifstream in("log.txt");
    if (!in) { cout << "No log yet.\n"; return; }
    string line;
    while (getline(in, line)) cout << line << endl;
}

// APPEND a handled emergency request to requests.txt
inline void saveRequest(const EmergencyRequest& r, const string& servedBy) {
    ofstream out("requests.txt", ios::app);
    if (!out) return;
    out << r.id << "|" << r.callerName << "|" << r.type << "|"
        << r.location << "|" << servedBy << "\n";
}

#endif
