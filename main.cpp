#include "graph.h"
#include <iostream>
#include <fstream>

void writeGraphToFile(const GardenGraphGenerator& generator, std::ofstream& file, const std::string& testName) {
    const auto& nodes = generator.getNodes();
    int startNode = generator.getStartNode();
    int goalNode = generator.getGoalNode();
    int roomCount = nodes.size();
    
    file << "GARDEN LAYOUT (BFS Generation)\n";
    
    // print to console
    std::cout << "\n" << testName << "\n";
    
    file << "Total rooms: " << roomCount << "\n";
    file << "Start: [" << startNode << "] " << nodes[startNode].name 
         << " (" << nodes[startNode].type << ")\n";
    file << "Goal: [" << goalNode << "] " << nodes[goalNode].name 
         << " (" << nodes[goalNode].type << ")\n\n";
    
    file << "NODES AND CONNECTIONS:\n";
    for (const auto& node : nodes) {
        file << "[" << node.id << "] " << node.name << " (" << node.type << ")\n";
        file << "  Connections: ";
        
        if (node.connections.empty()) {
            file << "None";
        } else {
            for (const auto& conn : node.connections) {
                file << "-> [" << conn.first << "] " << nodes[conn.first].name 
                     << " (weight: " << conn.second << ") ";
            }
        }
        file << "\n";
    }
    
    // Calculate metrics
    int totalEdges = 0;
    int totalWeight = 0;
    for (const auto& node : nodes) {
        totalEdges += node.connections.size();
        for (const auto& conn : node.connections) {
            totalWeight += conn.second;
        }
    }
    totalEdges /= 2;
    
    file << "\nGRAPH METRICS:\n";
    file << "Total nodes: " << roomCount << "\n";
    file << "Total edges: " << totalEdges << "\n";
    file << "Average degree: " << (totalEdges * 2.0 / roomCount) << "\n";
    file << "Total weight: " << totalWeight << "\n";
    file << "Average weight: " << (totalEdges > 0 ? totalWeight / (double)totalEdges : 0) << "\n";
    file << "========================================\n";
}

int main() {
    std::ofstream outputFile("garden_output.txt");
    
    if (!outputFile.is_open()) {
        std::cerr << "Error: Could not open output file!\n";
        return 1;
    }
    
    std::cout << "GARDEN GRAPH GENERATOR (BFS)\n";
    outputFile << "GARDEN GRAPH GENERATOR (BFS) - OUTPUT\n\n";
    
    GardenGraphGenerator generator;
    
    // Test 1
    std::cout << "\nTEST 1: Small Garden (4 rooms)\n";
    generator.setParameters(4, 1.5f, 0.1f);
    generator.generate();
    generator.printGraph(); // Console output
    writeGraphToFile(generator, outputFile, "Small Garden (4 rooms)");
    
    // Test 2
    std::cout << "\n\nTEST 2: Medium Garden (5 rooms)\n";
    generator.setParameters(5, 2.0f, 0.2f);
    generator.generate();
    generator.printGraph();
    writeGraphToFile(generator, outputFile, "Medium Garden (5 rooms)");
    
    // Test 3
    std::cout << "\n\nTEST 3 (7 rooms)\n";
    generator.setParameters(7, 2.5f, 0.3f);
    generator.generate();
    generator.printGraph();
    writeGraphToFile(generator, outputFile, "7 rooms with high branching");
    
    // Test 4
    std::cout << "\n\nTEST 4 (8 rooms)\n";
    generator.setParameters(8, 1.2f, 0.05f);
    generator.generate();
    generator.printGraph();
    writeGraphToFile(generator, outputFile, "8 rooms with low branching");
    
    // Test 5
    std::cout << "\n\nTEST 5\n";
    generator.setRoomTypes({"ZenGarden", "RoseGarden", "VegetablePatch", "Sundial", "Maze", "Waterfall"});
    generator.setFountainNames({"PeaceFountain", "HarmonyFountain"});
    generator.setPathwayNames({"CircularPath", "MeditationPath"});
    generator.setBirdfeedNames({"ButterflyGarden", "BeeHotel"});
    generator.setParameters(12, 3.0f, 0.4f);
    generator.generate();
    generator.printGraph();
    writeGraphToFile(generator, outputFile, "Custom Garden Theme (12 rooms)");
    
    outputFile.close();
    std::cout << "\nOutput also written to 'garden_output.txt'\n";
    
    return 0;
}