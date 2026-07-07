#if !defined(__PLAYER_H__)
#define __PLAYER_H__

#include <raylib.h>
#include "game_stuff.h"
#include "flags.h"

typedef struct player
{
    Vector2 position;
    float speed;
    int tilePosX;
    int tilePosY;
    int health;
    int max_health;
    int resistance;
    int damage;
} OW_PLAYER_DATA;

OW_PLAYER_DATA Ow_Player = {
    {0.f, 0.f},
    50.f,
    0.f,
    0.f,
    60, //health
    60, //max health
    5, //resistance
    15 // damage
};

bool Is_Player_On_Grass()
{
    const int x = Ow_Player.tilePosX;
    const int y = Ow_Player.tilePosY;
    //out of bounds
    if(x < 0 || x >= MAP_TILE_SIZE) return false;
    if(y < 0 || y >= MAP_TILE_SIZE) return false;
    return GAME_MAP[y][x] == TILE_GRASS;
}

void MoveOWPlayer(float dt)
{
    Vector2 direction = {0.f, 0.f};

    if(IsKeyDown(KEY_W))
    {
        direction.y = -1.f;
    }else if(IsKeyDown(KEY_S))
    {
        direction.y = 1.f;
    }

    if(IsKeyDown(KEY_A))
    {
        direction.x = -1.f;
    }else if(IsKeyDown(KEY_D))
    {
        direction.x = 1.f;
    }
    if(direction.x == 0.f && direction.y == 0.f) return;
    Ow_Player.position.x += direction.x * Ow_Player.speed * dt;
    Ow_Player.position.y += direction.y * Ow_Player.speed * dt;

    Ow_Player.tilePosX = (int)Ow_Player.position.x / TILE_SIZE;
    Ow_Player.tilePosY = (int)Ow_Player.position.y / TILE_SIZE;

    if(Is_Player_On_Grass())
    {
        GFLAGS[GFLAG_ENEMY_SPAWN] = true;
    }
}


void UpdatePlayer(float dt)
{
    MoveOWPlayer(dt);
}

void DrawPlayer()
{
    int posX = (int) Ow_Player.position.x;
    int posY = (int) Ow_Player.position.y;

    DrawRectangle(posX, posY, 10, 20, WHITE);
    DrawRectangleLines(posX, posY, 10, 20, ORANGE);
}

void AddToPlayerHealth(int amount)
{
    Ow_Player.health += amount;

    if(Ow_Player.health <= 0)
    {
        GFLAGS[GFLAG_GAME_OVER] = true;
    }

    if(Ow_Player.health > Ow_Player.max_health)
    {
        Ow_Player.health = Ow_Player.max_health;
    }
}

void PlayerRecieveDamage(int amount)
{
    AddToPlayerHealth(- (amount - Ow_Player.resistance));
}

#endif // __PLAYER_H__
