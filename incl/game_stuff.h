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


typedef enum
{
    TILE_DIRT,
    TILE_GRASS,

    TILE_DATA_LENGTH //only for coding stuff
}TILE_DATA;

const Color TILE_COLORS[TILE_DATA_LENGTH] = {
    BROWN,
    GREEN
};

TILE_DATA GAME_MAP[MAP_TILE_SIZE][MAP_TILE_SIZE];

typedef enum {
    GS_OVERWORLD,
    GS_FIGHTING
}GAME_STATE;

GAME_STATE CurrentGameState;

void INIT_GAME_MAP()
{
    for (int i = TILE_SIZE / 2; i < TILE_SIZE *3/4; i++)
    {
        for (int j = TILE_SIZE / 2; j < TILE_SIZE *3/4; j++)
        {
            GAME_MAP[i][j] = TILE_GRASS;
        }
    }
}

void DrawMap(TILE_DATA Map[MAP_TILE_SIZE][MAP_TILE_SIZE], int size)
{
    for (int row = 0; row < size; row++)
    {
        for(int col = 0; col < size; col ++)
        {
            DrawRectangle(
                col * TILE_SIZE,
                row * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE,
                TILE_COLORS[Map[row][col]]
            );
        }

    }
}




#endif // __GAME_STUFF_H__
