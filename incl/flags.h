#if !defined(__FLAGS__H_)
#define __FLAGS__H_

#include "game_stuff.h"

typedef enum
{
    GFLAG_ENEMY_SPAWN,
    GFLAG_TRIGGER_FIGHT,
    GFLAG_END_FIGHT,
    GFLAG_GAME_OVER,
    GFLAG_LENGTH
} GFLAG_NAMES;

bool GFLAGS[GFLAG_LENGTH];

void InitCombat(); //foreward declaration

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
    
}



#endif // __FLAGS__H_
