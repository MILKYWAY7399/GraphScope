#include "renderer.h"
#include "raylib.h"

void Renderer::run(const Graph& graph){
    InitWindow(1200, 800, "GraphScope");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{18, 18, 24, 255});
        DrawFPS(1180, 20);
        EndDrawing();
    }
    CloseWindow();
}