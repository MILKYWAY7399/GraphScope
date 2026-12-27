#pragma once
#include "graph.h"
#include <unordered_map>
#include <string>
#include "raylib.h"

class Renderer{
public:
    void run(const Graph& graph);

private:
    std::unordered_map<std::string, Vector2> nodePositions;
    void generateLayoutCluster(const Graph& graph);
    void drawGraph(const Graph& graph);
    void updateCamera();
    void arrangeCluster(const std::vector<const Node*>& cluster, Vector2 centre, float r);
    Camera2D camera = {0};
};