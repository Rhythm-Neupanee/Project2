# Smart Campus Navigation and Facility Analytics System

**Team Members:**
* Marcos Guevara (Member A) - Facility struct, custom hash table, facility searches, category report
* Patrick Ezeli (Member B) - Campus graph, BFS reachability, shortest path, connectivity report, data loader
* Rhythm Neupane (Member C) - Department general tree, tree traversals, tree stats, string/ID helpers

## Purpose
This application takes inputs from four campus-related text files named `buildings.txt`, `connections.txt`, `facilities.txt` and `departments.txt`. The user is provided with a terminal-based menu of 18 options. You can search facilities based on their ID, name or category, see connection details between buildings, find buildings that are reachable or shortest paths via BFS, traverse the academic department tree, and generate reports.

## Folder Structure
```text
Project2/
│
├── include/                 # Header files (.h)
│   ├── Utils.h              # Formatting, trimming, and validation utilities
│   ├── Facility.h           # Facility record structure
│   ├── HashTable.h          # Custom ID Hash Table with Separate Chaining
│   ├── CampusGraph.h        # Undirected Campus Graph & BFS reachability
│   ├── DepartmentTree.h     # General Department Tree hierarchy
│   └── DataLoader.h         # File loading and parsing engine
│
├── scr/                     # Source files (.cpp)
│   ├── main.cpp             # Entry point & interactive CLI menu
│   ├── Utils.cpp
│   ├── Facility.cpp
│   ├── HashTable.cpp
│   ├── CampusGraph.cpp
│   ├── DepartmentTree.cpp
│   └── DataLoader.cpp
│
├── data/                    # Default data directory
│   ├── buildings.txt        # Campus building names
│   ├── connections.txt      # Walkway connections between buildings
│   ├── facilities.txt       # Facility records and categories
│   └── departments.txt      # Academic department hierarchy
│
├── testdata/                # Optional custom test datasets
├── Makefile                 # Build automation script
├── design_document.txt      # Technical design and data structure choices
├── CONTRIBUTIONS.txt        # Team member contribution breakdown
├── test_results.txt         # Executed test log and validation results
├── .gitignore               # Executable and build file exclusions
└── README.md                # System overview and build instructions
```

## Execution Instructions
Compile the application on a UNT CSE CELL machine (or other Linux system with `g++`) as follows:
```bash
make clean && make
```

Alternatively, you can use the following command to compile the application directly (without using `make`):
```bash
g++ -std=c++11 -Wall -Wextra -Iinclude scr/*.cpp -o app
```

Run the application using the default `data/` folder:
```bash
./app
```

Run the application using a custom folder of test inputs:
```bash
./app testdata/
```

## Module
- **Utils (`Utils.h`, `Utils.cpp`)**: Trims spaces, tabs, and `\r`, provides case-insensitive string comparison, conversion to upper-case and checks whether facility ID is in the format 'F' + 3 digits.
- **DataLoader (`DataLoader.h`, `DataLoader.cpp`)**: Reads and processes the four text files one by one in sequence, skips empty lines and '#' comments, prints warnings with line number for invalid lines, and reports load statistics.
- **Facility (`Facility.h`, `Facility.cpp`)**: Provides the `Facility` struct and facilities related operations like viewing all facilities, searching by name or category, and displaying the category percentage report.
- **HashTable (`HashTable.h`, `HashTable.cpp`)**: Custom built hash table, which uses the facility ID as the key.
- **CampusGraph (`CampusGraph.h`, `CampusGraph.cpp`)**: An undirected graph representing the campus buildings, which allows adjacency list display, degree of nodes, BFS traversal to find if node is reachable or shortest distance between two buildings and the connectivity report.
- **DepartmentTree (`DepartmentTree.h`, `DepartmentTree.cpp`)**: General n-ary tree for department hierarchy allowing insertion, searching, and displaying department hierarchy, pre-order and post-order, level order traversals along with the statistics of the tree.
- **main.cpp**: Loads the data directory at startup and provides 18 option user menu.

## Hash Function, Collisions & Graph Design
* **Hash Function:** First we trim the facility ID and upper case all letters (so the ID F004 or f004 both map to the same slot). Then we loop through each character c in the normalized ID doing the calculation (hash * 31 + static_cast<unsigned char>(c)) % capacity using a default capacity of 11.
* **Collision Strategy:** We have implemented separate chaining using an array (vector) of HashNode* linked lists to allow for an unlimited number of facilities. Each time a newly accepted facility is inserted into a bucket that already contains a node, we increment the collision counter. Duplicate rejected facilities do not contribute to the total number of collisions.
* **Graph Representation:** Campus buildings and walkways are stored in the form of an unsorted, undirected, unweighted adjacency list, (buildingNames and adjList). The order of the buildings and their neighbors in the list is in the order in which the lists were read (not sorted), allowing for BFS traversal order and shortest-path tie-breaking to remain predictable.

## Input File Format
The application will load information about the campus from four different text files that reside in the designated data folder. Any comments (# symbols), empty lines, and Windows-style line breaks (\r) will be automatically removed.
- **`buildings.txt`** (Building names):
  ```text
  # BuildingName
  Library
  Student Union
  Science Building
  Engineering Building
  Business Building
  Gym
  Observatory
  ```

- **`connections.txt`** (Undirected walkway connections):
  ```text
  # BuildingA|BuildingB
  Library|Student Union
  Library|Business Building
  Student Union|Science Building
  Student Union|Gym
  Science Building|Engineering Building
  Business Building|Gym
  ```

- **`facilities.txt`** (Facility ID, Name, Building, Category):
  ```text
  # FacilityID|FacilityName|BuildingName|Category
  F001|Main Reading Room|Library|Library
  F002|Tutoring Center|Library|Tutoring Center
  F003|Student Services Office|Student Union|Student Services Office
  F004|Computer Lab A|Science Building|Computer Lab
  F005|Room 101|Engineering Building|Classroom
  ```

- **`departments.txt`** (Department Name, Parent Name):
  ```text
  # DepartmentName|ParentName
  University|NONE
  College of Engineering|University
  College of Science|University
  Computer Science|College of Engineering
  Electrical Engineering|College of Engineering
  ```
