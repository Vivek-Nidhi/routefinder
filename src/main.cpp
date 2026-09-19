#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <sstream>
#include "Graph.h"

// ==========================================
// Helper Utility Functions for Clean Input
// ==========================================

std::string trim(const std::string& s) {
    auto start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    auto end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::string readString(const std::string& prompt) {
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    return trim(input);
}

int readInteger(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return 0; // EOF fallback
        }
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        try {
            size_t idx = 0;
            int value = std::stoi(line, &idx);
            if (idx == line.size()) {
                return value;
            }
        } catch (...) {
            // Fall through to error
        }
        std::cout << "[!] Invalid input. Please enter a valid number.\n";
    }
}

double readDouble(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return -1.0;
        }
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        try {
            size_t idx = 0;
            double value = std::stod(line, &idx);
            if (idx == line.size() && value > 0.0) {
                return value;
            }
            std::cout << "[!] Distance must be a positive number (> 0).\n";
        } catch (...) {
            std::cout << "[!] Invalid number format. Please enter a valid decimal number.\n";
        }
    }
}

void printHeader() {
    std::cout << "========================================\n";
    std::cout << "        C++ ROUTE FINDER SYSTEM         \n";
    std::cout << "========================================\n";
}

void printMenu() {
    std::cout << "----------------------------------------\n";
    std::cout << "  1. Display Locations\n";
    std::cout << "  2. Display Road Network\n";
    std::cout << "  3. Find Shortest Route (Dijkstra)\n";
    std::cout << "  4. BFS Traversal & Reachability\n";
    std::cout << "  5. DFS Traversal (Exploration)\n";
    std::cout << "  6. Add Location\n";
    std::cout << "  7. Add Road\n";
    std::cout << "  8. Remove Road\n";
    std::cout << "  9. Save Map\n";
    std::cout << " 10. Load Map\n";
    std::cout << "  0. Exit\n";
    std::cout << "----------------------------------------\n";
}

void handleFindShortestRoute(const Graph& graph) {
    if (graph.getLocationCount() == 0) {
        std::cout << "[!] Map is currently empty. Please load or add locations first.\n";
        return;
    }

    std::cout << "\n--- Find Shortest Route (Dijkstra's Algorithm) ---\n";
    std::string source = readString("Enter source: ");
    if (source.empty() || !graph.locationExists(source)) {
        std::cout << "[!] Error: Source location '" << source << "' does not exist in the map.\n";
        return;
    }

    std::string destination = readString("Enter destination: ");
    if (destination.empty() || !graph.locationExists(destination)) {
        std::cout << "[!] Error: Destination location '" << destination << "' does not exist in the map.\n";
        return;
    }

    if (source == destination) {
        std::cout << "\nSource and destination are the same ('" << source << "').\n";
        std::cout << "Total Distance: 0.0 km (0 hops needed)\n";
        return;
    }

    std::vector<std::string> path;
    double totalDistance = 0.0;
    int visitedCount = 0;

    bool found = graph.dijkstra(source, destination, path, totalDistance, visitedCount);

    if (!found || path.empty()) {
        std::cout << "\n[X] No route exists between '" << source << "' and '" << destination << "'.\n";
    } else {
        std::cout << "\n========================================\n";
        std::cout << "Source: " << source << "\n";
        std::cout << "Destination: " << destination << "\n\n";
        std::cout << "Shortest Route:\n\n";

        for (size_t i = 0; i < path.size(); ++i) {
            std::cout << path[i] << "\n";
            if (i + 1 < path.size()) {
                std::cout << "   \xE2\x86\x93\n"; // Unicode arrow ↓ (or fallback)
            }
        }

        std::cout << "\nTotal Distance: " << std::fixed << std::setprecision(1)
                  << totalDistance << " km\n";
        std::cout << "Locations Visited in Calculation: " << visitedCount << "\n";
        std::cout << "Total Stops: " << path.size() << "\n";
        std::cout << "========================================\n";
    }
}

void handleBFS(const Graph& graph) {
    if (graph.getLocationCount() == 0) {
        std::cout << "[!] Map is empty.\n";
        return;
    }

    std::cout << "\n--- Breadth-First Search (BFS) Traversal ---\n";
    std::string source = readString("Enter starting location: ");
    if (!graph.locationExists(source)) {
        std::cout << "[!] Error: Location '" << source << "' not found.\n";
        return;
    }

    std::string destination = readString("Enter target location (press Enter for full traversal): ");
    if (!destination.empty() && !graph.locationExists(destination)) {
        std::cout << "[!] Error: Target location '" << destination << "' not found.\n";
        return;
    }

    std::vector<std::string> path;
    std::vector<std::string> traversal;
    bool reached = graph.bfs(source, destination, path, traversal);

    std::cout << "\nBFS Visit Order from '" << source << "':\n";
    for (size_t i = 0; i < traversal.size(); ++i) {
        std::cout << (i + 1) << ". " << traversal[i] << "\n";
    }

    if (!destination.empty()) {
        if (reached && !path.empty()) {
            std::cout << "\nUnweighted Shortest Path (minimum hops) to '" << destination << "':\n";
            for (size_t i = 0; i < path.size(); ++i) {
                std::cout << path[i];
                if (i + 1 < path.size()) std::cout << " -> ";
            }
            std::cout << " (" << (path.size() - 1) << " hops)\n";
        } else {
            std::cout << "\n[X] Destination '" << destination << "' is unreachable from '" << source << "'.\n";
        }
    }
}

void handleDFS(const Graph& graph) {
    if (graph.getLocationCount() == 0) {
        std::cout << "[!] Map is empty.\n";
        return;
    }

    std::cout << "\n--- Depth-First Search (DFS) Traversal ---\n";
    std::string start = readString("Enter starting location: ");
    if (!graph.locationExists(start)) {
        std::cout << "[!] Error: Location '" << start << "' not found.\n";
        return;
    }

    std::vector<std::string> traversal;
    graph.dfs(start, traversal);

    std::cout << "\nDFS Visit Order from '" << start << "':\n";
    for (size_t i = 0; i < traversal.size(); ++i) {
        std::cout << (i + 1) << ". " << traversal[i] << "\n";
    }
    std::cout << "Total Reachable Locations: " << traversal.size() << "\n";
}

void handleAddLocation(Graph& graph) {
    std::cout << "\n--- Add Location ---\n";
    std::string name = readString("Enter new location name: ");
    if (name.empty()) {
        std::cout << "[!] Location name cannot be empty.\n";
        return;
    }

    if (graph.addLocation(name)) {
        std::cout << "[+] Location '" << name << "' added successfully.\n";
    } else {
        std::cout << "[!] Location '" << name << "' already exists in the map.\n";
    }
}

void handleAddRoad(Graph& graph) {
    std::cout << "\n--- Add Road ---\n";
    std::string from = readString("Enter first location: ");
    if (from.empty()) {
        std::cout << "[!] Location name cannot be empty.\n";
        return;
    }

    std::string to = readString("Enter second location: ");
    if (to.empty()) {
        std::cout << "[!] Location name cannot be empty.\n";
        return;
    }

    if (from == to) {
        std::cout << "[!] Cannot create a road connecting a location to itself.\n";
        return;
    }

    if (graph.roadExists(from, to)) {
        std::cout << "[!] A road already exists between '" << from << "' and '" << to << "'.\n";
        return;
    }

    double dist = readDouble("Enter distance (km): ");
    if (dist <= 0.0) {
        return;
    }

    if (graph.addRoad(from, to, dist)) {
        std::cout << "[+] Road successfully added: " << from << " <---- "
                  << std::fixed << std::setprecision(1) << dist << " km ----> " << to << "\n";
    } else {
        std::cout << "[!] Failed to add road. Please check inputs.\n";
    }
}

void handleRemoveRoad(Graph& graph) {
    std::cout << "\n--- Remove Road ---\n";
    std::string from = readString("Enter first location: ");
    std::string to = readString("Enter second location: ");

    if (from.empty() || to.empty()) {
        std::cout << "[!] Location names cannot be empty.\n";
        return;
    }

    if (graph.removeRoad(from, to)) {
        std::cout << "[+] Road between '" << from << "' and '" << to << "' removed successfully.\n";
    } else {
        std::cout << "[!] No road found between '" << from << "' and '" << to << "'.\n";
    }
}

void handleSaveMap(const Graph& graph) {
    std::cout << "\n--- Save Map ---\n";
    std::string filename = readString("Enter filename to save [default: data/map.txt]: ");
    if (filename.empty()) {
        filename = "data/map.txt";
    }

    if (graph.saveGraph(filename)) {
        std::cout << "[+] Map successfully saved to '" << filename << "'.\n";
    } else {
        std::cout << "[!] Failed to save map to file '" << filename << "'.\n";
    }
}

void handleLoadMap(Graph& graph) {
    std::cout << "\n--- Load Map ---\n";
    std::string filename = readString("Enter filename to load [default: data/map.txt]: ");
    if (filename.empty()) {
        filename = "data/map.txt";
    }

    if (graph.loadGraph(filename)) {
        std::cout << "[+] Map successfully loaded from '" << filename << "'.\n";
        std::cout << "    Locations: " << graph.getLocationCount()
                  << ", Roads: " << graph.getRoadCount() << "\n";
    } else {
        std::cout << "[!] Failed to load map from file '" << filename << "'.\n";
    }
}

int main() {
    // Set standard fast I/O
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Graph graph;
    printHeader();

    // Attempt to load default map on startup
    if (graph.loadGraph("data/map.txt")) {
        std::cout << "[+] Loaded default map data ("
                  << graph.getLocationCount() << " locations, "
                  << graph.getRoadCount() << " roads).\n\n";
    } else {
        std::cout << "[*] Starting with an empty map. Use option 10 or 6/7 to add locations.\n\n";
    }

    bool running = true;
    while (running) {
        printMenu();
        int choice = readInteger("Enter your choice: ");

        switch (choice) {
            case 1:
                graph.displayLocations();
                break;
            case 2:
                graph.displayGraph();
                break;
            case 3:
                handleFindShortestRoute(graph);
                break;
            case 4:
                handleBFS(graph);
                break;
            case 5:
                handleDFS(graph);
                break;
            case 6:
                handleAddLocation(graph);
                break;
            case 7:
                handleAddRoad(graph);
                break;
            case 8:
                handleRemoveRoad(graph);
                break;
            case 9:
                handleSaveMap(graph);
                break;
            case 10:
                handleLoadMap(graph);
                break;
            case 0:
                std::cout << "\nThank you for using C++ Route Finder. Goodbye!\n";
                running = false;
                break;
            default:
                std::cout << "[!] Invalid choice! Please select an option between 0 and 10.\n";
                break;
        }
    }

    return 0;
}
