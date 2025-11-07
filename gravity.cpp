#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <cmath>
#include <random>

// Shader code for gravitational lensing
const char* fragmentShader = R"(
#version 330

in vec2 fragTexCoord;
out vec4 finalColor;

uniform sampler2D texture0;
uniform vec2 blackHolePos;
uniform float blackHoleRadius;
uniform float lensStrength;
uniform vec2 resolution;

void main() {
    vec2 uv = fragTexCoord;
    vec2 pixel = uv * resolution;
    
    vec2 toHole = pixel - blackHolePos;
    float dist = length(toHole);
    
    if (dist < blackHoleRadius * 0.5) {
        finalColor = vec4(0.0, 0.0, 0.0, 1.0);
        return;
    }
    
    float lensing = lensStrength * (blackHoleRadius * blackHoleRadius) / (dist * dist);
    vec2 direction = normalize(toHole);
    vec2 bentUV = uv + direction * lensing;
    
    float diskDist = abs(dist - blackHoleRadius * 2.0);
    float diskGlow = exp(-diskDist * 0.05) * 0.6;
    
    float photonSphere = exp(-abs(dist - blackHoleRadius * 1.8) * 0.2) * 0.8;
    
    vec4 color = texture(texture0, bentUV);
    color.rgb += vec3(diskGlow * 1.5, diskGlow * 0.8, diskGlow * 0.3);
    color.rgb += vec3(photonSphere * 2.0, photonSphere * 1.8, photonSphere);
    
    if (dist < blackHoleRadius * 3.0) {
        float redshift = 1.0 - (dist / (blackHoleRadius * 3.0));
        color.r += redshift * 0.3;
        color.g *= (1.0 - redshift * 0.3);
        color.b *= (1.0 - redshift * 0.5);
    }
    
    finalColor = color;
}
)";

struct Star {
    Vector2 pos;
    float size;
    Color color;
};

std::vector<Star> backgroundStars;

void GenerateStarfield(int count, int width, int height) {
    std::mt19937 rng(42);
    std::uniform_real_distribution<float> distX(0.0f, width);
    std::uniform_real_distribution<float> distY(0.0f, height);
    std::uniform_real_distribution<float> distSize(1.0f, 3.0f);
    
    backgroundStars.clear();
    
    for (int i = 0; i < count; i++) {
        Star s;
        s.pos = {distX(rng), distY(rng)};
        s.size = distSize(rng);
        
        int colorType = rand() % 5;
        switch(colorType) {
            case 0: s.color = Color{255, 255, 255, 255}; break;
            case 1: s.color = Color{255, 200, 150, 255}; break;
            case 2: s.color = Color{150, 180, 255, 255}; break;
            case 3: s.color = Color{255, 150, 100, 255}; break;
            case 4: s.color = Color{200, 200, 255, 255}; break;
        }
        
        backgroundStars.push_back(s);
    }
}

int main() {
    const int screenWidth = 1400;
    const int screenHeight = 900;
    
    InitWindow(screenWidth, screenHeight, "BLACK HOLE + Graph Theory Visualization");
    SetTargetFPS(60);
    
    RenderTexture2D backgroundTex = LoadRenderTexture(screenWidth, screenHeight);
    Shader lensShader = LoadShaderFromMemory(NULL, fragmentShader);
    
    int blackHolePosLoc = GetShaderLocation(lensShader, "blackHolePos");
    int blackHoleRadiusLoc = GetShaderLocation(lensShader, "blackHoleRadius");
    int lensStrengthLoc = GetShaderLocation(lensShader, "lensStrength");
    int resolutionLoc = GetShaderLocation(lensShader, "resolution");
    
    GenerateStarfield(800, screenWidth, screenHeight);
    
    Vector2 blackHolePos = {(float)screenWidth / 2, (float)screenHeight / 2};
    float blackHoleRadius = 80.0f;
    float lensStrength = 0.05f;
    bool dragging = false;
    bool showGraphView = false;
    
    while (!WindowShouldClose()) {
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            blackHolePos = GetMousePosition();
            dragging = true;
        } else {
            dragging = false;
        }
        
        if (IsKeyDown(KEY_UP)) blackHoleRadius += 2.0f;
        if (IsKeyDown(KEY_DOWN)) blackHoleRadius = fmaxf(30.0f, blackHoleRadius - 2.0f);
        if (IsKeyDown(KEY_RIGHT)) lensStrength += 0.001f;
        if (IsKeyDown(KEY_LEFT)) lensStrength = fmaxf(0.01f, lensStrength - 0.001f);
        if (IsKeyPressed(KEY_G)) showGraphView = !showGraphView;
        if (IsKeyPressed(KEY_R)) {
            blackHolePos = {(float)screenWidth / 2, (float)screenHeight / 2};
            blackHoleRadius = 80.0f;
            lensStrength = 0.05f;
        }
        if (IsKeyPressed(KEY_S)) {
            GenerateStarfield(800, screenWidth, screenHeight);
        }
        
        BeginTextureMode(backgroundTex);
        ClearBackground(Color{5, 5, 15, 255});
        
        for (int x = 0; x < screenWidth; x += 50) {
            DrawLine(x, 0, x, screenHeight, Color{30, 30, 50, 255});
        }
        for (int y = 0; y < screenHeight; y += 50) {
            DrawLine(0, y, screenWidth, y, Color{30, 30, 50, 255});
        }
        
        for (const auto& star : backgroundStars) {
            DrawCircleV(star.pos, star.size, star.color);
            DrawCircleV(star.pos, star.size * 2.0f, ColorAlpha(star.color, 0.3f));
        }
        
        DrawCircle(screenWidth / 4, screenHeight / 3, 8, YELLOW);
        DrawCircle(screenWidth * 3 / 4, screenHeight / 2, 6, ORANGE);
        DrawCircle(screenWidth / 2, screenHeight * 3 / 4, 10, Color{100, 150, 255, 255});
        
        EndTextureMode();
        
        float resolution[2] = {(float)screenWidth, (float)screenHeight};
        float holePosArray[2] = {blackHolePos.x, screenHeight - blackHolePos.y};
        
        SetShaderValue(lensShader, blackHolePosLoc, holePosArray, SHADER_UNIFORM_VEC2);
        SetShaderValue(lensShader, blackHoleRadiusLoc, &blackHoleRadius, SHADER_UNIFORM_FLOAT);
        SetShaderValue(lensShader, lensStrengthLoc, &lensStrength, SHADER_UNIFORM_FLOAT);
        SetShaderValue(lensShader, resolutionLoc, resolution, SHADER_UNIFORM_VEC2);
        
        BeginDrawing();
        ClearBackground(BLACK);
        
        BeginShaderMode(lensShader);
        DrawTextureRec(
            backgroundTex.texture,
            Rectangle{0, 0, (float)screenWidth, -(float)screenHeight},
            Vector2{0, 0},
            WHITE
        );
        EndShaderMode();
        
        // DISCRETE MATH: Graph Theory Visualization
        if (showGraphView) {
            DrawRectangle(screenWidth - 500, 0, 500, screenHeight, Color{0, 0, 0, 220});
            
            DrawText("GRAPH THEORY VIEW", screenWidth - 490, 10, 20, Color{255, 200, 0, 255});
            DrawText("Discrete Math - Module 6", screenWidth - 490, 35, 13, GRAY);
            DrawLine(screenWidth - 490, 55, screenWidth - 10, 55, Color{100, 100, 100, 255});
            
            int y = 70;
            
            // Graph representation explanation
            DrawText("GRAPH REPRESENTATION:", screenWidth - 490, y, 15, ORANGE);
            y += 25;
            DrawText("Nodes (V) = Stars in space", screenWidth - 490, y, 12, WHITE);
            y += 18;
            DrawText("Edges (E) = Gravitational influence", screenWidth - 490, y, 12, WHITE);
            y += 18;
            DrawText("Weight = 1/distance^2 (gravity)", screenWidth - 490, y, 12, WHITE);
            y += 30;
            
            // Calculate graph properties
            const float INFLUENCE_RADIUS = 150.0f;
            int nodeCount = backgroundStars.size();
            int edgeCount = 0;
            
            // Count edges (stars that influence each other)
            for (size_t i = 0; i < backgroundStars.size(); i++) {
                for (size_t j = i + 1; j < backgroundStars.size(); j++) {
                    float dx = backgroundStars[i].pos.x - backgroundStars[j].pos.x;
                    float dy = backgroundStars[i].pos.y - backgroundStars[j].pos.y;
                    float dist = sqrtf(dx*dx + dy*dy);
                    if (dist < INFLUENCE_RADIUS) {
                        edgeCount++;
                    }
                }
            }
            
            // Stars influenced by black hole
            int blackHoleEdges = 0;
            for (const auto& star : backgroundStars) {
                float dx = star.pos.x - blackHolePos.x;
                float dy = star.pos.y - blackHolePos.y;
                float dist = sqrtf(dx*dx + dy*dy);
                if (dist < blackHoleRadius * 4.0f) {
                    blackHoleEdges++;
                }
            }
            
            DrawText("GRAPH STATISTICS:", screenWidth - 490, y, 15, SKYBLUE);
            y += 25;
            DrawText(TextFormat("|V| (Vertices): %d", nodeCount + 1), screenWidth - 490, y, 13, LIME);
            y += 20;
            DrawText(TextFormat("|E| (Edges): %d", edgeCount + blackHoleEdges), screenWidth - 490, y, 13, LIME);
            y += 20;
            
            int maxEdges = (nodeCount * (nodeCount - 1)) / 2;
            float density = maxEdges > 0 ? (float)edgeCount / maxEdges : 0;
            DrawText(TextFormat("Density: %.4f", density), screenWidth - 490, y, 13, YELLOW);
            y += 20;
            
            DrawText(TextFormat("Black Hole degree: %d", blackHoleEdges), screenWidth - 490, y, 13, RED);
            y += 30;
            
            // Graph type classification
            DrawText("GRAPH PROPERTIES:", screenWidth - 490, y, 15, ORANGE);
            y += 25;
            DrawText(density > 0.01 ? "Type: Dense Graph" : "Type: Sparse Graph", screenWidth - 490, y, 12, WHITE);
            y += 18;
            DrawText("Undirected (symmetric)", screenWidth - 490, y, 12, WHITE);
            y += 18;
            DrawText("Weighted (gravity strength)", screenWidth - 490, y, 12, WHITE);
            y += 18;
            DrawText("Connected (via black hole)", screenWidth - 490, y, 12, WHITE);
            y += 30;
            
            // Adjacency concept
            DrawText("ADJACENCY MATRIX A:", screenWidth - 490, y, 14, Color{100, 200, 255, 255});
            y += 22;
            DrawText("A[i][j] = { 1  if d(i,j) < r", screenWidth - 490, y, 11, LIGHTGRAY);
            y += 16;
            DrawText("          { 0  otherwise", screenWidth - 490, y, 11, LIGHTGRAY);
            y += 25;
            
            DrawText("Matrix size: 801 x 801", screenWidth - 490, y, 11, GRAY);
            y += 30;
            
            // Visualize nearby star connections
            DrawText("NEARBY CONNECTIONS:", screenWidth - 490, y, 14, ORANGE);
            y += 22;
            
            int visualCount = 0;
            for (size_t i = 0; i < backgroundStars.size() && visualCount < 30; i++) {
                float dx = backgroundStars[i].pos.x - blackHolePos.x;
                float dy = backgroundStars[i].pos.y - blackHolePos.y;
                float dist = sqrtf(dx*dx + dy*dy);
                
                if (dist < blackHoleRadius * 4.0f && dist > blackHoleRadius * 0.5f) {
                    float weight = (blackHoleRadius * 4.0f - dist) / (blackHoleRadius * 4.0f);
                    int barWidth = (int)(weight * 100);
                    
                    DrawRectangle(screenWidth - 490, y, barWidth, 3, 
                        Color{255, (unsigned char)(100 + weight * 155), 0, 255});
                    y += 5;
                    visualCount++;
                }
            }
            
            y += 20;
            DrawText("Edge weight visualized by length", screenWidth - 490, y, 10, GRAY);
            
        }
        
        // Original UI
        DrawRectangle(0, 0, 420, 280, Color{0, 0, 0, 180});
        DrawText("GRAVITATIONAL LENSING", 10, 10, 24, ORANGE);
        DrawText("Black Hole Spacetime Warping", 10, 40, 16, GRAY);
        
        DrawText(TextFormat("Black Hole Radius: %.0f", blackHoleRadius), 10, 75, 16, WHITE);
        DrawText(TextFormat("Lens Strength: %.3f", lensStrength), 10, 100, 16, WHITE);
        DrawText(TextFormat("FPS: %d", GetFPS()), 10, 125, 16, LIME);
        
        DrawText("CONTROLS:", 10, 160, 16, YELLOW);
        DrawText("CLICK & DRAG - Move black hole", 10, 185, 14, LIGHTGRAY);
        DrawText("UP/DOWN - Adjust radius", 10, 205, 14, LIGHTGRAY);
        DrawText("LEFT/RIGHT - Adjust lensing", 10, 225, 14, LIGHTGRAY);
        DrawText("G - Toggle Graph View", 10, 245, 14, Color{0, 255, 200, 255});
        DrawText("R - Reset / S - New stars", 10, 265, 14, LIGHTGRAY);
        
        if (dragging) {
            DrawCircle(blackHolePos.x, blackHolePos.y, 5, RED);
        }
        
        DrawRectangle(screenWidth - 350, screenHeight - 120, 350, 120, Color{0, 0, 0, 180});
        DrawText("PHYSICS:", screenWidth - 340, screenHeight - 110, 14, YELLOW);
        DrawText("Event Horizon | Photon Sphere", screenWidth - 340, screenHeight - 90, 11, LIGHTGRAY);
        DrawText("Accretion Disk | Redshift", screenWidth - 340, screenHeight - 75, 11, LIGHTGRAY);
        DrawText("Spacetime Curvature", screenWidth - 340, screenHeight - 60, 11, LIGHTGRAY);
        
        if (showGraphView) {
            DrawText("Press G to hide graph view", screenWidth - 340, screenHeight - 35, 12, Color{0, 255, 200, 255});
        } else {
            DrawText("Press G for GRAPH THEORY view!", screenWidth - 340, screenHeight - 35, 12, Color{255, 200, 0, 255});
        }
        
        EndDrawing();
    }
    
    UnloadShader(lensShader);
    UnloadRenderTexture(backgroundTex);
    CloseWindow();
    
    return 0;
}