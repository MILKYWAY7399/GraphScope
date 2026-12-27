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

bool Graph::hasNode(const std::string &id) 
{
    return nodeIndex.find(id) != nodeIndex.end();
}
// Push back target node if nodeId is source of an egde or if graph is not directed push back target if nodeId is source easy.

std::vector<Node> Graph::getNeighbours(const std::string &nodeId)
{
    if(!hasNode(nodeId)){
        throw std::runtime_error("Node does not exist " + nodeId);
    }
    std::vector<Node> neighbours;
    for(Edge edge : edges){
        if(edge.source == nodeId){
            size_t index = nodeIndex.at(edge.target);
            neighbours.push_back(nodes[index]);
        }
        else if(!directed && edge.target == nodeId){
            size_t index = nodeIndex.at(edge.source);
            neighbours.push_back(nodes[index]);
        }
    }
    return neighbours;
}

const std::vector<Node>& Graph::getNodes() const {
    return nodes;
}

const std::vector<Edge>& Graph::getEdges() const {
    return edges;
}
