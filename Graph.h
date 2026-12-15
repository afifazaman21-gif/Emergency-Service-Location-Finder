#ifndef GRAPH_H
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

public:
    CityGraph() {
        numNodes = 0;
        for (int i = 0; i < MAX_NODES; i++) adj[i] = NULL;
    }
    ~CityGraph() { clear(); }

    void clear() {
        for (int i = 0; i < MAX_NODES; i++) {
            while (adj[i] != NULL) { EdgeNode* t = adj[i]; adj[i] = t->next; delete t; }
        }
        numNodes = 0;
    }

    int addLocation(const string& name, double x, double y) {
        if (numNodes >= MAX_NODES) return -1;
        names[numNodes] = name; px[numNodes] = x; py[numNodes] = y;
        return numNodes++;
    }

    // roads work both ways (undirected graph)
    void addRoad(int u, int v, double km) {
        EdgeNode* a = new EdgeNode(v, km); a->next = adj[u]; adj[u] = a;
        EdgeNode* b = new EdgeNode(u, km); b->next = adj[v]; adj[v] = b;
    }

    int getNumNodes() const { return numNodes; }
    string getName(int i) const { return names[i]; }
    double getX(int i) const { return px[i]; }
    double getY(int i) const { return py[i]; }

    void printLocations() const {
        for (int i = 0; i < numNodes; i++) cout << "  " << i << ". " << names[i] << endl;
    }

    
    void displayMap() const {
        for (int i = 0; i < numNodes; i++) {
            cout << names[i] << " -> ";
            for (EdgeNode* e = adj[i]; e != NULL; e = e->next)
                cout << names[e->to] << " (" << e->weight << " km)  ";
            cout << endl;
        }
    }

    // Breadth-first search: visits nearest landmarks (fewest roads) first
    void bfs(int start) const {
        bool visited[MAX_NODES];
        int queue[MAX_NODES];                    // simple ARRAY queue
        int front = 0, rear = 0;
        for (int i = 0; i < MAX_NODES; i++) visited[i] = false;
        visited[start] = true;
        queue[rear++] = start;
        while (front < rear) {
            int cur = queue[front++];            // dequeue
            cout << names[cur] << "  ";
            for (EdgeNode* e = adj[cur]; e != NULL; e = e->next) {
                if (!visited[e->to]) { visited[e->to] = true; queue[rear++] = e->to; }  // enqueue
            }
        }
        cout << endl;
    }

    // Depth-first search (recursive): goes as deep as possible first
    void dfs(int start) const {
        bool visited[MAX_NODES];
        for (int i = 0; i < MAX_NODES; i++) visited[i] = false;
        dfsHelper(start, visited);
        cout << endl;
    }
    
    // Dijkstra: shortest road distance from 'src' to every landmark
    void shortestPaths(int src, double dist[], int parent[]) const {
        bool done[MAX_NODES];
        for (int i = 0; i < numNodes; i++) { dist[i] = INF_DIST; parent[i] = -1; done[i] = false; }
        dist[src] = 0;
        for (int round = 0; round < numNodes; round++) {
            int u = -1;
            for (int i = 0; i < numNodes; i++)                 // pick closest unfinished node
                if (!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
            if (u == -1 || dist[u] >= INF_DIST) break;
            done[u] = true;
            for (EdgeNode* e = adj[u]; e != NULL; e = e->next) {
                if (dist[u] + e->weight < dist[e->to]) {
                    dist[e->to] = dist[u] + e->weight;
                    parent[e->to] = u;
                }
            }
        }
    }

    //recurisve : prints the path from the source to destination using the parent array
    void printPath(const int parent[], int dest) const {
        if (parent[dest] == -1) { cout << names[dest]; return; }   // base case: the source
        printPath(parent, parent[dest]);
        cout << " -> " << names[dest];
    }
};

#endif