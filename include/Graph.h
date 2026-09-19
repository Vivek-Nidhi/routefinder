#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <algorithm>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <limits>

/**
 * @brief Represents an undirected weighted connection from one vertex to another.
 */
class Edge {
private:
    std::string destination;
    double distance;

public:
    Edge(std::string dest = "", double dist = 0.0)
        : destination(std::move(dest)), distance(dist) {}

    const std::string& getDestination() const { return destination; }
    double getDistance() const { return distance; }

    void setDestination(const std::string& dest) { destination = dest; }
    void setDistance(double dist) { distance = dist; }
};

/**
 * @brief Graph class representing the road network using an Adjacency List.
 */
class Graph {
private:
    // Adjacency list storing locations and their connected roads
    std::unordered_map<std::string, std::vector<Edge>> adjacencyList;

    // Helper method for recursive DFS traversal
    void dfsHelper(const std::string& current,
                   std::unordered_set<std::string>& visited,
                   std::vector<std::string>& traversalOrder) const;

public:
    Graph() = default;

    // Vertex & Edge Management
    bool addLocation(const std::string& name);
    bool addRoad(const std::string& from, const std::string& to, double distance);
    bool removeRoad(const std::string& from, const std::string& to);
    bool locationExists(const std::string& name) const;
    bool roadExists(const std::string& from, const std::string& to) const;
    void clear();

    // Query methods
    std::vector<std::string> getLocations() const;
    const std::vector<Edge>& getNeighbors(const std::string& location) const;
    size_t getLocationCount() const;
    size_t getRoadCount() const;

    // Display methods
    void displayLocations() const;
    void displayGraph() const;

    // Algorithms
    /**
     * @brief Finds the shortest route between source and destination using Dijkstra's Algorithm.
     * @param source Starting location
     * @param destination Target location
     * @param path Vector to store reconstructed sequence of vertices
     * @param totalDistance Reference to store calculated total distance
     * @param visitedCount Reference to store the number of nodes processed by Dijkstra
     * @return true if a path was found, false otherwise
     */
    bool dijkstra(const std::string& source,
                  const std::string& destination,
                  std::vector<std::string>& path,
                  double& totalDistance,
                  int& visitedCount) const;

    /**
     * @brief Breadth-First Search (BFS) for traversal, reachability, and unweighted hop path.
     * @param source Starting location
     * @param destination Target location (optional/empty if only full traversal desired)
     * @param path Vector to store hop path if destination is reachable
     * @param traversalOrder Vector to store visit sequence
     * @return true if destination is reached (or reachable), false otherwise
     */
    bool bfs(const std::string& source,
             const std::string& destination,
             std::vector<std::string>& path,
             std::vector<std::string>& traversalOrder) const;

    /**
     * @brief Depth-First Search (DFS) for graph exploration and reachability.
     * @param start Starting location
     * @param traversalOrder Vector to store visit sequence
     */
    void dfs(const std::string& start, std::vector<std::string>& traversalOrder) const;

    // File Persistence
    bool saveGraph(const std::string& filename) const;
    bool loadGraph(const std::string& filename);
};

#endif // GRAPH_H
