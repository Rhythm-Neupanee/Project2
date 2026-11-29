/*
    *Facility.h
    *Purpose: Defines the facility record and facility display, search and category reporting
    *Author: Marcos Guevara (member A)
*/



#ifndef FACILITY_H
#define FACILITY_H

#include <string>
#include <vector>

// This shows the campus facility record
struct Facility {
    std::string id;           // Uppercase is normalized ID
    std::string name;         // The facility name
    std::string buildingName; // Official building spelling from buildings.txt
    std::string category;     // The facility category
};
namespace FacilityAnalytics {
    // This display all facilities in file order with total count.
    void displayAllFacilities(const std::vector<Facility>& facilities);

    // This part search for exact facility name match.
    void searchByName(const std::vector<Facility>& facilities, const std::string& queryName);

    // Searches for exact category matches.
    void searchByCategory(const std::vector<Facility>& facilities, const std::string& queryCategory);

    // This display's facility count and percentage per distinct category.
    void displayCategoryReport(const std::vector<Facility>& facilities);
}

#endif // FACILITY_H
