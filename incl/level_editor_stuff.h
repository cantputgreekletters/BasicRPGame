#if !defined(__LEVEL_EDITOR_H__)
#define __LEVEL_EDITOR_H__

#include "game_stuff.h"

TILE_DATA selected_tile = TILE_GRASS;

void Update(float dt)
{
    if(IsKeyPressed(KEY_LEFT))
    {
        selected_tile --;
        selected_tile %= TILE_DATA_LENGTH;
    }
    if(IsKeyPressed(KEY_RIGHT))
    {
        selected_tile ++;
        selected_tile %= TILE_DATA_LENGTH;
    }
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        const Vector2 mouse_pos = GetMousePosition();
        const MapCoords coords = VecToMapCoords(mouse_pos);
        if(AreMapCoordsNotValid(coords))
        {
            return;
        }
        GAME_MAP[coords.y][coords.x] = selected_tile;
    }
}

void Draw()
{
    //Draw Map
    DrawMap(GAME_MAP, MAP_TILE_SIZE);
    //Draw Ui

    DrawText(
        TextFormat("Selected Tile = %d", selected_tile),
        0, 0,
        20,
        WHITE
    );
}
/*
Header -> Num1, Num2, Num3
Num1 = BiomeId
Num2 = EnemyPoolId
Num3 = MapId
Then its all Tile Ids seperated by commas
*/
void Save()
{
    //TODO add save function

    char * file_contents;
    //Making Header

    //Making rest of file
    for (unsigned int row = 0; row < MAP_TILE_SIZE; row++)
    {
        char * row_contents;
        for (unsigned int col = 0; col < MAP_TILE_SIZE; col++)
        {
            GAME_MAP[row][col];
        }
    }
    
}

#endif // __LEVEL_EDITOR_H__
