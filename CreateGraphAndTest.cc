// Name: Read Rafi
// Project 4

#include <iostream>
#include <vector>
#include <string>
#include <fstream>

#include "graph.h"

using namespace std;

int graphTestDriver(int argc, char **argv) {
    
    // Begin your code here. Feel free to add any helper functions or classes you need,
    // as long as we only have to call this function to run the specified assignment.

    string graphFile = argv[1];
    string queryFile = argv[2];

    Graph g;
    g.buildGraph(graphFile);

    ifstream qFile(queryFile);
    if (!qFile.is_open()) {
        cerr << "Error: Could not open adjacency query file.\n";
        return 1;
    }

    int u, v;
    // Iterate through pair lines and output the connectivity result
    while (qFile >> u >> v) {
        g.checkAdjacency(u, v);
    }

    return 0;
}

int main(int argc, char **argv) {
    if (argc != 3) {
		cout << "Usage: " << argv[0] << " <GRAPH_File>" << "<ADJACENCY_QUERYFILE>" << endl;
		return 0;
    }

    graphTestDriver(argc, argv);

    return 0;
}