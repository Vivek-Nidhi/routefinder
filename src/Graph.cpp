#include "Graph.h"

// ==========================================
// Vertex & Edge Management
// ==========================================

bool Graph::addLocation(const std::string& name) {
    if (name.empty()) {
        return false;
    }
    // If location already exists, do not add duplicate
    if (adjacencyList.find(name) != adjacencyList.end()) {
        return false;
    }
    // Initialize vertex with an empty adjacency list
    adjacencyList[name] = std::vector<Edge>();
    return true;
}

bool Graph::locationExists(const std::string& name) const {
    return adjacencyList.find(name) != adjacencyList.end();
}

bool Graph::roadExists(const std::string& from, const std::string& to) const {
    auto it = adjacencyList.find(from);
    if (it == adjacencyList.end()) {
        return false;
    }
    for (const auto& edge : it->second) {
        if (edge.getDestination() == to) {
            return true;
        }
    }
    return false;
}

bool Graph::addRoad(const std::string& from, const std::string& to, double distance) {
    // Validate inputs
    if (distance <= 0.0) {
        return false;
    }
    if (from.empty() || to.empty() || from == to) {
        return false;
    }

    // Auto-create locations if they do not already exist
    if (!locationExists(from)) {
        addLocation(from);
    }
    if (!locationExists(to)) {
        addLocation(to);
    }

    // Check if road already exists
    if (roadExists(from, to)) {
        return false;
    }

    // Add bidirectional (undirected) road
    adjacencyList[from].emplace_back(to, distance);
    adjacencyList[to].emplace_back(from, distance);
    return true;
}

bool Graph::removeRoad(const std::string& from, const std::string& to) {
    if (!locationExists(from) || !locationExists(to)) {
        return false;
    }

    bool removedFrom = false;
    auto& fromEdges = adjacencyList[from];
    for (auto it = fromEdges.begin(); it != fromEdges.end(); ++it) {
        if (it->getDestination() == to) {
            fromEdges.erase(it);
            removedFrom = true;
            break;
        }
    }

    bool removedTo = false;
    auto& toEdges = adjacencyList[to];
    for (auto it = toEdges.begin(); it != toEdges.end(); ++it) {
        if (it->getDestination() == from) {
            toEdges.erase(it);
            removedTo = true;
            break;
        }
    }

    return removedFrom || removedTo;
}

void Graph::clear() {
    adjacencyList.clear();
}

// ==========================================
// Query & Display Methods
// ==========================================

std::vector<std::string> Graph::getLocations() const {
    std::vector<std::string> locations;
    locations.reserve(adjacencyList.size());
    for (const auto& pair : adjacencyList) {
        locations.push_back(pair.first);
    }
    std::sort(locations.begin(), locations.end());
    return locations;
}

const std::vector<Edge>& Graph::getNeighbors(const std::string& location) const {
    static const std::vector<Edge> emptyVector;
    auto it = adjacencyList.find(location);
    if (it != adjacencyList.end()) {
        return it->second;
    }
    return emptyVector;
}

size_t Graph::getLocationCount() const {
    return adjacencyList.size();
}

size_t Graph::getRoadCount() const {
    size_t totalDirectedEdges = 0;
    for (const auto& pair : adjacencyList) {
        totalDirectedEdges += pair.second.size();
    }
    return totalDirectedEdges / 2;
}

void Graph::displayLocations() const {
    auto locations = getLocations();
    if (locations.empty()) {
        std::cout << "\nNo locations available in the map.\n";
        return;
    }

    std::cout << "\n========================================\n";
    std::cout << "          AVAILABLE LOCATIONS           \n";
    std::cout << "========================================\n";
    for (size_t i = 0; i < locations.size(); ++i) {
        std::cout << std::setw(3) << (i + 1) << ". " << locations[i] << "\n";
    }
    std::cout << "----------------------------------------\n";
    std::cout << "Total Locations: " << locations.size() << "\n\n";
}

void Graph::displayGraph() const {
    auto locations = getLocations();
    if (locations.empty()) {
        std::cout << "\nRoad network is currently empty.\n";
        return;
    }

    std::cout << "\n========================================\n";
    std::cout << "         ROAD NETWORK (ADJACENCY)       \n";
    std::cout << "========================================\n";

    for (const auto& loc : locations) {
        std::cout << loc << ":\n";
        const auto& edges = adjacencyList.at(loc);
        if (edges.empty()) {
            std::cout << "    (No connected roads - isolated location)\n";
        } else {
            // Sort edges alphabetically by destination for clean display
            std::vector<Edge> sortedEdges = edges;
            std::sort(sortedEdges.begin(), sortedEdges.end(),
                      [](const Edge& a, const Edge& b) {
                          return a.getDestination() < b.getDestination();
                      });
            for (const auto& edge : sortedEdges) {
                std::cout << "    -> " << edge.getDestination()
                          << " (" << std::fixed << std::setprecision(1)
                          << edge.getDistance() << " km)\n";
            }
        }
        std::cout << "\n";
    }
    std::cout << "----------------------------------------\n";
    std::cout << "Summary: " << getLocationCount() << " Locations, "
              << getRoadCount() << " Roads\n\n";
}

// ==========================================
// Algorithms
// ==========================================

bool Graph::dijkstra(const std::string& source,
                     const std::string& destination,
                     std::vector<std::string>& path,
                     double& totalDistance,
                     int& visitedCount) const {
    path.clear();
    totalDistance = 0.0;
    visitedCount = 0;

    if (!locationExists(source) || !locationExists(destination)) {
        return false;
    }

    if (source == destination) {
        path.push_back(source);
        totalDistance = 0.0;
        visitedCount = 1;
        return true;
    }

    // Distances map initialized to infinity
    std::unordered_map<std::string, double> dist;
    std::unordered_map<std::string, std::string> parent;
    std::unordered_set<std::string> visited;

    for (const auto& pair : adjacencyList) {
        dist[pair.first] = std::numeric_limits<double>::infinity();
    }
    dist[source] = 0.0;

    // Min-Priority Queue storing pairs of (distance, vertex_name)
    typedef std::pair<double, std::string> DistNodePair;
    std::priority_queue<DistNodePair, std::vector<DistNodePair>, std::greater<DistNodePair>> pq;

    pq.push({0.0, source});

    while (!pq.empty()) {
        auto topPair = pq.top();
        double currentDist = topPair.first;
        std::string u = topPair.second;
        pq.pop();

        // Skip if already finalized
        if (visited.find(u) != visited.end()) {
            continue;
        }

        visited.insert(u);
        visitedCount++;

        // Early exit optimization once destination is settled
        if (u == destination) {
            break;
        }

        // Relaxation step for all outgoing edges
        auto it = adjacencyList.find(u);
        if (it != adjacencyList.end()) {
            for (const auto& edge : it->second) {
                const std::string& v = edge.getDestination();
                double weight = edge.getDistance();

                if (visited.find(v) == visited.end() && currentDist + weight < dist[v]) {
                    dist[v] = currentDist + weight;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
    }

    // Destination unreachable
    if (dist[destination] == std::numeric_limits<double>::infinity()) {
        return false;
    }

    totalDistance = dist[destination];

    // Reconstruct shortest path by following parent pointers
    std::string curr = destination;
    while (!curr.empty()) {
        path.push_back(curr);
        if (curr == source) {
            break;
        }
        auto pIt = parent.find(curr);
        if (pIt != parent.end()) {
            curr = pIt->second;
        } else {
            break;
        }
    }
    std::reverse(path.begin(), path.end());
    return true;
}

bool Graph::bfs(const std::string& source,
                const std::string& destination,
                std::vector<std::string>& path,
                std::vector<std::string>& traversalOrder) const {
    path.clear();
    traversalOrder.clear();

    if (!locationExists(source)) {
        return false;
    }

    std::queue<std::string> q;
    std::unordered_set<std::string> visited;
    std::unordered_map<std::string, std::string> parent;

    q.push(source);
    visited.insert(source);

    bool destFound = false;

    while (!q.empty()) {
        std::string u = q.front();
        q.pop();
        traversalOrder.push_back(u);

        if (!destination.empty() && u == destination) {
            destFound = true;
        }

        auto it = adjacencyList.find(u);
        if (it != adjacencyList.end()) {
            // Sort neighbors for deterministic traversal
            std::vector<Edge> neighbors = it->second;
            std::sort(neighbors.begin(), neighbors.end(),
                      [](const Edge& a, const Edge& b) {
                          return a.getDestination() < b.getDestination();
                      });

            for (const auto& edge : neighbors) {
                const std::string& v = edge.getDestination();
                if (visited.find(v) == visited.end()) {
                    visited.insert(v);
                    parent[v] = u;
                    q.push(v);
                }
            }
        }
    }

    if (!destination.empty()) {
        if (!destFound && visited.find(destination) == visited.end()) {
            return false;
        }
        // Reconstruct hop path
        std::string curr = destination;
        while (!curr.empty()) {
            path.push_back(curr);
            if (curr == source) break;
            auto pIt = parent.find(curr);
            if (pIt != parent.end()) {
                curr = pIt->second;
            } else {
                break;
            }
        }
        std::reverse(path.begin(), path.end());
        return true;
    }

    return true;
}

void Graph::dfsHelper(const std::string& current,
                      std::unordered_set<std::string>& visited,
                      std::vector<std::string>& traversalOrder) const {
    visited.insert(current);
    traversalOrder.push_back(current);

    auto it = adjacencyList.find(current);
    if (it != adjacencyList.end()) {
        std::vector<Edge> neighbors = it->second;
        std::sort(neighbors.begin(), neighbors.end(),
                  [](const Edge& a, const Edge& b) {
                      return a.getDestination() < b.getDestination();
                  });

        for (const auto& edge : neighbors) {
            const std::string& v = edge.getDestination();
            if (visited.find(v) == visited.end()) {
                dfsHelper(v, visited, traversalOrder);
            }
        }
    }
}

void Graph::dfs(const std::string& start, std::vector<std::string>& traversalOrder) const {
    traversalOrder.clear();
    if (!locationExists(start)) {
        return;
    }
    std::unordered_set<std::string> visited;
    dfsHelper(start, visited, traversalOrder);
}

// ==========================================
// File Persistence
// ==========================================

bool Graph::saveGraph(const std::string& filename) const {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        return false;
    }

    outFile << "# RouteFinder Map File\n";
    outFile << "# Format:\n";
    outFile << "# [LOCATIONS]\n";
    outFile << "# LocationName\n";
    outFile << "# [ROADS]\n";
    outFile << "# LocationA|LocationB|Distance\n\n";

    outFile << "[LOCATIONS]\n";
    auto locations = getLocations();
    for (const auto& loc : locations) {
        outFile << loc << "\n";
    }

    outFile << "\n[ROADS]\n";
    std::unordered_set<std::string> writtenEdges;
    for (const auto& loc : locations) {
        const auto& edges = adjacencyList.at(loc);
        for (const auto& edge : edges) {
            std::string dest = edge.getDestination();
            // Create an undirected key to prevent duplicate saving
            std::string edgeKey = (loc < dest) ? (loc + "|" + dest) : (dest + "|" + loc);
            if (writtenEdges.find(edgeKey) == writtenEdges.end()) {
                writtenEdges.insert(edgeKey);
                outFile << loc << "|" << dest << "|" << std::fixed << std::setprecision(2) << edge.getDistance() << "\n";
            }
        }
    }

    outFile.close();
    return true;
}

bool Graph::loadGraph(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        return false;
    }

    clear();
    std::string line;
    bool isFirstLine = true;

    while (std::getline(inFile, line)) {
        // Strip UTF-8 BOM on first line if present
        if (isFirstLine) {
            isFirstLine = false;
            if (line.size() >= 3 &&
                static_cast<unsigned char>(line[0]) == 0xEF &&
                static_cast<unsigned char>(line[1]) == 0xBB &&
                static_cast<unsigned char>(line[2]) == 0xBF) {
                line = line.substr(3);
            }
        }

        // Trim carriage return if file has CRLF
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        // Trim leading and trailing whitespace
        size_t first = line.find_first_not_of(" \t");
        if (first == std::string::npos) {
            continue; // Empty line
        }
        size_t last = line.find_last_not_of(" \t");
        line = line.substr(first, (last - first + 1));

        // Skip comments or section headers
        if (line.empty() || line[0] == '#' || line[0] == '[') {
            continue;
        }

        // Parse line with pipe delimiters
        std::stringstream ss(line);
        std::string part1, part2, part3;

        if (std::getline(ss, part1, '|')) {
            if (std::getline(ss, part2, '|')) {
                if (std::getline(ss, part3, '|')) {
                    // Road entry: from|to|distance
                    try {
                        double dist = std::stod(part3);
                        addRoad(part1, part2, dist);
                    } catch (...) {
                        // Ignore malformed numbers
                    }
                }
            } else {
                // Standalone location entry
                addLocation(part1);
            }
        }
    }

    inFile.close();
    return true;
}
