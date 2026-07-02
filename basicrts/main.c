#include "raylib.h"
#include "raymath.h"

#define MAX_UNITS 10

typedef struct Unit {
    Vector3 position;
    Vector3 target;
    bool isSelected;
    bool isMoving;
    Color color;
} Unit;

int main(void) {
    // Initialization
    const int screenWidth = 1280;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "raylib [3D RTS Example]");

    // Setup 3D Camera (RTS Overhead Style)
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 0.0f, 25.0f, 20.0f }; // Elevated view
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      // Looking at ground center
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Up orientation
    camera.fovy = 45.0f;                                // Field of view
    camera.projection = CAMERA_PERSPECTIVE;             // Perspective viewpoint

    // Spawn sample units
    Unit units[MAX_UNITS] = { 0 };
    for (int i = 0; i < MAX_UNITS; i++) {
        units[i].position = (Vector3){ (float)GetRandomValue(-8, 8), 0.5f, (float)GetRandomValue(-8, 8) };
        units[i].target = units[i].position;
        units[i].isSelected = false;
        units[i].isMoving = false;
        units[i].color = BLUE;
    }

    // Selection box tracking variables
    Vector2 boxStart = { 0 };
    Vector2 boxEnd = { 0 };
    bool dragSelecting = false;

    SetTargetFPS(60);

    // Main Game Loop
    while (!WindowShouldClose()) {
        // 1. Camera Controls (Edge Panning & Keyboard Arrow Movement)
        float camSpeed = 0.4f;
        Vector3 camForward = Vector3Normalize((Vector3){ camera.target.x - camera.position.x, 0.0f, camera.target.z - camera.position.z });
        Vector3 camRight = (Vector3){ camForward.z, 0.0f, -camForward.x }; // Perpendicular vector

        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
            camera.position = Vector3Add(camera.position, Vector3Scale(camForward, camSpeed));
            camera.target = Vector3Add(camera.target, Vector3Scale(camForward, camSpeed));
        }
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
            camera.position = Vector3Subtract(camera.position, Vector3Scale(camForward, camSpeed));
            camera.target = Vector3Subtract(camera.target, Vector3Scale(camForward, camSpeed));
        }
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
            camera.position = Vector3Subtract(camera.position, Vector3Scale(camRight, camSpeed));
            camera.target = Vector3Subtract(camera.target, Vector3Scale(camRight, camSpeed));
        }
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
            camera.position = Vector3Add(camera.position, Vector3Scale(camRight, camSpeed));
            camera.target = Vector3Add(camera.target, Vector3Scale(camRight, camSpeed));
        }

        // 2. Click-to-Select and Drag Box Initiation
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            boxStart = GetMousePosition();
            dragSelecting = true;

            // Simple raycast check for clicking a single unit
            Ray ray = GetScreenToWorldRay(boxStart, camera);
            bool clickedAny = false;

            for (int i = 0; i < MAX_UNITS; i++) {
                BoundingBox box = {
                    (Vector3){ units[i].position.x - 0.5f, 0.0f, units[i].position.z - 0.5f },
                    (Vector3){ units[i].position.x + 0.5f, 1.0f, units[i].position.z + 0.5f }
                };
                
                if (GetRayCollisionBox(ray, box).hit) {
                    units[i].isSelected = !units[i].isSelected; // Toggle selection
                    clickedAny = true;
                    break; 
                }
            }

            // Clear selection if clicking empty ground without holding Shift
            if (!clickedAny && !IsKeyDown(KEY_LEFT_SHIFT)) {
                for (int i = 0; i < MAX_UNITS; i++) units[i].isSelected = false;
            }
        }

        // Handle Drag Selection Box Resolution
        if (dragSelecting && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            boxEnd = GetMousePosition();
            dragSelecting = false;

            // Filter out small accidental clicks from counting as a drag box
            if (Vector2Distance(boxStart, boxEnd) > 4.0f) {
                // Determine 2D Selection Box bounds
                float minX = fminf(boxStart.x, boxEnd.x);
                float maxX = fmaxf(boxStart.x, boxEnd.x);
                float minY = fminf(boxStart.y, boxEnd.y);
                float maxY = fmaxf(boxStart.y, boxEnd.y);

                for (int i = 0; i < MAX_UNITS; i++) {
                    // Convert 3D world space coordinate into 2D Screen Space
                    Vector2 screenPos = GetWorldToScreen(units[i].position, camera);
                    
                    if (screenPos.x >= minX && screenPos.x <= maxX && screenPos.y >= minY && screenPos.y <= maxY) {
                        units[i].isSelected = true;
                    }
                }
            }
        }

        // 3. Right Click Ordering (Issue Move Targets via Raycasting)
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            Ray ray = GetScreenToWorldRay(GetMousePosition(), camera);
            
            // Raycast against flat horizontal terrain platform plane at y = 0
            RayCollision groundHit = GetRayCollisionQuad(
                ray, 
                (Vector3){ -50, 0, -50 }, (Vector3){ -50, 0, 50 }, 
                (Vector3){ 50, 0, 50 }, (Vector3){ 50, 0, -50 }
            );

            if (groundHit.hit) {
                for (int i = 0; i < MAX_UNITS; i++) {
                    if (units[i].isSelected) {
                        units[i].target = groundHit.point;
                        units[i].isMoving = true;
                    }
                }
            }
        }

        // 4. Update Unit Movement Physics (Basic Linear Interpolation)
        for (int i = 0; i < MAX_UNITS; i++) {
            if (units[i].isMoving) {
                Vector3 direction = Vector3Subtract(units[i].target, units[i].position);
                float distance = Vector3Length(direction);

                if (distance > 0.1f) {
                    // Move unit towards target vector position
                    direction = Vector3Scale(Vector3Normalize(direction), 0.1f);
                    units[i].position = Vector3Add(units[i].position, direction);
                } else {
                    units[i].isMoving = false;
                }
            }
        }

        // Draw Section
        BeginDrawing();
            ClearBackground(RAYWHITE);

            BeginMode3D(camera);
                // Draw Level Environment Ground Elements
                DrawPlane((Vector3){ 0, 0, 0 }, (Vector2){ 100, 100 }, LIGHTGRAY);
                DrawGrid(40, 1.0f);

                // Draw Units
                for (int i = 0; i < MAX_UNITS; i++) {
                    // Highlight Active Selections with Green Rings
                    if (units[i].isSelected) {
                        DrawCylinderWires(units[i].position, 0.6f, 0.6f, 0.1f, 16, GREEN);
                    }
                    DrawCube(units[i].position, 1.0f, 1.0f, 1.0f, units[i].color);
                    DrawCubeWires(units[i].position, 1.0f, 1.0f, 1.0f, DARKGRAY);
                }
            EndMode3D();

            // Render 2D UI Overlay Controls on top of 3D frame
            if (dragSelecting) {
                boxEnd = GetMousePosition();
                // Draw Translucent Interior Area Box Selector
                DrawRectangleLinesEx((Rectangle){ 
                    fminf(boxStart.x, boxEnd.x), fminf(boxStart.y, boxEnd.y), 
                    fabsf(boxStart.x - boxEnd.x), fabsf(boxStart.y - boxEnd.y) 
                }, 2.0f, GREEN);
            }

            DrawText("RTS Foundation: [Left Click & Drag] Select | [Right Click] Move Units", 10, 10, 20, DARKGRAY);
            DrawText("[W, A, S, D / Arrows] Pan Camera View", 10, 35, 18, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}