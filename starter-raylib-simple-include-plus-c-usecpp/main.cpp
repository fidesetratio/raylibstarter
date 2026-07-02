#include "raylib.h"
#include "constants.h"
#include "object.h"

const Object object = {0};
int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Ini simple HEader");

    SetTargetFPS(60);              
   
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
           BeginDrawing();

            ClearBackground(RAYWHITE);

                 ObjectDraw(&object);

            DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);

        EndDrawing();
      
    }

 CloseWindow();        // Close window and OpenGL context

    return 0;
}