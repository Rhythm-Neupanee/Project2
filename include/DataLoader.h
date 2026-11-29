/*
 * DataLoader.h
 * Loads the four campus data files (buildings, connections, facilities,
 * departments) in order. Checks each line and prints warnings and a
 * summary for each file.
 * Author: Patrick (Member B)
 */

#ifndef DATALOADER_H
#define DATALOADER_H

#include "CampusGraph.h"
#include "HashTable.h"
#include "DepartmentTree.h"
#include "Facility.h"
#include <string>
#include <vector>

class DataLoader {
public:
    // reads all four files from dataDir and fills in the structures we pass in
    static void loadAllData(
        const std::string& dataDir,
        CampusGraph& graph,
        HashTable& hashTable,
        std::vector<Facility>& facilityList,
        DepartmentTree& deptTree
    );
};

#endif
