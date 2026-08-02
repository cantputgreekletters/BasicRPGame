#include <raylib.h>
#include "gaming.h"
#include "debug.h"

int main(int argc, char * argv[])
{
    #if defined(DEBUG_MODE_)
    EnableDebugMode();
    #endif // DEBUG_MODE_

    InitWindow(800, 600, "RPG");
    LoadTextures();
    //INIT_GAME_MAP();
    LoadMap("maps/map1.map");
    SetTargetFPS(60);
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