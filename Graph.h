//#ifndef GRAPH_H
#define GRAPH_H

#include "Facility.h"

const int MAX_NODES = 15;
const double INF_DIST = 1000000.0;

// One road leaving a landmark (a node of the adjacency linked list)
class EdgeNode {
public:
    int to;
    double weight;       // road length in km
    EdgeNode* next;
    EdgeNode(int t, double w) { to = t; weight = w; next = NULL; }
};

class CityGraph {
private:
    int numNodes;
    string names[MAX_NODES];
    double px[MAX_NODES], py[MAX_NODES];     // coordinates of each landmark
    EdgeNode* adj[MAX_NODES];                // adj[i] = linked list of roads from i

    void dfsHelper(int node, bool visited[]) const {      // RECURSIVE
        visited[node] = true;
        cout << names[node] << "  ";
        for (EdgeNode* e = adj[node]; e != NULL; e = e->next)
            if (!visited[e->to]) dfsHelper(e->to, visited);
    }
};