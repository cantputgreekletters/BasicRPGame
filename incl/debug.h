#if !defined(__DEBUG_H__)
#define __DEBUG_H__

#include <raylib.h>
#include "game_stuff.h"
#include "player.h"

#define DBG_RTRN if(!DEBUG_MODE) return;

bool DEBUG_MODE = false;

void EnableDebugMode()
{
    DEBUG_MODE = true;
    GAME_MAP[5][3] = TILE_GRASS;
    GAME_MAP[0][1] = TILE_GRASS;
    GAME_MAP[1][0] = TILE_GRASS;
    Ow_Player.speed *= 2;
}

void DrawFlags()
{
    DBG_RTRN
    const int text_height = 16;
    for (int i = 0; i < GFLAG_LENGTH; i++)
    {
        const char * txt = TextFormat("Flag %i = %i", i, GFLAGS[i]);
        DrawText(txt, 0, i * text_height, text_height, WHITE);
    }
    
}

void DrawPlayerPos()
{
    DBG_RTRN
    const int text_height = 16;
    const int posX = Ow_Player.TilePos.x;
    const int posY = Ow_Player.TilePos.y;
    const char * txt1 = TextFormat("(%02f, %02f)", Ow_Player.position.x, Ow_Player.position.y);
    const char * txt2 = TextFormat("(%i, %i)", posX, posY);
    
    DrawText(txt1, 150, 0, text_height, WHITE);
    DrawText(txt2, 150, text_height, text_height, WHITE);
    TILE_DATA current_tile = TILE_DATA_LENGTH;
    if(posX < 0 || posX >= MAP_TILE_LENGTH) return;
    if(posY < 0 || posY >= MAP_TILE_LENGTH) return;
    current_tile = GAME_MAP[posY][posX];
    const char * txt3 = TextFormat("Current Tile = %i", current_tile);
    DrawText(txt3, 150, 2 * text_height, text_height, WHITE);
}

void DebugControls()
{
    DBG_RTRN
    if(IsKeyPressed(KEY_F1) && CurrentGameState != GS_FIGHTING)
    {
        GFLAGS[GFLAG_TRIGGER_FIGHT] = true;
    }
    if(IsKeyPressed(KEY_F1) && CurrentGameState == GS_FIGHTING)
    {
        GFLAGS[GFLAG_END_FIGHT] = true;
    }
}

#endif // __DEBUG_H__
