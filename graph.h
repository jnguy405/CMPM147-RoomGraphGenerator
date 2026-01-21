#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
#include <map>
#include <set>
#include <random>

class GardenGraphGenerator {
private:
    struct Node {
        int id;
        std::string name;
        std::string type;
        std::map<int, int> connections; // connected node id -> weight (min 1)
    };

    std::vector<std::string> roomTypes;
    std::vector<std::string> fountainNames;
    std::vector<std::string> pathwayNames;
    std::vector<std::string> birdfeedNames;
    
    std::vector<Node> nodes;
    
    // Parameters
    int roomCount;
    float branchingFactor;
    float loopChance;
    int minWeight;
    int maxWeight;
    int startNode;
    int goalNode;
    
    std::mt19937 rng;
    
    void genConnect();
    void addRandomLoops();
    int selectTargetNode(int current, const std::set<std::pair<int, int>>& existingEdges);
    std::string genNodeName(int typeIndex, int nodeId);
    
    // Helper functions
    void connectNodes(int node1, int node2, int weight);
    bool isValidConnection(int node1, int node2, const std::set<std::pair<int, int>>& existingEdges);
    
public:
    GardenGraphGenerator(int rooms = 10, float branching = 2.0f, float loopProb = 0.2f);
    
    void generate();
    void printGraph() const;
    
    // Configuration methods
    void setRoomTypes(const std::vector<std::string>& newTypes);
    void setFountainNames(const std::vector<std::string>& names);
    void setPathwayNames(const std::vector<std::string>& names);
    void setBirdfeedNames(const std::vector<std::string>& names);
    void setParameters(int rooms, float branching, float loops);
    void setWeightRange(int min, int max);
    
    // Getter methods
    const std::vector<Node>& getNodes() const { return nodes; }
    int getStartNode() const { return startNode; }
    int getGoalNode() const { return goalNode; }
};

#endif