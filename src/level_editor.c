#include <raylib.h>
#include "level_editor_stuff.h"

int main(int argc, char * argv[])
{

    InitWindow(800, 600, "RPG");    
    SetTargetFPS(60);
    LoadTextures();
    while (!WindowShouldClose())
    {
        Update(GetFrameTime());
        BeginDrawing();
        ClearBackground(BLACK);
        Draw();
        EndDrawing();
    }
    CloseWindow();

    return 0;
}