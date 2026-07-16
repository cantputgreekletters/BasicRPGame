#if !defined(__FIGHT_H__)
#define __FIGHT_H__

#include <raylib.h>
#include "player.h"
#include "flags.h"


typedef enum
{
    ENM_SLIME
} ENEMY_IDS;

typedef enum
{
    BB_FIGHT,
    BB_RUN,

    BATTLE_BUTTON_LENGTH
} BATTLE_BUTTON;

BATTLE_BUTTON selected_battle_button = BB_FIGHT;

BATTLE_STATS current_enemy;
bool is_player_turn = false;

BATTLE_STATS GetEnemyStats(ENEMY_IDS enemy_id)
{
    BATTLE_STATS stats;

    switch (enemy_id)
    {
        default:
        case ENM_SLIME:
            stats.resistance = 1;
            stats.health = 20;
            stats.damage = 10;
            break;
    }

    stats.max_health = stats.health;
    return stats;
}

/*
Always positive
*/
int CalcDamage(BATTLE_STATS Reciever, BATTLE_STATS Dealer)
{
    int amount = Dealer.damage - Reciever.resistance;
    if(amount < 0) amount = 1;
    return amount;
}

void AddToFoeHealth(int amount)
{
    current_enemy.health += amount;
    if(current_enemy.health <= 0)
    {
        GFLAGS[GFLAG_END_FIGHT] = true;
    }
}
void InitCombat()
{
    current_enemy = GetEnemyStats(ENM_SLIME);
    is_player_turn = true;
    selected_battle_button = BB_FIGHT;
}

void UpdatePlayerFMenu()
{
    if(IsKeyPressed(KEY_LEFT))
    {
        selected_battle_button -- ;
        selected_battle_button %= BATTLE_BUTTON_LENGTH;
    }
    if(IsKeyPressed(KEY_RIGHT))
    {
        selected_battle_button ++ ;
        selected_battle_button %= BATTLE_BUTTON_LENGTH;
    }
    if(IsKeyPressed(KEY_ENTER))
    {
        switch (selected_battle_button)
        {
            default:
            case BB_FIGHT:
                int damage = CalcDamage(current_enemy, Ow_Player.b_stats);
                AddToFoeHealth(- damage);
                is_player_turn = false;
                break;

            case BB_RUN:
                if(GetRandomValue(0,1) == 0)
                {
                    GFLAGS[GFLAG_END_FIGHT] = true;
                } else 
                {
                    is_player_turn = false;
                }
                break;
        }
        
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
        AddToPlayerHealth(- CalcDamage(Ow_Player.b_stats, current_enemy));
        is_player_turn = true;
    }
}

void DrawMenu()
{
    const int init_pos_x = 100;
    const int init_pos_y = 300;
    const int button_width = 100;
    const int button_height = 20;

    const Color default_outline_clr = ORANGE;
    const Color selected_outline_clr = BLUE;

    //TODO center texts
    DrawText(
        "Fight", 
        init_pos_x,
        init_pos_y,
        button_height, 
        WHITE
    );

    DrawText(
        "Run", 
        init_pos_x + button_width,
        init_pos_y,
        button_height,
        WHITE
    );

    //Fight Button Outline
    DrawRectangleLines(
        init_pos_x, 
        init_pos_y, 
        button_width, 
        20, 
        selected_battle_button == BB_FIGHT ? selected_outline_clr : default_outline_clr
    );

    //Run Button Outline
    DrawRectangleLines(
        init_pos_x + button_width, 
        init_pos_y, 
        button_width, 
        20, 
        selected_battle_button == BB_RUN ? selected_outline_clr : default_outline_clr
    );
}

void DrawFight()
{
    //DrawPlayer
    //DrawSlime

    //Draw UI
    const char * plr_hlth_txt = TextFormat("Player health = %i", Ow_Player.b_stats.health);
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
