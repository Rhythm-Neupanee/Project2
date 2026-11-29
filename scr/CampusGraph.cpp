/*
 * CampusGraph.cpp
 * Adjacency list implementation of the campus graph.
 * Neighbors are NOT sorted, so BFS order depends on the order
 * the connections were added.
 * Author: Patrick (Member B)
 */

#include "../include/CampusGraph.h"
#include "../include/Utils.h"
#include <algorithm>
#include <iostream>
#include <queue>

// start with an empty graph
CampusGraph::CampusGraph() : totalConnections(0) {}

// look up a building by name, returns -1 if not found
int CampusGraph::getBuildingIndex(const std::string& name) const {
    std::string target = Utils::trim(name);
    for (int i = 0; i < (int)buildingNames.size(); i++) {
        if (Utils::equalsIgnoreCase(buildingNames[i], target)) {
            return i;
        }
    }
    return -1;
}

bool CampusGraph::hasBuilding(const std::string& name) const {
    return getBuildingIndex(name) != -1;
}

// gives back the spelling from buildings.txt (or whatever was passed in if not found)
std::string CampusGraph::getBuildingSpelling(const std::string& name) const {
    int idx = getBuildingIndex(name);
    if (idx == -1) {
        return name;
    }
    return buildingNames[idx];
}

// add a new vertex, no empty names or duplicates (ignoring case)
bool CampusGraph::addBuilding(const std::string& name) {
    std::string cleanName = Utils::trim(name);
    if (cleanName.empty() || hasBuilding(cleanName)) {
        return false;
    }
    buildingNames.push_back(cleanName);
    adjList.push_back(std::vector<int>());
    return true;
}

// add an undirected edge, errorReason gets filled in if it fails
bool CampusGraph::addConnection(const std::string& b1, const std::string& b2,
                                std::string& errorReason) {
    int idx1 = getBuildingIndex(b1);
    int idx2 = getBuildingIndex(b2);

    if (idx1 == -1) {
        errorReason = "Unknown building '" + b1 + "'";
        return false;
    }
    if (idx2 == -1) {
        errorReason = "Unknown building '" + b2 + "'";
        return false;
    }
    if (idx1 == idx2) {
        errorReason = "Self-connection not allowed (" + buildingNames[idx1] + ")";
        return false;
    }

    // edge is stored on both sides so we only need to check one
    // (this also catches A|B followed by B|A)
    if (std::find(adjList[idx1].begin(), adjList[idx1].end(), idx2) != adjList[idx1].end()) {
        errorReason = "Duplicate connection between " + buildingNames[idx1] +
                      " and " + buildingNames[idx2];
        return false;
    }

    adjList[idx1].push_back(idx2);
    adjList[idx2].push_back(idx1);
    totalConnections++;
    return true;
}

// print each building and its neighbors
void CampusGraph::displayGraph() const {
    if (buildingNames.empty()) {
        std::cout << "No campus buildings available." << std::endl;
        return;
    }
    for (int i = 0; i < (int)buildingNames.size(); i++) {
        std::cout << buildingNames[i] << " -> ";
        if (adjList[i].empty()) {
            std::cout << "(no connections)";
        } else {
            for (int j = 0; j < (int)adjList[i].size(); j++) {
                if (j > 0) {
                    std::cout << ", ";
                }
                std::cout << buildingNames[adjList[i][j]];
            }
        }
        std::cout << std::endl;
    }
}
