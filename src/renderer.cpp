#include "renderer.h"
#include "raylib.h"
#include <cmath>
#include <vector>
#include <unordered_set>

void Renderer::run(const Graph& graph){
    InitWindow(1200, 800, "GraphScope");
    camera.target = {600,400}; // Centre of the circle
    camera.offset = {600,400};
    camera.rotation = 0;
    camera.zoom = 1.0f;
    SetTargetFPS(60);
    generateLayoutCluster(graph);
    while (!WindowShouldClose()) {
        updateCamera();
        focusedMode(graph);
        BeginDrawing();
        ClearBackground(Color{18, 18, 24, 255});
        BeginMode2D(camera);
        drawGraph(graph);
        DrawText("USERS", 30, 100, 35, SKYBLUE);
        DrawText("GUILDS", 30, 150, 35, ORANGE);
        DrawText("SONGS", 30, 200, 35, GREEN);
        DrawText("ARTISTS", 30, 250, 35, PURPLE);
        DrawText("GraphScope", 30, 25, 47, RAYWHITE);
        EndDrawing();
    }
    CloseWindow();
}
void Renderer::arrangeCluster(const std::vector<const Node *>& cluster, Vector2 centre, float r)
{
    int total = cluster.size();
    for(int i=0; i<total; i++){
        float angle = (2.0f*PI*i)/total;
        Vector2 position = {centre.x + r*cosf(angle) , centre.y+ r*sinf(angle)};
        nodePositions[cluster[i]->id] = position;
    }
}
// We use -> instead of . because its a pointer array now which stores address of node instead of actual node.

void Renderer::generateLayoutCluster(const Graph &graph)
{
    std::vector<const Node*> users;
    std::vector<const Node*> guilds;
    std::vector<const Node*> songs;
    std::vector<const Node*> artists;

    for(const auto& node : graph.getNodes()){
        if(node.type == "USER"){
            users.push_back(&node);
        }
        else if(node.type == "GUILD"){
            guilds.push_back(&node);
        }
        else if(node.type == "SONG"){
            songs.push_back(&node);
        }
        else if(node.type == "ARTIST"){
            artists.push_back(&node);
        }
    }
    arrangeCluster(users,{550, 450},230);
    arrangeCluster(guilds,{1150, 450},180);
    arrangeCluster(songs,{550, 1050},280);
    arrangeCluster(artists,{1150, 1050},230);
    originalNodePositions = nodePositions;
}

void Renderer::drawGraph(const Graph &graph)
{
    for (const auto& edge : graph.getEdges()) {
        Vector2 start = nodePositions.at(edge.source);
        Vector2 end = nodePositions.at(edge.target);
        DrawLineEx(start, end, 2.0f, GRAY);
    }
    Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), camera);
    for(const auto& node: graph.getNodes()){
        Vector2 position = nodePositions.at(node.id);
        Color color = WHITE;
        if(node.type == "USER"){color = SKYBLUE;}
        else if(node.type == "GUILD"){color = ORANGE;}
        else if(node.type == "SONG"){color = GREEN;}
        else if(node.type == "ARTIST"){color = PURPLE;}
        float r1 = 10;
        bool hovered = CheckCollisionPointCircle(mouseWorld , position, 14);
        if(hovered){color = YELLOW; r1 = 15;}
        DrawCircleV(position, r1, color);
        if(hovered){
            DrawText(node.label.c_str(),position.x + 18,position.y - 8,16,RAYWHITE);
        }
        
    }
}

void Renderer::updateCamera(){
    float wheel = GetMouseWheelMove();
    if(wheel != 0){
        camera.zoom += wheel * 0.1f;
    }
    if(camera.zoom < 0.1f){camera.zoom = 0.1f;}
    if(camera.zoom > 5.0f){camera.zoom = 5.0f;}

    if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT)){
        Vector2 delta = GetMouseDelta();
        delta.x *= (-1/camera.zoom);
        delta.y *= (-1/camera.zoom);
        camera.target.x += delta.x;
        camera.target.y += delta.y; 
    }
}
void Renderer::focusedNode(const Graph & graph, const std::string & nodeId)
{
    focusedNodeId = nodeId;
    focusedPositions.clear();
    Vector2 centre = camera.target;
    focusedPositions[nodeId] = centre;
    std::vector<std::string> neighbours;
    std::unordered_set<std::string> visited;
    for (const auto& edge : graph.getEdges()) {
        std::string neighbour;
        if (edge.source == nodeId) {
            neighbour = edge.target;
        }
        else if (edge.target == nodeId) {
            neighbour = edge.source;
        }
        else {
            continue;
        }
        if (visited.insert(neighbour).second) {
            neighbours.push_back(neighbour);
        }
    }

    int total = neighbours.size();
    float r = 240.0f;
    for (int i = 0; i < total; i++) {
        float angle = (2.0f*PI*i)/total;
        Vector2 position = {centre.x + r*cosf(angle),centre.y + r*sinf(angle)};
        focusedPositions[neighbours[i]] = position;
    }
}

void Renderer::focusedMode(const Graph &graph)
{
    if(!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        return;
    }
    Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), camera);
    for(const auto& node : graph.getNodes()){
        Vector2 position = originalNodePositions.at(node.id);
        if(CheckCollisionPointCircle(mouseWorld, position, 14)){
            focusMode = true;
            focusedNode(graph, node.id);
            return;
        }
    }
}