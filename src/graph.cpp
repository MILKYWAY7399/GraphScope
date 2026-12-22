#include "graph.h"

void Graph::addNode(const Node& node)
{
    if (nodeIndex.find(node.id) != nodeIndex.end()) {
        throw std::runtime_error("Duplicate node ID: " + node.id);
    }
    nodeIndex[node.id] = nodes.size();
    nodes.push_back(node);
}

void Graph::setDirected(bool value){
    directed = value;
}

bool Graph::isDirected(){
    return directed;
}

void Graph::addEdge(const Edge &edge)
{
    if(nodeIndex.find(edge.source) == nodeIndex.end()){
        throw std::runtime_error("Source node does not exist" + edge.source);
    }
    if(nodeIndex.find(edge.target) == nodeIndex.end()){
        throw std::runtime_error("Target node does not exist" + edge.target);
    }
    edges.push_back(edge);
}

int Graph::countNodes()
{
    return nodes.size();
}
int Graph::countEdges()
{
    return edges.size();
}

bool Graph::hasNode(std::string &id)
{
    return nodeIndex.find(id) != nodeIndex.end();
}
