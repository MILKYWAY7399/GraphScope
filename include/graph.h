#pragma once
#include "node.h"
#include "edge.h"
#include <vector>
#include <unordered_map>
#include <string>

class Graph{
public:
    void addNode(const Node& node);
    void setDirected(bool value);
    bool isDirected();
    void addEdge(const Edge& edge);
    int countNodes();
    int countEdges();
    bool hasNode(const std::string& id);
    std::vector<Node> getNeighbours(const std::string& nodeId);
    const std::vector<Node>& getNodes() const;
    const std::vector<Edge>& getEdges() const;

private:
    std::vector<Node> nodes;
    std::vector<Edge> edges;
    std::unordered_map<std::string , size_t> nodeIndex;
    bool directed = false; 
};