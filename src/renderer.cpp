#include "renderer.h"
#include "raylib.h"
#include <cmath>

void Renderer::run(const Graph& graph){
    InitWindow(1200, 800, "GraphScope");
    camera.target = {600,400}; // Centre of the circle
    camera.offset = {600,400};
    camera.rotation = 0;
    camera.zoom = 1.0f;
    SetTargetFPS(60);
    generateLayoutCircular(graph);
    while (!WindowShouldClose()) {
        updateCamera();
        BeginDrawing();
        ClearBackground(Color{18, 18, 24, 255});
        BeginMode2D(camera);
        drawGraph(graph);
        DrawText("GraphScope", 30, 25, 30, RAYWHITE);
        EndDrawing();
    }
    CloseWindow();
}

void Renderer::generateLayoutCircular(const Graph &graph)
{
    const auto& nodes = graph.getNodes();
    float centreX = 640;
    float centreY = 400;
    float r = 300;
    int total = nodes.size();
    for(int i=0; i<total; i++){
        float angle = (2.0f* PI* i )/ total;
        Vector2 position = {
            centreX + r*cosf(angle),
            centreY + r*sinf(angle)
        };
        nodePositions[nodes[i].id] = position;
    }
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
        DrawCircleV(position, 10, color);
    }
}

void Renderer::updateCamera(){
    float wheel = GetMouseWheelMove();
    if(wheel != 0){
        camera.zoom += wheel * 0.1f;
    }
    if(camera.zoom < 0.1f){camera.zoom = 0.1f;}
    if(camera.zoom > 5.0f){camera.zoom = 5.0f;}
}
