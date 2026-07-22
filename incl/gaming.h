#if !defined(__GAMING_H__)
#define __GAMING_H__

#include "game_stuff.h"
#include "player.h"
#include "fight.h"
#include "debug.h"

void Update(float dt)
{
    UpdateFlags();

    switch (CurrentGameState)
    {
        default:
        case GS_OVERWORLD:
        UpdatePlayer(dt);
        MoveCamera(Ow_Player.position);
        
        break;

        case GS_FIGHTING:
        UpdateFight();
        break;
    }

    //Debug
    DBG_RTRN
    DebugControls();
}

void Draw()
{
    switch (CurrentGameState)
    {
        default:
        case GS_OVERWORLD:
        DrawMap(GAME_MAP, MAP_TILE_LENGTH);
        DrawPlayer();
        break;
    
        case GS_FIGHTING:
        DrawFight();
        break;
    }
    
    
    //Debug
    DBG_RTRN
    DrawFlags();
    DrawPlayerPos();
}

#endif // __GAMING_H__
