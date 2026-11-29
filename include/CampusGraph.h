/*
 * CampusGraph.h
 * Graph of campus buildings (undirected, no weights) stored as an
 * adjacency list.
 * Author: Patrick (Member B)
 */

#ifndef CAMPUSGRAPH_H
#define CAMPUSGRAPH_H

#include <string>
#include <vector>

class CampusGraph {
private:
    std::vector<std::string> buildingNames;  // in the same order as buildings.txt
    std::vector<std::vector<int>> adjList;   // adjList[i] = neighbors of building i
    size_t totalConnections;                 // each edge counted once

    // returns the index of a building, or -1 if it isn't there
    // (ignores case and extra spaces)
    int getBuildingIndex(const std::string& name) const;

public:
    CampusGraph();

    // for loading the files
    bool addBuilding(const std::string& name);
    bool addConnection(const std::string& b1, const std::string& b2, std::string& errorReason);

    // for the loader and menu
    bool hasBuilding(const std::string& name) const;
    std::string getBuildingSpelling(const std::string& name) const;

    // display and search functions
    void displayGraph() const;
    void displayCountsAndDegrees() const;
    void findReachableBFS(const std::string& startName) const;
    void findShortestPath(const std::string& startName, const std::string& destName) const;
    void displayConnectivityReport() const;

    size_t getBuildingCount() const { return buildingNames.size(); }
    size_t getConnectionCount() const { return totalConnections; }
};

#endif
