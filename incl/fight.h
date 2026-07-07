#if !defined(__FIGHT_H__)
#define __FIGHT_H__

#include <raylib.h>
#include "player.h"
#include "flags.h"


typedef struct 
{
    int resistance;
    int health;
    int damage;
} FOE_STATS;

typedef enum
{
    ENM_SLIME
} ENEMY_IDS;

FOE_STATS current_enemy;
bool is_player_turn = false;

FOE_STATS GetEnemyStats(ENEMY_IDS enemy_id)
{
    FOE_STATS stats;

    switch (enemy_id)
    {
        default:
        case ENM_SLIME:
            stats.resistance = 1;
            stats.health = 20;
            stats.damage = 10;
            break;
    }

    return stats;
}

void AddToFoeHealth(int amount)
{
    current_enemy.health += amount;
    if(current_enemy.health <= 0)
    {
        GFLAGS[GFLAG_END_FIGHT] = true;
    }
}

void FoeTakeDamage(int amount)
{
    AddToFoeHealth(current_enemy.resistance - amount);
}

void InitCombat()
{
    current_enemy = GetEnemyStats(ENM_SLIME);
    is_player_turn = true;
}

void UpdatePlayerFMenu()
{
    if(IsKeyPressed(KEY_ENTER))
    {
        FoeTakeDamage(Ow_Player.damage);
        is_player_turn = false;
    }
}

void UpdateFight()
{
    if(is_player_turn)
    {
        UpdatePlayerFMenu();
    }else
    {
        //TODO add a delay
        PlayerRecieveDamage(current_enemy.damage);
        is_player_turn = true;
    }
}

void DrawMenu()
{
    DrawText("Attack", 100, 300, 20, WHITE);
    int txt_width = MeasureText("Attack", 20);

    DrawRectangleLines(100, 300, txt_width, 20, ORANGE);
}

void DrawFight()
{
    //DrawPlayer
    //DrawSlime

    //Draw UI
    const char * plr_hlth_txt = TextFormat("Player health = %i", Ow_Player.health);
    const char * enm_hlth_txt = TextFormat("Foe health = %i", current_enemy.health);
    DrawText(plr_hlth_txt, 300, 100, 16, WHITE);
    DrawText(enm_hlth_txt, 300, GetScreenHeight() - 100, 16, WHITE);
    if(is_player_turn)
    {
        DrawMenu();
    }else
    {
        //Nothing (yet)
    }

}

#endif // __FIGHT_H__
