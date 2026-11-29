#include "../include/Utils.h"
#include "../include/CampusGraph.h"
#include "../include/HashTable.h"
#include "../include/DepartmentTree.h"
#include "../include/DataLoader.h"
#include "../include/Facility.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// Displays the 18-option Final Submission menu
void displayMenu() {
    std::cout << "\n==========================================\n";
    std::cout << "  Smart Campus Navigation & Analytics\n";
    std::cout << "==========================================\n";
    std::cout << "1. View all facilities\n";
    std::cout << "2. Search facility by ID\n";
    std::cout << "3. Search facility by name\n";
    std::cout << "4. Search facility by category\n";
    std::cout << "5. View campus graph\n";
    std::cout << "6. Display graph counts and degrees\n";
    std::cout << "7. Find reachable buildings (BFS)\n";
    std::cout << "8. Find shortest path (BFS)\n";
    std::cout << "9. Add department\n";
    std::cout << "10. Search department\n";
    std::cout << "11. Display department hierarchy\n";
    std::cout << "12. Preorder traversal\n";
    std::cout << "13. Postorder traversal\n";
    std::cout << "14. Level-order traversal\n";
    std::cout << "15. Department statistics\n";
    std::cout << "16. Facility category report\n";
    std::cout << "17. Graph connectivity report\n";
    std::cout << "18. Exit\n";
    std::cout << "Enter your choice (1-18): ";
}

// Helper to read a complete line from std::cin; returns false if input closes (EOF)
bool readLineSafe(std::string& outLine) {
    if (!std::getline(std::cin, outLine)) {
        std::cout << "\nInput closed. Exiting system. Goodbye!" << std::endl;
        return false;
    }
    return true;
}

int main(int argc, char* argv[]) {
    std::string dataDir = "data/";
    if (argc > 1) {
        dataDir = argv[1];
    }

    CampusGraph graph;
    HashTable hashTable(11);
    std::vector<Facility> facilityList;
    DepartmentTree deptTree;

    std::cout << "Loading campus data from directory: " << dataDir << "\n";
    DataLoader::loadAllData(dataDir, graph, hashTable, facilityList, deptTree);

    std::string rawInput;
    while (true) {
        displayMenu();

        if (!readLineSafe(rawInput)) {
            break;
        }

        std::string cleanInput = Utils::trim(rawInput);
        if (cleanInput.empty()) {
            std::cout << "Error: Invalid numeric input. Please enter a valid number." << std::endl;
            continue;
        }

        int choice = 0;
        try {
            size_t processedChars = 0;
            choice = std::stoi(cleanInput, &processedChars);
            if (processedChars != cleanInput.length()) {
                std::cout << "Error: Invalid numeric input. Please enter a valid number." << std::endl;
                continue;
            }
        } catch (const std::exception&) {
            std::cout << "Error: Invalid numeric input. Please enter a valid number." << std::endl;
            continue;
        }

        if (choice == 18 || choice == 0) {
            std::cout << "Exiting system. Goodbye!" << std::endl;
            break;
        }

        switch (choice) {
            case 1: {
                FacilityAnalytics::displayAllFacilities(facilityList);
                break;
            }
            case 2: {
                std::cout << "Enter Facility ID: ";
                std::string inputID;
                if (!readLineSafe(inputID)) return 0;
                inputID = Utils::trim(inputID);

                if (!Utils::isValidFacilityID(inputID)) {
                    std::cout << "Invalid format: an ID is F followed by exactly three digits." << std::endl;
                } else {
                    std::string normID = Utils::toUpper(inputID);
                    Facility* found = hashTable.search(normID);
                    if (found) {
                        std::cout << "Found: " << found->id << " | " << found->name << " | "
                                  << found->buildingName << " | " << found->category << std::endl;
                    } else {
                        std::cout << "Not found: no facility with ID " << normID << std::endl;
                    }
                }
                break;
            }
            case 3: {
                std::cout << "Enter facility name: ";
                std::string facName;
                if (!readLineSafe(facName)) return 0;
                FacilityAnalytics::searchByName(facilityList, facName);
                break;
            }
            case 4: {
                std::cout << "Enter category name: ";
                std::string catName;
                if (!readLineSafe(catName)) return 0;
                FacilityAnalytics::searchByCategory(facilityList, catName);
                break;
            }
            case 5: {
                std::cout << "\n--- Campus Graph Adjacency List ---" << std::endl;
                graph.displayGraph();
                break;
            }
            case 6: {
                std::cout << "\n--- Graph Counts & Degrees ---" << std::endl;
                graph.displayCountsAndDegrees();
                break;
            }
            case 7: {
                std::cout << "Enter starting building: ";
                std::string startB;
                if (!readLineSafe(startB)) return 0;
                startB = Utils::trim(startB);
                if (startB.empty()) {
                    std::cout << "Error: Building name cannot be empty." << std::endl;
                } else {
                    graph.findReachableBFS(startB);
                }
                break;
            }
            case 8: {
                std::cout << "Enter starting building: ";
                std::string startB;
                if (!readLineSafe(startB)) return 0;
                startB = Utils::trim(startB);
                if (startB.empty()) {
                    std::cout << "Error: Building name cannot be empty." << std::endl;
                    break;
                }

                std::cout << "Enter destination building: ";
                std::string destB;
                if (!readLineSafe(destB)) return 0;
                destB = Utils::trim(destB);
                if (destB.empty()) {
                    std::cout << "Error: Building name cannot be empty." << std::endl;
                    break;
                }

                graph.findShortestPath(startB, destB);
                break;
            }
            case 9: {
                if (deptTree.isEmpty()) {
                    std::cout << "Tree is empty. Enter root department name: ";
                    std::string rootName;
                    if (!readLineSafe(rootName)) return 0;
                    rootName = Utils::trim(rootName);
                    std::string err;
                    if (!deptTree.addDepartment(rootName, "NONE", err)) {
                        std::cout << "Error: " << err << std::endl;
                    } else {
                        std::cout << "Root department '" << rootName << "' added successfully." << std::endl;
                    }
                } else {
                    std::cout << "Enter department name: ";
                    std::string deptName;
                    if (!readLineSafe(deptName)) return 0;
                    deptName = Utils::trim(deptName);

                    std::cout << "Enter parent department name: ";
                    std::string parentName;
                    if (!readLineSafe(parentName)) return 0;
                    parentName = Utils::trim(parentName);

                    std::string err;
                    if (!deptTree.addDepartment(deptName, parentName, err)) {
                        std::cout << "Error: " << err << std::endl;
                    } else {
                        std::cout << "Department '" << deptName << "' added successfully." << std::endl;
                    }
                }
                break;
            }
            case 10: {
                std::cout << "Enter department name: ";
                std::string deptName;
                if (!readLineSafe(deptName)) return 0;
                deptName = Utils::trim(deptName);
                if (deptName.empty()) {
                    std::cout << "Error: Department name cannot be empty." << std::endl;
                } else {
                    deptTree.searchDepartment(deptName);
                }
                break;
            }
            case 11: {
                std::cout << "\n--- Department Hierarchy ---" << std::endl;
                deptTree.displayHierarchy();
                break;
            }
            case 12: {
                std::cout << "\n--- Preorder Traversal Sequence ---" << std::endl;
                deptTree.displayPreorder();
                break;
            }
            case 13: {
                std::cout << "\n--- Postorder Traversal Sequence ---" << std::endl;
                deptTree.displayPostorder();
                break;
            }
            case 14: {
                std::cout << "\n--- Level-Order Traversal Sequence ---" << std::endl;
                deptTree.displayLevelOrder();
                break;
            }
            case 15: {
                std::cout << "\n--- Department Statistics ---" << std::endl;
                deptTree.displayStatistics();
                break;
            }
            case 16: {
                FacilityAnalytics::displayCategoryReport(facilityList);
                break;
            }
            case 17: {
                std::cout << "\n--- Graph Connectivity Report ---" << std::endl;
                graph.displayConnectivityReport();
                break;
            }
            default:
                std::cout << "Invalid choice. Please enter a number between 1 and 18." << std::endl;
                break;
        }
    }

    return 0;
}
