#if !defined(__PLAYER_H__)
#define __PLAYER_H__

#include <raylib.h>
#include "game_stuff.h"
#include "flags.h"

typedef struct player
{
    Vector2 position;
    float speed;
    MapCoords TilePos;
    BATTLE_STATS b_stats;
} OW_PLAYER_DATA;

OW_PLAYER_DATA Ow_Player = {
    .position = {0.f, 0.f},
    .speed = 50.f,
    .TilePos =
    {
        .x = 0,
        .y = 0
    },
    .b_stats =
    {
        .resistance = 5, 
        .health = 60, 
        .max_health = 60,
        .damage = 15 
    }
};

bool Is_Player_On_Grass()
{
    const int x = Ow_Player.TilePos.x;
    const int y = Ow_Player.TilePos.y;
    //out of bounds
    if(x < 0 || x >= MAP_TILE_LENGTH) return false;
    if(y < 0 || y >= MAP_TILE_LENGTH) return false;
    return GAME_MAP[y][x] == TILE_GRASS;
}

void MoveOWPlayer(float dt)
{
    Vector2 direction = {0.f, 0.f};

    int moving_speed = Ow_Player.speed;
    if(IsKeyDown(KEY_LEFT_SHIFT)) moving_speed *= 2;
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
    const Vector2 new_pos = {
        .x = Ow_Player.position.x + direction.x * moving_speed * dt,
        .y = Ow_Player.position.y + direction.y * moving_speed * dt
    };
    MapCoords mp_coords = VecToMapCoords(new_pos);

    if(GAME_MAP[mp_coords.y][mp_coords.x] == TILE_ROCK) return;
    
    if(AreMapCoordsNotValid(mp_coords))
    {
        //Ow_Player.TilePos.x = 0;
        //Ow_Player.TilePos.y = 0;
    } else
    {
        Ow_Player.TilePos = mp_coords;
        Ow_Player.position = new_pos;
    }
    
    if(Is_Player_On_Grass())
    {
        GFLAGS[GFLAG_ENEMY_SPAWN] = true;
    }
}

void TeleportPlayer(Vector2 pos)
{
    Ow_Player.position = pos;
}


void UpdatePlayer(float dt)
{
    MoveOWPlayer(dt);
}

void DrawPlayer()
{
    const Vector2 draw_local_pos = {
        .x = Ow_Player.position.x - TILE_SIZE / 2,
        .y = Ow_Player.position.y - 2 * TILE_SIZE
    };
    DrawTextureV(
        PLAYER_TEXTURE,
        LocalToDrawCoords(draw_local_pos),
        WHITE  
    );
}

void AddToPlayerHealth(int amount)
{
    Ow_Player.b_stats.health += amount;

    if(Ow_Player.b_stats.health <= 0)
    {
        GFLAGS[GFLAG_GAME_OVER] = true;
    }

    if(Ow_Player.b_stats.health > Ow_Player.b_stats.max_health)
    {
        Ow_Player.b_stats.health = Ow_Player.b_stats.max_health;
    }
}

#endif // __PLAYER_H__
