#include <iostream>
#include "graph.h"

int main(){
    Graph graph;
    graph.setDirected(true);

    Node user;
    user.id = "user_0001";
    user.label = "Discord user";
    user.type = "User";
    graph.addNode(user);

    Node song;
    song.id = "song_0001";
    song.label = "Reflections";
    song.type = "Song";
    graph.addNode(song);

    Edge relationship;
    relationship.source = "user_0001";
    relationship.target = "song_0001";
    relationship.type = "LISTENS_TO";
    relationship.weight = 54;

    graph.addEdge(relationship);
    
    std::cout <<"No of nodes " <<  graph.countNodes() << std::endl;
    std::cout << "No of edges " << graph.countEdges() << std::endl;
    
    return 0;
}