// Concepts: Recursion (factorial, recursive binary search, recursive sum)
// (Merge sort, tree traversals, DFS and path printing are also recursive -
//  they live in FacilityArray.h, Tree.h and Graph.h) 
//recursive implementations of factorial, binary search, and route total distance
#ifndef RECURSION_H
#define RECURSION_H

#include "Facility.h"
#include "FacilityArray.h"

// n! = n * (n-1)!      base case: 0! = 1! = 1
// Use: number of different orders in which k facilities can be visited
inline long factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

// Recursive binary search by name. The array must be sorted by name first.
// Returns index or -1.
inline int binarySearchRecursive(const FacilityArray& arr, const string& key, int low, int high) {
    if (low > high) return -1;                        // base case: not found
    int mid = (low + high) / 2;
    string midName = toLower(arr.get(mid).name);
    if (midName == key) return mid;                   // base case: found
    if (midName < key) return binarySearchRecursive(arr, key, mid + 1, high);
    return binarySearchRecursive(arr, key, low, mid - 1);
}

// Total length of a route made of 'n' road segments  (sum of an array, recursively)
inline double routeTotalDistance(const double legs[], int n, int index) {
    if (index >= n) return 0;                         // base case: no more legs
    return legs[index] + routeTotalDistance(legs, n, index + 1);
}

#endif
