//#ifndef FACILITYARRAY_H
#define FACILITYARRAY_H

#include "Facility.h"

class FacilityArray{
private:
    Facility data[MAX_FACILITIES];   // the array that stores every facility
    Facility temp[MAX_FACILITIES];   // helper array used by merge sort
    int count;

    // Merge two sorted halves by distance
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

    //spliting the array in half, sorting each half, then merging
    void mergeSortHelper(int left, int right) {
        if (left >= right) return;            // base case: 0 or 1 element
        int mid = (left + right) / 2;
        mergeSortHelper(left, mid);
        mergeSortHelper(mid + 1, right);
        mergeParts(left, mid, right);
    }
    public:
    long comparisons; // counts comparisons

    FacilityArray() { count = 0; comparisons = 0; }
    //basic array operations 
    bool add(const Facility& f) {
        if (count >= MAX_FACILITIES) return false;   // array is full
        data[count++] = f;
        return true;
    }

    //shifting every later element one step left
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
// SEARCHING
// Linear search by id 
    int linearSearchById(int id) {
        comparisons = 0;
        for (int i = 0; i < count; i++) {
            comparisons++;
            if (data[i].id == id) return i;
        }
        return -1;
    }
    };