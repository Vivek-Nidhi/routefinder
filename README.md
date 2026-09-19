# C++ Route Finder — Graph-Based Navigation System

A high-performance, object-oriented **C++ Route Finder** console application that models a city or campus road network as a weighted undirected graph. The application demonstrates core Data Structures and Algorithms (DSA), shortest-path calculation, graph traversals, Object-Oriented Programming (OOP), and file persistence.

---

## 📌 Table of Contents

- [Overview](#overview)
- [Key Features](#key-features)
- [Project Architecture](#project-architecture)
- [Data Structures & Graph Representation](#data-structures--graph-representation)
- [Algorithms Explained](#algorithms-explained)
- [Complexity Analysis](#complexity-analysis)
- [Object-Oriented Design](#object-oriented-design)
- [Project Structure](#project-structure)
- [Building and Running](#building-and-running)
- [Sample Usage & Terminal Output](#sample-usage--terminal-output)
- [Sample Map Dataset](#sample-map-dataset)
- [Future Improvements](#future-improvements)

---

## 🚀 Overview

The **C++ Route Finder** simulates a campus and city transportation network where locations (buildings, landmarks, stations) are represented as graph **vertices**, and the roads connecting them are represented as **weighted undirected edges** (with weights representing distance in kilometers).

The primary focus is on educational clarity, robust error handling, standard C++17 STL utilization without external dependencies, and clear separation of concerns.

---

## ✨ Key Features

1. **Shortest Route Calculation (Dijkstra's Algorithm)**: Finds the shortest path between any two locations using a Min-Priority Queue and reconstructs the full path sequence.
2. **Hop-Based Route & Reachability (BFS)**: Computes the minimum number of road hops (unweighted path) and demonstrates level-order discovery.
3. **Graph Exploration (DFS)**: Performs depth-first exploration to determine reachability and connected components.
4. **Interactive Network Management**:
   - Add new locations / vertices (with duplicate detection).
   - Add two-way roads with distance validation.
   - Remove roads dynamically from both adjacency lists.
5. **Full File Persistence**:
   - Save custom graphs to text files (`[LOCATIONS]` and `[ROADS]` format).
   - Automatically load the default map on launch or load custom map files on demand.
6. **Graceful Error Handling**:
   - Prevents invalid numeric inputs, negative/zero distances, duplicate locations/roads, self-loops, and disconnected route queries from crashing the application.

---

## 🏗 Project Architecture

```
RouteFinderCpp/
│
├── include/
│   └── Graph.h             # Class declarations for Edge and Graph
│
├── src/
│   ├── Graph.cpp           # Implementation of Graph methods & algorithms
│   └── main.cpp            # Console UI, menu controller, input handling
│
├── data/
│   └── map.txt             # Default campus/city network dataset (12 nodes, 18 edges)
│
├── CMakeLists.txt          # Modern CMake build configuration
├── .gitignore              # Git ignore rules for build artifacts & IDE files
└── README.md               # Complete project documentation
```

---

## 📊 Data Structures & Graph Representation

The system implements an **Adjacency List** using standard C++ STL containers:

* `std::unordered_map<std::string, std::vector<Edge>>`: Maps each location name to its list of adjacent outgoing edges. Provides $O(1)$ average-time vertex lookup.
* `Edge` class: Encapsulates `destination` (`std::string`) and `distance` (`double`).
* `std::priority_queue<std::pair<double, std::string>, ..., std::greater<...>>`: Min-heap priority queue used in Dijkstra's algorithm to always expand the unvisited vertex with the smallest provisional distance.
* `std::queue<std::string>`: FIFO queue for Breadth-First Search (BFS).
* `std::unordered_set<std::string>`: Fast $O(1)$ lookup for visited vertices during traversals.
* `std::unordered_map<std::string, std::string>`: Predecessor (parent) mapping for backtrack path reconstruction.

---

## 🧠 Algorithms Explained

### 1. Dijkstra's Shortest Path Algorithm
* **Purpose**: Finds the globally optimal route with minimum total distance across positive weighted edges.
* **Mechanism**:
  1. Sets initial distances to $\infty$, source distance to $0.0$.
  2. Pushes `(0.0, source)` into a min-priority queue.
  3. Extracts the minimum distance vertex $u$. If already finalized, skips it.
  4. Relaxes all adjacent edges $(u, v)$ with weight $w$:
     $$\text{if } \text{dist}[u] + w < \text{dist}[v] \implies \text{dist}[v] = \text{dist}[u] + w, \quad \text{parent}[v] = u$$
  5. Backtracks from `destination` to `source` via `parent` map and reverses the sequence to yield the step-by-step route.

### 2. Breadth-First Search (BFS)
* **Purpose**: Explores the graph level by level.
* **Property**: Finds the shortest path in terms of **number of hops (unweighted shortest path)** and verifies network reachability.

### 3. Depth-First Search (DFS)
* **Purpose**: Explores as deep as possible along each branch before backtracking.
* **Property**: Useful for full graph exploration, detecting isolated subgraphs, and reachability. Does **not** guarantee shortest weighted or unweighted path.

---

## ⏱ Complexity Analysis

| Algorithm | Time Complexity | Space Complexity | Description / STL Components |
| :--- | :--- | :--- | :--- |
| **Dijkstra's Algorithm** | $\mathcal{O}((V + E) \log V)$ | $\mathcal{O}(V + E)$ | Min-Priority Queue (`std::priority_queue`) + Adjacency List |
| **Breadth-First Search (BFS)** | $\mathcal{O}(V + E)$ | $\mathcal{O}(V)$ | Queue (`std::queue`) + Visited Set (`std::unordered_set`) |
| **Depth-First Search (DFS)** | $\mathcal{O}(V + E)$ | $\mathcal{O}(V)$ | Recursion Stack / Visited Set |
| **Add / Remove Road** | $\mathcal{O}(\text{deg}(V))$ | $\mathcal{O}(1)$ | Hash Map lookup + vector iteration |
| **Save / Load Graph** | $\mathcal{O}(V + E)$ | $\mathcal{O}(V + E)$ | File I/O stream parsing (`fstream`, `sstream`) |

*Where $V$ is the number of locations (vertices) and $E$ is the number of roads (edges).*

---

## 🏛 Object-Oriented Design

The codebase strictly adheres to OOP principles:

* **Encapsulation**: Private member variables (such as `adjacencyList` in `Graph` and `destination`/`distance` in `Edge`) with public accessors and mutators.
* **Abstraction**: High-level public APIs (`dijkstra`, `bfs`, `dfs`, `saveGraph`, `loadGraph`) hide the internal min-heap priority queue and file-parsing complexities.
* **Separation of Concerns**: Graph algorithmic logic is decoupled from terminal presentation and menu input handling.

---

## 🛠 Building and Running

### Prerequisites
* C++17 compatible compiler (e.g., `g++` 7.0+, `clang++` 5.0+, or MSVC 2017+)
* Optional: CMake 3.10+

### Option A: Compile directly with g++ (Recommended for Students)

#### On Windows (PowerShell / Command Prompt):
```powershell
g++ -std=c++17 -Wall -Wextra src/main.cpp src/Graph.cpp -Iinclude -o routefinder.exe
.\routefinder.exe
```

#### On Linux / macOS:
```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp src/Graph.cpp -Iinclude -o routefinder
./routefinder
```

### Option B: Build with CMake

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

Run the resulting binary:
* Windows: `.\Debug\routefinder.exe` or `.\routefinder.exe`
* Linux / macOS: `./routefinder`

---

## 💻 Sample Usage & Terminal Output

### Main Menu
```text
========================================
        C++ ROUTE FINDER SYSTEM         
========================================
[+] Loaded default map data (12 locations, 18 roads).

----------------------------------------
  1. Display Locations
  2. Display Road Network
  3. Find Shortest Route (Dijkstra)
  4. BFS Traversal & Reachability
  5. DFS Traversal (Exploration)
  6. Add Location
  7. Add Road
  8. Remove Road
  9. Save Map
 10. Load Map
  0. Exit
----------------------------------------
Enter your choice: 
```

### Finding Shortest Route (Dijkstra)
```text
--- Find Shortest Route (Dijkstra's Algorithm) ---
Enter source: College Main Building
Enter destination: Railway Station

========================================
Source: College Main Building
Destination: Railway Station

Shortest Route:

College Main Building
   ↓
Main Gate
   ↓
Central Market
   ↓
Railway Station

Total Distance: 6.8 km
Locations Visited in Calculation: 12
Total Stops: 4
========================================
```

### Displaying Road Network
```text
========================================
         ROAD NETWORK (ADJACENCY)       
========================================
College Main Building:
    -> Auditorium (0.8 km)
    -> Central Library (2.5 km)
    -> Main Gate (1.2 km)
    -> Tech Hostel (3.0 km)

Central Library:
    -> College Main Building (2.5 km)
    -> Innovation Hub (1.8 km)
    -> Student Canteen (1.5 km)

Main Gate:
    -> Bus Terminal (3.5 km)
    -> Central Market (2.4 km)
    -> College Main Building (1.2 km)

...
----------------------------------------
Summary: 12 Locations, 18 Roads
```

---

## 🗺 Sample Map Dataset (`data/map.txt`)

The project includes a campus and city network containing 12 locations and 18 connections:

```text
[LOCATIONS]
College Main Building
Central Library
Tech Hostel
Student Canteen
Main Gate
City Hospital
Central Market
Railway Station
Bus Terminal
Sports Complex
Innovation Hub
Auditorium

[ROADS]
College Main Building|Central Library|2.50
College Main Building|Tech Hostel|3.00
College Main Building|Main Gate|1.20
College Main Building|Auditorium|0.80
Central Library|Student Canteen|1.50
Central Library|Innovation Hub|1.80
Tech Hostel|Student Canteen|2.00
Tech Hostel|Sports Complex|2.20
Student Canteen|Auditorium|1.10
Main Gate|Central Market|2.40
Main Gate|Bus Terminal|3.50
City Hospital|Central Market|1.70
City Hospital|Railway Station|2.80
City Hospital|Bus Terminal|1.90
Central Market|Railway Station|3.20
Bus Terminal|Railway Station|2.10
Sports Complex|Innovation Hub|2.60
Innovation Hub|Auditorium|1.40
```

---

## 🔮 Future Improvements

Potential enhancements that can be built on top of this foundation:
* **A\* Search Algorithm**: Incorporate Euclidean coordinates as heuristics for faster targeted search.
* **Traffic Factors & Dynamic Edge Weights**: Simulate peak-hour traffic multipliers.
* **Multi-Modal Transit**: Model walking, cycling, and bus lines with transfer penalties.
* **Graphical User Interface (GUI)**: Implement a lightweight graphical frontend (e.g., SFML, Qt, or ImGui) to visually render the network nodes and animated shortest path highlights.
* **Time-Based Optimization**: Calculate travel time based on speed limits rather than pure physical distance.

---

## 📄 License
This project is open-source and intended for academic, educational, and learning purposes.
