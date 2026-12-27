#include "renderer.h"
#include "raylib.h"
#include <cmath>
#include <vector>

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
        BeginDrawing();
        ClearBackground(Color{18, 18, 24, 255});
        BeginMode2D(camera);
        drawGraph(graph);
        DrawText("USERS", 30, 100, 18, SKYBLUE);
        DrawText("GUILDS", 30, 125, 18, ORANGE);
        DrawText("SONGS", 30, 150, 18, GREEN);
        DrawText("ARTISTS", 30, 175, 18, PURPLE);
        DrawText("GraphScope", 30, 25, 30, RAYWHITE);
        EndDrawing();
    }
    CloseWindow();
}
void Renderer::arrangeCluster(const std::vector<const Node *> cluster, Vector2 centre, float r)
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
    arrangeCluster(users,   {300, 250}, 140);
    arrangeCluster(guilds,  {900, 250}, 140);
    arrangeCluster(songs,   {300, 600}, 140);
    arrangeCluster(artists, {900, 600}, 140);
}

void Renderer::drawGraph(const Graph &graph)
{
    for (const auto& edge : graph.getEdges()) {
        Vector2 start = nodePositions.at(edge.source);
        Vector2 end = nodePositions.at(edge.target);
        DrawLineEx(start, end, 2.0f, GRAY);
    }

    for(const auto& node: graph.getNodes()){
        Vector2 position = nodePositions.at(node.id);
        Color color = WHITE;
        if(node.type == "USER"){color = SKYBLUE;}
        if(node.type == "GUILD"){color = ORANGE;}
        if(node.type == "SONG"){color = GREEN;}
        if(node.type == "ARTIST"){color = PURPLE;}
        DrawCircleV(position, 12, color);
        DrawText(node.label.c_str(),position.x + 16,position.y - 8,14,RAYWHITE);
    }
}

void Renderer::updateCamera(){
    float wheel = GetMouseWheelMove();
    if(wheel != 0){
        camera.zoom += wheel * 0.1f;
    }
    if(camera.zoom < 0.1f){camera.zoom = 0.1f;}
    if(camera.zoom > 5.0f){camera.zoom = 5.0f;}

    if(IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)){
        Vector2 delta = GetMouseDelta();
        delta.x *= (-1/camera.zoom);
        delta.y *= (-1/camera.zoom);
        camera.target.x += delta.x;
        camera.target.y += delta.y; 
    }
}

