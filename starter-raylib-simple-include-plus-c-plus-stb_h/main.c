#include "raylib.h"
#include "constants.h"
#include "object.h"

#include "stb_ds.h"

Object object = {0};
int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Ini simple HEader stb_ds_h");
    
    int *numbers = NULL;

    arrput(numbers, 10);
    arrput(numbers, 20);
    arrput(numbers, 30);
    arrput(numbers, 40);

    TraceLog(LOG_INFO, "Array Count = %d", arrlen(numbers));

    for (int i = 0; i < arrlen(numbers); i++)
    {
        TraceLog(LOG_INFO, "numbers[%d] = %d", i, numbers[i]);
    }
    
    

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