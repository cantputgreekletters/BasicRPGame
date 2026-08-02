#if !defined(__LEVEL_EDITOR_H__)
#define __LEVEL_EDITOR_H__

#include "game_stuff.h"

TILE_DATA selected_tile = TILE_GRASS;

#define SAVE_FOLDER "maps/"

int SelectedBiomeID = 1;
int EnemyPoolID = 1;
int MapID = 1;


Vector2 screen_pos;

/*
Header -> Num1, Num2, Num3 \n index_x, index_y
Num1 = BiomeId
Num2 = EnemyPoolId
Num3 = MapId
(index_x, index_y) = spawn position
Then its all Tile Ids seperated by commas
*/
void SaveMap()
{
    //TODO add save function

    char file_contents[16384] = { 0 };
    //Making Header
    const char * Header = TextFormat(
        "%d, %d, %d\n%d, %d\n", 
        SelectedBiomeID, EnemyPoolID, MapID, spawn_pos.x, spawn_pos.y
    );

    int position = 0;

    TextAppend(
        file_contents,
        Header,
        &position
    );

    //Making rest of file
    for (unsigned int row = 0; row < MAP_TILE_LENGTH; row++)
    {
        char row_contents[1024] = {0};
        int row_pos = 0;
        for (unsigned int col = 0; col < MAP_TILE_LENGTH; col++)
        {
            if(col < MAP_TILE_LENGTH - 1)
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

void MoveCameraMod(float dt)
{
    Vector2 direction = {0.f, 0.f};
    if(IsKeyDown(KEY_A))
    {
        direction.x = -1.f;
    } else if(IsKeyDown(KEY_D))
    {
        direction.x = 1.f;
    }
    if(IsKeyDown(KEY_W))
    {
        direction.y = -1.f;
    } else if(IsKeyDown(KEY_S))
    {
        direction.y = 1.f;
    }
    if(direction.x == 0.f && direction.y == 0.f) return;

    const float moving_speed = 500.f;

    screen_pos.x += direction.x * moving_speed * dt;
    screen_pos.y += direction.y * moving_speed * dt;

    const float min_x = 0.f;
    const float min_y = 0.f;
    const float max_x = MAP_TILE_LENGTH * TILE_SIZE;
    const float max_y = MAP_TILE_LENGTH * TILE_SIZE;

    if(screen_pos.x < min_x) screen_pos.x = min_x;
    if(screen_pos.y < min_y) screen_pos.y = min_y;

    if(screen_pos.x > max_x) screen_pos.x = max_x;
    if(screen_pos.y > max_y) screen_pos.y = max_y;

    MoveCamera(screen_pos);
}

void Update(float dt)
{
    MoveCameraMod(dt);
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
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        const Vector2 mouse_pos = GetMousePosition();
        const MapCoords coords = VecToMapCoords(DrawCoordsToLocal(mouse_pos));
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
    if(IsKeyPressed(KEY_F2))
    {
        const Vector2 mouse_pos = GetMousePosition();
        const MapCoords coords = VecToMapCoords(DrawCoordsToLocal(mouse_pos));
        if(AreMapCoordsNotValid(coords))
        {
            return;
        }
        spawn_pos = coords;
    }
}

void Draw()
{
    //Draw Map
    DrawMap(GAME_MAP, MAP_TILE_LENGTH);
    //Draw Ui

    DrawText(
        TextFormat("Selected Tile = %d", selected_tile),
        0, 0,
        20,
        WHITE
    );
    DrawText(
        TextFormat("Spawn position = (%d, %d)", spawn_pos.x, spawn_pos.y),
        0, 20,
        20,
        WHITE
    );

    #if !defined(DEBUG_MODE_)
    return;
    #endif // DEBUG_MODE_
    
    DrawCircleV(LocalToDrawCoords(screen_pos), 5, RED);
}

#endif // __LEVEL_EDITOR_H__
