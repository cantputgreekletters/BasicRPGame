#if !defined(__FLAGS__H_)
#define __FLAGS__H_

#include "game_stuff.h"

void InitCombat(); //foreward declaration
void TeleportPlayer(Vector2 pos); // foreward declaration

void UpdateFlags()
{
    if(GFLAGS[GFLAG_TRIGGER_FIGHT])
    {
        GFLAGS[GFLAG_TRIGGER_FIGHT] = false;
        CurrentGameState = GS_FIGHTING;
        InitCombat();
    }
    if(GFLAGS[GFLAG_ENEMY_SPAWN])
    {
        GFLAGS[GFLAG_ENEMY_SPAWN] = false;
        if(GetRandomValue(0,1000) == 50) GFLAGS[GFLAG_TRIGGER_FIGHT] = true;
    }
    if(GFLAGS[GFLAG_END_FIGHT])
    {
        GFLAGS[GFLAG_END_FIGHT] = false;
        CurrentGameState = GS_OVERWORLD;
    }
    if(GFLAGS[GFLAG_TELEPORT_PLAYER])
    {
        GFLAGS[GFLAG_TELEPORT_PLAYER] = false;
        TeleportPlayer(TeleportPos);
    }
    
}



#endif // __FLAGS__H_
