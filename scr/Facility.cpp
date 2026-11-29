/*
    *Facility.h
    *Purpose: Defines the facility record and facility display, search and category reporting
    *Author: Marcos Guevara (member A)
*/

#include "../include/Facility.h"
#include "../include/Utils.h"
#include <iomanip>
#include <iostream>

namespace FacilityAnalytics {
    // This part displays every accepted facility in file order and shows the total count
    void displayAllFacilities(const std::vector<Facility>& facilities) {
        if (facilities.empty()) {
            std::cout << "No facilities available." << std::endl;
            return;
        }
        std::cout << "\n--- All Accepted Facilities (" << facilities.size() << " total) ---" << std::endl;
        for (const auto& f : facilities) {
            std::cout << f.id << " | " << f.name << " | " << f.buildingName << " | " << f.category << std::endl;
        }
    }

    // This part of the code scans accepted facilities for complete name matches and ignoring case and outer whitespace
    void searchByName(const std::vector<Facility>& facilities, const std::string& queryName) {
        std::string cleanQuery = Utils::trim(queryName);
        if (cleanQuery.empty()) {
            std::cout << "Error: Facility name cannot be empty." << std::endl;
            return;
        }

        int matches = 0;
        for (const auto& f : facilities) {
            if (Utils::equalsIgnoreCase(f.name, cleanQuery)) {
                std::cout << f.id << " | " << f.name << " | " << f.buildingName << " | " << f.category << std::endl;
                matches++;
            }
        }

        if (matches == 0) {
            std::cout << "No facilities found matching name '" << cleanQuery << "'." << std::endl;
        }
        std::cout << "Matches: " << matches << std::endl;
    }

    // This scans accepted facilities for complete category matches ignoring case and outer whitespace
    void searchByCategory(const std::vector<Facility>& facilities, const std::string& queryCategory) {
        std::string cleanCategory = Utils::trim(queryCategory);
        if (cleanCategory.empty()) {
            std::cout << "Error: Category name cannot be empty." << std::endl;
            return;
        }

        int matches = 0;
        for (const auto& f : facilities) {
            if (Utils::equalsIgnoreCase(f.category, cleanCategory)) {
                std::cout << f.id << " | " << f.name << " | " << f.buildingName << " | " << f.category << std::endl;
                matches++;
            }
        }

        if (matches == 0) {
            std::cout << "No facilities found in category '" << cleanCategory << "'." << std::endl;
        }
        std::cout << "Matches: " << matches << std::endl;
    }

    // This part groups facilities by category (case insensitive, preserving first spelling) and prints counts & percentages
    void displayCategoryReport(const std::vector<Facility>& facilities) {
        if (facilities.empty()) {
            std::cout << "No facilities available." << std::endl;
            std::cout << "Total: 0" << std::endl;
            return;
        }

        struct CategoryGroup {
            std::string displayName;
            int count;
        };

        std::vector<CategoryGroup> groups;
        for (const auto& f : facilities) {
            bool found = false;
            for (auto& g : groups) {
                if (Utils::equalsIgnoreCase(g.displayName, f.category)) {
                    g.count++;
                    found = true;
                    break;
                }
            }
            if (!found) {
                groups.push_back({f.category, 1});
            }
        }

        std::cout << "\n--- Facility Category Report ---" << std::endl;
        std::cout << std::left << std::setw(26) << "Category"
                  << std::right << std::setw(8) << "Count"
                  << std::setw(14) << "Percentage" << std::endl;
        std::cout << std::string(48, '-') << std::endl;

        double total = static_cast<double>(facilities.size());
        std::cout << std::fixed << std::setprecision(1);
        for (const auto& g : groups) {
            double pct = (static_cast<double>(g.count) / total) * 100.0;
            std::cout << std::left << std::setw(26) << g.displayName
                      << std::right << std::setw(8) << g.count
                      << std::setw(13) << pct << "%" << std::endl;
        }

        std::cout << std::string(48, '-') << std::endl;
        std::cout << std::left << std::setw(26) << "Total"
                  << std::right << std::setw(8) << facilities.size()
                  << std::setw(13) << 100.0 << "%" << std::endl;
    }
}
