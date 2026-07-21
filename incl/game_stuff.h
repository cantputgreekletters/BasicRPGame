#if !defined(__GAME_STUFF_H__)
#define __GAME_STUFF_H__

#include <raylib.h>

#define MAP_TILE_SIZE 60

int TILE_SIZE = 20;

typedef struct
{
    int resistance;
    int health;
    int max_health;
    int damage;
} BATTLE_STATS;

typedef struct 
{
    int x;
    int y;
} MapCoords;

#define INVALID_MAP_COORDS (MapCoords){ .x = -1, .y = -1 }

static inline bool AreMapCoordsNotValid(MapCoords coord) 
{
    return (coord.x == -1 || coord.y == -1);
}



typedef enum
{
    TILE_DIRT,
    TILE_GRASS,
    TILE_ROCK,

    TILE_DATA_LENGTH //only for coding stuff
}TILE_DATA;

/*
const Color TILE_COLORS[TILE_DATA_LENGTH] = {
    BROWN,
    GREEN,
    GRAY
};
*/

Texture2D PLAYER_TEXTURE;
Texture2D TILE_TEXTURE[TILE_DATA_LENGTH];

TILE_DATA GAME_MAP[MAP_TILE_SIZE][MAP_TILE_SIZE];

typedef enum {
    GS_OVERWORLD,
    GS_FIGHTING
}GAME_STATE;

GAME_STATE CurrentGameState;

void LoadTextures()
{
    PLAYER_TEXTURE = LoadTexture("Textures/Player/Player.png");
    TILE_TEXTURE[TILE_DIRT] = LoadTexture("Textures/Tiles/Dirt.png");
    TILE_TEXTURE[TILE_GRASS] = LoadTexture("Textures/Tiles/Grass.png");
    TILE_TEXTURE[TILE_ROCK] = LoadTexture("Textures/Tiles/Rock.png");
}

void INIT_GAME_MAP()
{
    for (int i = TILE_SIZE / 2; i < TILE_SIZE *3/4; i++)
    {
        for (int j = TILE_SIZE / 2; j < TILE_SIZE *3/4; j++)
        {
            GAME_MAP[i][j] = TILE_GRASS;
        }
    }

    GAME_MAP[10][10] = TILE_ROCK;
}

void DrawMap(TILE_DATA Map[MAP_TILE_SIZE][MAP_TILE_SIZE], int size)
{
    for (int row = 0; row < size; row++)
    {
        for(int col = 0; col < size; col ++)
        {
            /*
            DrawRectangle(
                col * TILE_SIZE,
                row * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE,
                TILE_COLORS[Map[row][col]]
            );
            */
            DrawTexture(
                TILE_TEXTURE[Map[row][col]],
                col * TILE_SIZE,
                row * TILE_SIZE,
                WHITE
            );
        }

    }
}

MapCoords VecToMapCoords(Vector2 vec)
{
    MapCoords coords;
    coords.x = (int)vec.x / TILE_SIZE;
    coords.y = (int)vec.y / TILE_SIZE;

    if(coords.x < 0 || coords.y < 0) coords = INVALID_MAP_COORDS;
    if(coords.x >= MAP_TILE_SIZE || coords.y >= MAP_TILE_SIZE) coords = INVALID_MAP_COORDS;
    
    return coords;
}

void LoadMap(char * file_path)
{
    char * file_contents = LoadFileText(
        file_path
    );
    
    
}

#endif // __GAME_STUFF_H__
