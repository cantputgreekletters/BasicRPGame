#if !defined(__LEVEL_EDITOR_H__)
#define __LEVEL_EDITOR_H__

#include "game_stuff.h"

TILE_DATA selected_tile = TILE_GRASS;

#define SAVE_FOLDER "maps/"

int SelectedBiomeID = 1;
int EnemyPoolID = 1;
int MapID = 1;

/*
Header -> Num1, Num2, Num3
Num1 = BiomeId
Num2 = EnemyPoolId
Num3 = MapId
Then its all Tile Ids seperated by commas
*/
void SaveMap()
{
    //TODO add save function

    char file_contents[16384] = { 0 };
    //Making Header
    const char * Header = TextFormat(
        "%d\n%d\n%d\n", 
        SelectedBiomeID, EnemyPoolID, MapID
    );

    int position = 0;

    TextAppend(
        file_contents,
        Header,
        &position
    );

    //Making rest of file
    for (unsigned int row = 0; row < MAP_TILE_SIZE; row++)
    {
        char row_contents[1024] = {0};
        int row_pos = 0;
        for (unsigned int col = 0; col < MAP_TILE_SIZE; col++)
        {
            if(col < MAP_TILE_SIZE - 1)
            {
                TextAppend(row_contents, TextFormat("%d, ", GAME_MAP[row][col]), &row_pos);
            } else 
            {
                TextAppend(row_contents, TextFormat("%d\n", GAME_MAP[row][col]), &row_pos);
            }
        }
        TextAppend(
            file_contents,
            row_contents,
            &position
        );
    }

    SaveFileData(
        TextFormat(
            "%smap%d.map",
            SAVE_FOLDER,
            MapID
        ), 
        file_contents, 
        position
    );
}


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

    if(IsKeyPressed(KEY_F1))
    {
        SaveMap();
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

#endif // __LEVEL_EDITOR_H__
