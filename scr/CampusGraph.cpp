/*
 * CampusGraph.cpp
 * Adjacency list implementation of the campus graph.
 * Neighbors are NOT sorted, so BFS order and the shortest path
 * tie-breaking depend on the order connections were added.
 * Author: Patrick (Member B)
 */

#include "../include/CampusGraph.h"
#include "../include/Utils.h"
#include <algorithm>
#include <iostream>
#include <queue>

// start with an empty graph
CampusGraph::CampusGraph() : totalConnections(0) {}

// plain linear search, there's only a few buildings so it's fine
// returns -1 if the building isn't found
int CampusGraph::getBuildingIndex(const std::string& name) const {
    std::string target = Utils::trim(name);
    for (int i = 0; i < (int)buildingNames.size(); i++) {
        if (Utils::equalsIgnoreCase(buildingNames[i], target)) {
            return i;
        }
    }
    return -1;
}

// true if we already added this building (ignores case)
bool CampusGraph::hasBuilding(const std::string& name) const {
    return getBuildingIndex(name) != -1;
}

// gives back the spelling from buildings.txt, or the original input if not found
std::string CampusGraph::getBuildingSpelling(const std::string& name) const {
    int idx = getBuildingIndex(name);
    if (idx == -1) {
        return name;
    }
    return buildingNames[idx];
}

// add a new vertex, no empty names and no duplicates (ignoring case)
bool CampusGraph::addBuilding(const std::string& name) {
    std::string cleanName = Utils::trim(name);
    if (cleanName.empty() || hasBuilding(cleanName)) {
        return false;
    }
    buildingNames.push_back(cleanName);
    adjList.push_back(std::vector<int>());
    return true;
}

// add an undirected edge, errorReason gets set if it fails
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

    // the edge is stored on both sides so we only have to check one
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

// print every building and its neighbors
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

// print the totals and the degree of each building
void CampusGraph::displayCountsAndDegrees() const {
    std::cout << "Total buildings: " << buildingNames.size() << std::endl;
    std::cout << "Total connections: " << totalConnections << std::endl;
    if (buildingNames.empty()) {
        std::cout << "No campus buildings available." << std::endl;
        return;
    }
    for (int i = 0; i < (int)buildingNames.size(); i++) {
        std::cout << "  " << buildingNames[i] << " (degree " << adjList[i].size() << ")" << std::endl;
    }
}

// BFS from the start building, prints the visit order with distances
void CampusGraph::findReachableBFS(const std::string& startName) const {
    int startIdx = getBuildingIndex(startName);
    if (startIdx == -1) {
        std::cout << "Error: unknown starting building '" << Utils::trim(startName) << "'." << std::endl;
        return;
    }

    std::vector<bool> visited(buildingNames.size(), false);
    std::vector<int> distance(buildingNames.size(), 0);
    std::queue<int> q;

    visited[startIdx] = true;   // mark it when we push it, not when we pop it
    q.push(startIdx);

    int reachableCount = 0;
    std::cout << "Reachable buildings from " << buildingNames[startIdx] << ":" << std::endl;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        reachableCount++;
        std::cout << "  " << buildingNames[u] << " (distance " << distance[u] << ")" << std::endl;

        for (int i = 0; i < (int)adjList[u].size(); i++) {
            int v = adjList[u][i];
            if (!visited[v]) {
                visited[v] = true;
                distance[v] = distance[u] + 1;
                q.push(v);
            }
        }
    }

    std::cout << "Reachable: " << reachableCount << " of " << buildingNames.size()
              << " buildings" << std::endl;
}

// BFS that remembers each building's parent so we can print the path
// with the fewest connections
void CampusGraph::findShortestPath(const std::string& startName,
                                   const std::string& destName) const {
    int s = getBuildingIndex(startName);
    int d = getBuildingIndex(destName);

    if (s == -1) {
        std::cout << "Error: unknown start building '" << Utils::trim(startName) << "'." << std::endl;
        return;
    }
    if (d == -1) {
        std::cout << "Error: unknown destination building '" << Utils::trim(destName) << "'." << std::endl;
        return;
    }
    if (s == d) {
        std::cout << buildingNames[s] << std::endl;
        std::cout << "Number of connections: 0" << std::endl;
        return;
    }

    std::vector<bool> visited(buildingNames.size(), false);
    std::vector<int> parent(buildingNames.size(), -1);
    std::queue<int> q;

    visited[s] = true;
    q.push(s);

    bool found = false;
    while (!q.empty() && !found) {
        int u = q.front();
        q.pop();
        for (int i = 0; i < (int)adjList[u].size(); i++) {
            int v = adjList[u][i];
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                q.push(v);
                if (v == d) {
                    found = true;
                    break;
                }
            }
        }
    }

    if (!found) {
        std::cout << "No path exists between " << buildingNames[s] << " and "
                  << buildingNames[d] << "." << std::endl;
        return;
    }

    // go backwards from the destination using parent, then reverse it
    std::vector<int> path;
    int cur = d;
    while (cur != -1) {
        path.push_back(cur);
        cur = parent[cur];
    }
    std::reverse(path.begin(), path.end());

    for (int i = 0; i < (int)path.size(); i++) {
        std::cout << buildingNames[path[i]] << std::endl;
    }
    std::cout << "Number of connections: " << path.size() - 1 << std::endl;
}

// totals, highest degree (including ties), isolated buildings, and
// the number of connected components
void CampusGraph::displayConnectivityReport() const {
    if (buildingNames.empty()) {
        std::cout << "No campus buildings available." << std::endl;
        std::cout << "Total buildings: 0" << std::endl;
        std::cout << "Total connections: 0" << std::endl;
        return;
    }

    // find the biggest degree first
    int maxDegree = 0;
    for (int i = 0; i < (int)adjList.size(); i++) {
        if ((int)adjList[i].size() > maxDegree) {
            maxDegree = (int)adjList[i].size();
        }
    }

    std::cout << "Total buildings: " << buildingNames.size() << std::endl;
    std::cout << "Total connections: " << totalConnections << std::endl;

    // print every building that ties for highest degree
    std::cout << "Highest degree (" << maxDegree << "): ";
    bool first = true;
    for (int i = 0; i < (int)buildingNames.size(); i++) {
        if ((int)adjList[i].size() == maxDegree) {
            if (!first) {
                std::cout << ", ";
            }
            std::cout << buildingNames[i];
            first = false;
        }
    }
    std::cout << std::endl;

    // isolated = no connections at all
    std::cout << "Isolated buildings: ";
    first = true;
    for (int i = 0; i < (int)buildingNames.size(); i++) {
        if (adjList[i].empty()) {
            if (!first) {
                std::cout << ", ";
            }
            std::cout << buildingNames[i];
            first = false;
        }
    }
    if (first) {
        std::cout << "None";
    }
    std::cout << std::endl;

    // count components by running a new BFS from every building we haven't visited yet
    std::vector<bool> visited(buildingNames.size(), false);
    int components = 0;
    for (int start = 0; start < (int)buildingNames.size(); start++) {
        if (visited[start]) {
            continue;
        }
        components++;
        std::queue<int> q;
        visited[start] = true;
        q.push(start);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int i = 0; i < (int)adjList[u].size(); i++) {
                int v = adjList[u][i];
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
    }
    std::cout << "Connected components: " << components << std::endl;
}
