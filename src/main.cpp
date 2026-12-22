#include <iostream>
#include "graph.h"
#include "json_parser.h"
#include "renderer.h"

int main() {

    Graph graph;
    graph.setDirected(true);
    JsonParser parser;
    parser.loadFile("data/dj_u_bee_stats.json");
    parser.buildGraph(graph);
    std::cout << "Nodes: " << graph.countNodes() << '\n';
    std::cout << "Edges: " << graph.countEdges() << '\n';

    auto neighbors = graph.getNeighbours("User_806862741528510544");
    std::cout << "\nNeighbors:\n";
    for (const auto& node : neighbors) {
        std::cout << node.label << " (" << node.type << ")\n";
    }
    Renderer renderer;
    renderer.run(graph);


    return 0;
}