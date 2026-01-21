// main.cpp
#include "graph.h"
#include <iostream>

int main() {
    std::cout << "GARDEN GRAPH GENERATOR (BFS)\n\n";
    
    GardenGraphGenerator generator;
    
    std::cout << "TEST 1: Small Garden (4 rooms)\n";
    generator.setParameters(4, 1.5f, 0.1f);
    generator.generate();
    generator.printGraph();
    
    std::cout << "\n\nTEST 2: Medium Garden (5 rooms)\n";
    generator.setParameters(5, 2.0f, 0.2f);
    generator.generate();
    generator.printGraph();
    
    std::cout << "\n\nTEST 3 (7 rooms)\n";
    generator.setParameters(7, 2.5f, 0.3f);
    generator.generate();
    generator.printGraph();
    
    std::cout << "\n\nTEST 4 (8 rooms)\n";
    generator.setParameters(8, 1.2f, 0.05f);
    generator.generate();
    generator.printGraph();
    
    std::cout << "\n\nTEST 5\n";
    generator.setRoomTypes({"ZenGarden", "RoseGarden", "VegetablePatch", "Sundial", "Maze", "Waterfall"});
    generator.setFountainNames({"PeaceFountain", "HarmonyFountain"});
    generator.setPathwayNames({"CircularPath", "MeditationPath"});
    generator.setBirdfeedNames({"ButterflyGarden", "BeeHotel"});
    generator.setParameters(12, 3.0f, 0.4f);
    generator.generate();
    generator.printGraph();
    
    return 0;
}