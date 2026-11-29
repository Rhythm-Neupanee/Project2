/*
 * CampusGraph.h
 * Undirected, unweighted graph of campus buildings using an adjacency list.
 * Has functions for displaying the graph, degree counts, BFS reachability,
 * shortest path, and the connectivity report.
 * Author: Patrick (Member B)
 */

#ifndef CAMPUSGRAPH_H
#define CAMPUSGRAPH_H

#include <string>
#include <vector>

class CampusGraph {
private:
    std::vector<std::string> buildingNames;  // same order as buildings.txt
    std::vector<std::vector<int>> adjList;   // adjList[i] holds the neighbors of building i
    size_t totalConnections;                 // each edge only counted once

    // finds the index of a building (ignores case and extra spaces), -1 if not found
    int getBuildingIndex(const std::string& name) const;

public:
    CampusGraph();

    // used when loading the files
    bool addBuilding(const std::string& name);
    bool addConnection(const std::string& b1, const std::string& b2, std::string& errorReason);

    // lookups for the loader and the menu
    bool hasBuilding(const std::string& name) const;
    std::string getBuildingSpelling(const std::string& name) const;

    // Milestone 1
    void displayGraph() const;
    void displayCountsAndDegrees() const;
    void findReachableBFS(const std::string& startName) const;

    // Final
    void findShortestPath(const std::string& startName, const std::string& destName) const;
    void displayConnectivityReport() const;

    size_t getBuildingCount() const { return buildingNames.size(); }
    size_t getConnectionCount() const { return totalConnections; }
};

#endif
