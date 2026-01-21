#include "graph.h"
#include <iostream>
#include <queue>
#include <algorithm>

GardenGraphGenerator::GardenGraphGenerator(int rooms, float branching, float loopProb) 
    : roomCount(rooms), branchingFactor(branching), loopChance(loopProb),
      minWeight(1), maxWeight(5), startNode(0), goalNode(0) {
    
    if (roomCount < 2) roomCount = 2;
    
    // Initialize default room types
    roomTypes = {
        "Fountain", "Pathway", "BirdFeeder", "FlowerBed", 
        "Gazebo", "Pond", "Bench", "Arbor", "Statue", "HerbGarden"
    };
    
    // Initialize default names
    fountainNames = {"SunFountain", "MoonFountain", "StarFountain", "RainFountain"};
    pathwayNames = {"MainPath", "GardenPath", "StonePath", "HiddenPath"};
    birdfeedNames = {"SongbirdFeeder", "HummingbirdStation", "SquirrelFeeder"};
    
    // Initialize random number generator
    rng.seed(std::random_device{}());
}

void GardenGraphGenerator::generate() {
    nodes.clear();
    if (roomCount < 2) roomCount = 2;
    
    // Create rooms with different types - ensure no duplicates
    std::set<std::string> usedNames;
    for (int i = 0; i < roomCount; i++) {
        Node node;
        node.id = i;
        
        // Assign type based on probability distribution
        std::discrete_distribution<> typeDist({30, 40, 10, 10, 5, 5, 10, 5, 5, 10});
        
        int typeIndex = typeDist(rng);
        node.type = roomTypes[typeIndex];
        
        // Generate unique name
        std::string name;
        int attempts = 0;
        do {
            name = genNodeName(typeIndex, i + attempts);
            attempts++;
        } while (usedNames.count(name) && attempts < 10);
        
        node.name = name;
        usedNames.insert(name);
        
        nodes.push_back(node);
    }
    
    // Set start and goal
    startNode = 0;
    goalNode = roomCount - 1;
    
    if (startNode == goalNode && roomCount > 1) {
        goalNode = roomCount - 2;
    }
    
    // BFS-based connection
    genConnect();
    
    // Add some random loops based on probability
    addRandomLoops();
}

std::string GardenGraphGenerator::genNodeName(int typeIndex, int nodeId) {
    std::string typeName = roomTypes[typeIndex];
    
    if (typeName == "Fountain" && !fountainNames.empty()) {
        std::uniform_int_distribution<> nameDist(0, fountainNames.size() - 1);
        return fountainNames[nameDist(rng)] + "_" + std::to_string(nodeId);
    } else if (typeName == "Pathway" && !pathwayNames.empty()) {
        std::uniform_int_distribution<> nameDist(0, pathwayNames.size() - 1);
        return pathwayNames[nameDist(rng)] + "_" + std::to_string(nodeId);
    } else if (typeName == "BirdFeeder" && !birdfeedNames.empty()) {
        std::uniform_int_distribution<> nameDist(0, birdfeedNames.size() - 1);
        return birdfeedNames[nameDist(rng)] + "_" + std::to_string(nodeId);
    } else {
        return typeName + "_" + std::to_string(nodeId);
    }
}

void GardenGraphGenerator::connectNodes(int node1, int node2, int weight) {
    nodes[node1].connections[node2] = weight;
    nodes[node2].connections[node1] = weight;
}

bool GardenGraphGenerator::isValidConnection(int node1, int node2, 
                                           const std::set<std::pair<int, int>>& existingEdges) {
    return node1 != node2 && 
           !existingEdges.count({node1, node2}) && 
           !existingEdges.count({node2, node1});
}

int GardenGraphGenerator::selectTargetNode(int current, const std::set<std::pair<int, int>>& existingEdges) {
    std::vector<int> candidates;
    for (int j = 0; j < roomCount; j++) {
        if (isValidConnection(current, j, existingEdges)) {
            candidates.push_back(j);
        }
    }
    
    if (candidates.empty()) return -1;
    
    std::uniform_int_distribution<> nodeDist(0, candidates.size() - 1);
    return candidates[nodeDist(rng)];
}

void GardenGraphGenerator::genConnect() {
    std::vector<bool> visited(roomCount, false);
    std::queue<int> q;
    std::set<std::pair<int, int>> existingEdges;
    
    visited[startNode] = true;
    q.push(startNode);
    
    std::uniform_int_distribution<> branchDist(1, static_cast<int>(branchingFactor * 2));
    std::uniform_int_distribution<> weightDist(minWeight, maxWeight);
    
    // BFS to connect nodes
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        
        int connections = branchDist(rng);
        
        for (int i = 0; i < connections; i++) {
            int target = selectTargetNode(current, existingEdges);
            if (target == -1) break;
            
            int weight = weightDist(rng);
            connectNodes(current, target, weight);
            existingEdges.insert({current, target});
            
            if (!visited[target]) {
                visited[target] = true;
                q.push(target);
            }
        }
    }
    
    // Ensure all nodes are connected to the main graph
    for (int i = 0; i < roomCount; i++) {
        if (!visited[i]) {
            std::vector<int> visitedNodes;
            for (int j = 0; j < roomCount; j++) {
                if (visited[j] && j != i && isValidConnection(i, j, existingEdges)) {
                    visitedNodes.push_back(j);
                }
            }
            
            if (!visitedNodes.empty()) {
                std::uniform_int_distribution<> nodeDist(0, visitedNodes.size() - 1);
                int target = visitedNodes[nodeDist(rng)];
                
                int weight = weightDist(rng);
                connectNodes(i, target, weight);
                existingEdges.insert({i, target});
                visited[i] = true;
            }
        }
    }
}

void GardenGraphGenerator::addRandomLoops() {
    std::uniform_real_distribution<> probDist(0.0f, 1.0f);
    std::uniform_int_distribution<> weightDist(minWeight, maxWeight);
    
    // Create a set of existing edges for fast lookup
    std::set<std::pair<int, int>> existingEdges;
    for (int i = 0; i < roomCount; i++) {
        for (const auto& conn : nodes[i].connections) {
            if (i < conn.first) {
                existingEdges.insert({i, conn.first});
            }
        }
    }
    
    for (int i = 0; i < roomCount; i++) {
        for (int j = i + 1; j < roomCount; j++) {
            if (probDist(rng) < loopChance) {
                if (isValidConnection(i, j, existingEdges)) {
                    int weight = weightDist(rng);
                    connectNodes(i, j, weight);
                    existingEdges.insert({i, j});
                }
            }
        }
    }
}

void GardenGraphGenerator::printGraph() const {

    std::cout << "\nGARDEN LAYOUT (BFS Generation)\n";

    std::cout << "Parameters: " << roomCount << " rooms, branching " << branchingFactor 
            << ", loops " << loopChance << "\n";
    std::cout << "Start: [" << startNode << "] " << nodes[startNode].name 
            << " (" << nodes[startNode].type << ")\n";
    std::cout << "Goal: [" << goalNode << "] " << nodes[goalNode].name 
            << " (" << nodes[goalNode].type << ")\n\n";
    
    std::cout << "NODES AND CONNECTIONS (weights: " << minWeight << "-" << maxWeight << "):\n";
    for (const auto& node : nodes) {
        std::cout << "[" << node.id << "] " << node.name << " (" << node.type << ")\n";
        std::cout << "  Connections: ";
        
        if (node.connections.empty()) {
            std::cout << "None";
        } else {
            for (const auto& conn : node.connections) {
                std::cout << "-> [" << conn.first << "] " << nodes[conn.first].name 
                          << " (weight: " << conn.second << ") ";
            }
        }
        std::cout << "\n";
    }
    
    // Calculate and display graph metrics
    int totalEdges = 0;
    int totalWeight = 0;
    for (const auto& node : nodes) {
        totalEdges += node.connections.size();
        for (const auto& conn : node.connections) {
            totalWeight += conn.second;
        }
    }
    totalEdges /= 2; // Each edge counted twice
    
    std::cout << "\nGRAPH METRICS:\n";
    std::cout << "Total nodes: " << roomCount << "\n";
    std::cout << "Total edges: " << totalEdges << "\n";
    std::cout << "Average degree: " << (totalEdges * 2.0 / roomCount) << "\n";
    std::cout << "Total weight: " << totalWeight << "\n";
    std::cout << "Average weight: " << (totalEdges > 0 ? totalWeight / (double)totalEdges : 0) << "\n";
}

void GardenGraphGenerator::setRoomTypes(const std::vector<std::string>& newTypes) {
    roomTypes = newTypes;
}

void GardenGraphGenerator::setFountainNames(const std::vector<std::string>& names) {
    fountainNames = names;
}

void GardenGraphGenerator::setPathwayNames(const std::vector<std::string>& names) {
    pathwayNames = names;
}

void GardenGraphGenerator::setBirdfeedNames(const std::vector<std::string>& names) {
    birdfeedNames = names;
}

void GardenGraphGenerator::setParameters(int rooms, float branching, float loops) {
    roomCount = rooms;
    branchingFactor = branching;
    loopChance = loops;
    if (roomCount < 2) roomCount = 2;
}

void GardenGraphGenerator::setWeightRange(int min, int max) {
    minWeight = min;
    maxWeight = max;
    if (minWeight < 1) minWeight = 1;
    if (maxWeight < minWeight) maxWeight = minWeight;
}