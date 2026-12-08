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
    };