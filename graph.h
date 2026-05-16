// Name: Read Rafi
// Project 4

#ifndef STUDENT_GRAPH
#define STUDENT_GRAPH

#include "binary_heap.h"

// This file is for your graph implementation.
// Add everything you need in between the "ifndef and "endif" statements.
// Do not put anything outside those statements

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

// edge
struct Edge {
    int destination;
    double weight;
};

// priority queue to keep track of paths
struct PathNode {
    int vertex;
    double cost;

    // The binary heap requires a comparison operator. 
    // smallest cost at the top of the min-heap.
    bool operator<(const PathNode& rhs) const {
        return cost < rhs.cost;
    }
};

class Graph {
private:
    int numVertices;
    vector<vector<Edge>> adjList;

public:
    Graph() : numVertices(0) {}

    // Reads the graph from the given text file
    void buildGraph(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) return;

        string line;
        // The first line contains the total number of vertices
        if (getline(file, line)) {
            stringstream ss(line);
            ss >> numVertices;
            // 1-based indexing
            adjList.resize(numVertices + 1); 
        }

        // Get adjacent lines
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            stringstream ss(line);
            int vertex;
            ss >> vertex; // The starting vertex of the line
            
            int dest;
            double weight;
            // Extract pairs of (destination, weight) until the line ends
            while (ss >> dest >> weight) {
                adjList[vertex].push_back({dest, weight});
            }
        }
    }

    // Checks if two vertices are connected directly and prints them
    void checkAdjacency(int u, int v) {
        bool connected = false;
        double weight = 0.0;
        
        // Bounds checking
        if (u > 0 && u <= numVertices) {
            for (size_t i = 0; i < adjList[u].size(); ++i) {
                if (adjList[u][i].destination == v) {
                    connected = true;
                    weight = adjList[u][i].weight;
                    break;
                }
            }
        }

        if (connected) {
            cout << u << " " << v << ": connected ";
            
            // Output the weight to exactly 1 decimal point
            ios_base::fmtflags oldFlags = cout.flags();
            streamsize oldPrec = cout.precision();
            
            cout << fixed << setprecision(1) << weight << "\n";
            
            cout.flags(oldFlags);
            cout.precision(oldPrec);
        } else {
            cout << u << " " << v << ": not_connected\n";
        }
    }

    // Dijkstra's implementation
    void dijkstra(int start) {
        vector<double> dist(numVertices + 1, numeric_limits<double>::infinity());
        vector<int> prev(numVertices + 1, -1);
        BinaryHeap<PathNode> pq;

        // Initialize start node
        if (start > 0 && start <= numVertices) {
            dist[start] = 0;
            pq.insert({start, 0.0});
        }

        while (!pq.isEmpty()) {
            PathNode current = pq.findMin();
            pq.deleteMin();

            int u = current.vertex;

            // Optimization to ignore outdated larger cost paths that might still be in the PQ
            if (current.cost > dist[u]) continue;

            // Visit neighbors
            for (size_t i = 0; i < adjList[u].size(); ++i) {
                int v = adjList[u][i].destination;
                double weight = adjList[u][i].weight;

                // Relaxation step
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    prev[v] = u;
                    pq.insert({v, dist[v]});
                }
            }
        }

        // Print results formatted starting from target vertex 1
        for (int i = 1; i <= numVertices; ++i) {
            cout << i << ": ";
            if (dist[i] == numeric_limits<double>::infinity()) {
                cout << "not_possible\n";
            } else {
                vector<int> path;
                int curr = i;
                // Backtrack the path sequence
                while (curr != -1) {
                    path.push_back(curr);
                    curr = prev[curr];
                }
                
                // Print in forward order
                for (int j = path.size() - 1; j >= 0; --j) {
                    cout << path[j] << " ";
                }
                
                ios_base::fmtflags oldFlags = cout.flags();
                streamsize oldPrec = cout.precision();
                
                cout << "cost: " << fixed << setprecision(1) << dist[i] << "\n";
                
                cout.flags(oldFlags);
                cout.precision(oldPrec);
            }
        }
    }
};

#endif