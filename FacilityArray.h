// ============================================================
// FacilityArray.h  -- MEMBER 1
// Concepts: Arrays, Sorting (Bubble, Insertion, Merge),
//           Searching (Linear, Binary), Recursion (merge sort), Classes
// ============================================================
#ifndef FACILITYARRAY_H
#define FACILITYARRAY_H

#include "Facility.h"

class FacilityArray {
private:
    Facility data[MAX_FACILITIES];   // the array that stores every facility
    Facility temp[MAX_FACILITIES];   // helper array used by merge sort
    int count;

    // Merge two sorted halves [left..mid] and [mid+1..right] by distance
    void mergeParts(int left, int mid, int right) {
        int i = left, j = mid + 1, k = left;
        while (i <= mid && j <= right) {
            comparisons++;
            if (data[i].distance <= data[j].distance) temp[k++] = data[i++];
            else temp[k++] = data[j++];
        }
        while (i <= mid)   temp[k++] = data[i++];
        while (j <= right) temp[k++] = data[j++];
        for (int m = left; m <= right; m++) data[m] = temp[m];
    }

    // RECURSIVE: split the array in half, sort each half, then merge
    void mergeSortHelper(int left, int right) {
        if (left >= right) return;            // base case: 0 or 1 element
        int mid = (left + right) / 2;
        mergeSortHelper(left, mid);
        mergeSortHelper(mid + 1, right);
        mergeParts(left, mid, right);
    }

public:
    long comparisons;   // counts comparisons (used for complexity analysis)

    FacilityArray() { count = 0; comparisons = 0; }

    // ---------- basic array operations ----------
    bool add(const Facility& f) {
        if (count >= MAX_FACILITIES) return false;   // array is full
        data[count++] = f;
        return true;
    }

    // Remove by id: shift every later element one step left
    bool removeById(int id, Facility& removed) {
        int idx = linearSearchById(id);
        if (idx == -1) return false;
        removed = data[idx];
        for (int i = idx; i < count - 1; i++) data[i] = data[i + 1];
        count--;
        return true;
    }

    int getCount() const { return count; }
    void clear() { count = 0; }
    Facility& get(int i) { return data[i]; }
    const Facility& get(int i) const { return data[i]; }

    int nextId() const {
        int maxId = 0;
        for (int i = 0; i < count; i++)
            if (data[i].id > maxId) maxId = data[i].id;
        return maxId + 1;
    }

    // Fill the 'distance' field of every facility (distance from the user)
    void calculateDistances(double userX, double userY) {
        for (int i = 0; i < count; i++)
            data[i].distance = calcDistance(userX, userY, data[i].x, data[i].y);
    }

    // ---------- SORTING ----------
    // Bubble sort by distance   -> O(n^2)
    void bubbleSortByDistance() {
        comparisons = 0;
        for (int i = 0; i < count - 1; i++) {
            bool swapped = false;
            for (int j = 0; j < count - i - 1; j++) {
                comparisons++;
                if (data[j].distance > data[j + 1].distance) {
                    Facility t = data[j]; data[j] = data[j + 1]; data[j + 1] = t;
                    swapped = true;
                }
            }
            if (!swapped) break;   // already sorted, stop early
        }
    }

    // Insertion sort by name (A-Z)   -> O(n^2), fast when almost sorted
    void insertionSortByName() {
        comparisons = 0;
        for (int i = 1; i < count; i++) {
            Facility key = data[i];
            int j = i - 1;
            while (j >= 0) {
                comparisons++;
                if (toLower(data[j].name) > toLower(key.name)) {
                    data[j + 1] = data[j];
                    j--;
                } else break;
            }
            data[j + 1] = key;
        }
    }

    // Merge sort by distance   -> O(n log n)
    void mergeSortByDistance() {
        comparisons = 0;
        mergeSortHelper(0, count - 1);
    }

    // ---------- SEARCHING ----------
    // Linear search by id   -> O(n). Returns index or -1
    int linearSearchById(int id) {
        comparisons = 0;
        for (int i = 0; i < count; i++) {
            comparisons++;
            if (data[i].id == id) return i;
        }
        return -1;
    }

    // Binary search by name -> O(log n). Array MUST be sorted by name first
    int binarySearchByName(const string& name) {
        comparisons = 0;
        string key = toLower(name);
        int low = 0, high = count - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            comparisons++;
            string midName = toLower(data[mid].name);
            if (midName == key) return mid;
            else if (midName < key) low = mid + 1;
            else high = mid - 1;
        }
        return -1;
    }

    // Filter by type (type "All" returns everything). Result goes into 'result'
    void filterByType(const string& type, bool onlyOpen, FacilityArray& result) const {
        result.clear();
        for (int i = 0; i < count; i++) {
            bool typeOk = (type == "All") || (toLower(data[i].type) == toLower(type));
            bool openOk = !onlyOpen || data[i].available;
            if (typeOk && openOk) result.add(data[i]);
        }
    }

    // Keyword search: any facility whose name contains the keyword
    void searchByKeyword(const string& keyword, FacilityArray& result) const {
        result.clear();
        string key = toLower(keyword);
        for (int i = 0; i < count; i++) {
            if (toLower(data[i].name).find(key) != string::npos) result.add(data[i]);
        }
    }

    void displayAll(bool showDistance = false) const {
        Facility::printHeader(showDistance);
        for (int i = 0; i < count; i++) data[i].display(showDistance);
    }
};

#endif
