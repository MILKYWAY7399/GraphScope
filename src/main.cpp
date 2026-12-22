#include <iostream>
#include "graph.h"
#include "json_parser.h"

int main() {

    Graph graph;
    graph.setDirected(true);

    JsonParser parser;

    parser.loadFile("data/dj_u_bee_stats.json");

    parser.buildGraph(graph);

    std::cout << "Nodes: " << graph.countNodes() << '\n';
    std::cout << "Edges: " << graph.countEdges() << '\n';

    return 0;
}