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
        // EndMode2D();
        if(!focusMode){
            DrawText("USERS", 30, 100, 35, SKYBLUE);
            DrawText("GUILDS", 30, 150, 35, ORANGE);
            DrawText("SONGS", 30, 200, 35, GREEN);
            DrawText("ARTISTS", 30, 250, 35, PURPLE);
            DrawText("GraphScope", 30, 25, 47, RAYWHITE);
        }else{
            DrawText("ACTIVE_IN", 30, 100, 25, {255, 107, 107, 255});
            DrawText("LISTENS_TO", 30, 125, 25, {255, 214, 0, 255});
            DrawText("LISTENS_TO_ARTIST", 30, 150, 25, {186, 104, 200, 255});
            DrawText("PLAYED", 30, 175, 25, {41, 182, 246, 255});
            DrawText("PLAYED_ARTIST", 30, 200, 25, {230, 226, 173 , 255});
            DrawText("PRESS TAB TO EXIT FOCUS MODE", 30, 225, 25, {173, 230, 181,255});
            DrawText("GraphScope", 30, 25, 47, RAYWHITE);
        }
        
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
    Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), camera);
    if(!focusMode){
        for (const auto& edge : graph.getEdges()) {
            Vector2 start = nodePositions.at(edge.source);
            Vector2 end = nodePositions.at(edge.target);
            DrawLineEx(start, end, 2.0f, GRAY);
        }
        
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
        return;
    }

    for (const auto& edge : graph.getEdges()) {
        if (edge.source != focusedNodeId &&
            edge.target != focusedNodeId) {
            continue;
        }
        Vector2 start = focusedPositions.at(edge.source);
        Vector2 end = focusedPositions.at(edge.target);
        Color edgeColor = WHITE;

        if(edge.type == "ACTIVE_IN"){edgeColor = {255, 107, 107, 255};}
        if(edge.type == "LISTENS_TO"){edgeColor = {255, 214, 0, 255};}
        if(edge.type == "LISTENS_TO_ARTIST"){edgeColor = {186, 104, 200, 255};}
        if(edge.type == "PLAYED"){edgeColor = {41, 182, 246, 255};}
        if(edge.type == "PLAYED_ARTIST"){edgeColor = {230, 226, 173 , 255};}

        DrawLineEx(start, end, 3.0f, edgeColor);
        Vector2 mid = {(start.x + end.x)/2.0f, (start.y + end.y)/2.0f};
        std::string weightText = std::to_string(edge.weight);
        weightText.erase(weightText.find_last_not_of('0') + 1);

        if (weightText.back() == '.') {
            weightText.pop_back();
        }
        DrawText(weightText.c_str(),mid.x,mid.y,16, WHITE);
    }

    for (const auto& [id, position] : focusedPositions) {
        const Node* selected = nullptr;
        for (const auto& node : graph.getNodes()) {
            if (node.id == id) {
                selected = &node;
                break;
            }
        }
        if (selected == nullptr) continue;
        Color color = WHITE;
        if (selected->type == "USER") color = SKYBLUE;
        else if (selected->type == "GUILD") color = ORANGE;
        else if (selected->type == "SONG") color = GREEN;
        else if (selected->type == "ARTIST") color = PURPLE;
        float r = 17.0f;
        if((id == focusedNodeId)){
            r = 28.0f;
        }
        bool hovered = CheckCollisionPointCircle(mouseWorld, position, r);
        if (hovered){
            color = YELLOW;
            r += 4.0f;
        }
        DrawCircleV(position, r, color);
        if (hovered){
            DrawText(selected->label.c_str(), (int)position.x + (int)r + 10,(int)position.y - 8,18,RAYWHITE);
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
    if (IsKeyPressed(KEY_TAB)) {
        focusMode = false;
        focusedNodeId.clear();
        focusedPositions.clear();
        return;
    }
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