#if !defined(__GAME_STUFF_H__)
#define __GAME_STUFF_H__

#include <raylib.h>

#define MAP_TILE_LENGTH 60
#define TTI(text) TextToInteger(TextRemoveSpaces(text))


int TILE_SIZE = 20;

Vector2 CameraPos = {
    .x = 0,
    .y = 0
};

Vector2 TeleportPos;

//Gflags are needed in this file.
typedef enum
{
    GFLAG_ENEMY_SPAWN,
    GFLAG_TRIGGER_FIGHT,
    GFLAG_END_FIGHT,
    GFLAG_GAME_OVER,
    GFLAG_TELEPORT_PLAYER,
    GFLAG_LENGTH
} GFLAG_NAMES;

bool GFLAGS[GFLAG_LENGTH];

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

TILE_DATA GAME_MAP[MAP_TILE_LENGTH][MAP_TILE_LENGTH];
MapCoords spawn_pos;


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
    GAME_MAP[59][59] = TILE_ROCK;
}

Vector2 LocalToDrawCoords(const Vector2 target)
{
    return (Vector2){
        .x = target.x - CameraPos.x,
        .y = target.y - CameraPos.y,
    };
}

Vector2 DrawCoordsToLocal(const Vector2 target)
{
    return (Vector2){
        .x = target.x + CameraPos.x,
        .y = target.y + CameraPos.y
    };
}


void DrawMap(TILE_DATA Map[MAP_TILE_LENGTH][MAP_TILE_LENGTH], int size)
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
            const Vector2 draw_local_pos = {
                .x = col * TILE_SIZE,
                .y = row * TILE_SIZE
            };

            DrawTextureV(
                TILE_TEXTURE[Map[row][col]],
                LocalToDrawCoords(draw_local_pos),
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
    if(coords.x >= MAP_TILE_LENGTH || coords.y >= MAP_TILE_LENGTH) coords = INVALID_MAP_COORDS;
    
    return coords;
}

void MoveCamera(const Vector2 player_pos)
{
    const int c_x = GetScreenWidth() / 2 / TILE_SIZE;
    const int c_y = GetScreenHeight() / 2 / TILE_SIZE;
    const float min_x = TILE_SIZE * c_x - GetScreenWidth() / 2;
    const float min_y = TILE_SIZE * c_y - GetScreenHeight() / 2;
    const float max_x = TILE_SIZE * (MAP_TILE_LENGTH - c_x) - GetScreenWidth() / 2;
    const float max_y = TILE_SIZE * (MAP_TILE_LENGTH - c_y) - GetScreenHeight() / 2;
    CameraPos = player_pos;
    CameraPos.x -= GetScreenWidth() / 2;
    CameraPos.y -= GetScreenHeight() / 2;
    if(CameraPos.x < min_x) CameraPos.x = min_x;
    if(CameraPos.y < min_y) CameraPos.y = min_y;
    if(CameraPos.x > max_x) CameraPos.x = max_x;
    if(CameraPos.y > max_y) CameraPos.y = max_y;
}


void LoadMap(char * file_path)
{
    //TODO add loading map
    char * file_contents = LoadFileText(
        file_path
    );
    unsigned int biome_id = 0u;
    unsigned int enemy_pool_id = 0u;
    unsigned int map_id = 0u;

    int line_count;
    char ** lines = LoadTextLines(file_contents, &line_count);
    
    int split_count;
    char ** header_line = TextSplit(lines[0], ',', &split_count);
    if(split_count > 3)
    {
        TraceLog(LOG_FATAL, "More values in header line: 0 of map file\n");
    }else if(split_count < 3)
    {
        TraceLog(LOG_FATAL, "Could not split header line: 0 of map file\n");
    }

    biome_id = TTI(header_line[0]);
    enemy_pool_id = TTI(header_line[1]);
    map_id = TTI(header_line[2]);

    header_line = TextSplit(lines[1], ',', &split_count);
    if(split_count > 2)
    {
        TraceLog(LOG_FATAL, "More values in header line: 1 of map file\n");
    }else if(split_count < 2)
    {
        TraceLog(LOG_FATAL, "Could not split header line: 1 of map file\n");
    }

    spawn_pos.x = TTI(header_line[0]);
    spawn_pos.y = TTI(header_line[1]);

    TeleportPos.x = (float) spawn_pos.x * TILE_SIZE;
    TeleportPos.y = (float) spawn_pos.y * TILE_SIZE;
    GFLAGS[GFLAG_TELEPORT_PLAYER] = true;
    
    for (unsigned int row = 0; row < MAP_TILE_LENGTH; row++)
    {
        char ** map_data_line = TextSplit(lines[2 + row], ',', &split_count);
        if(split_count > MAP_TILE_LENGTH)
        {
            TraceLog(LOG_FATAL, "More values in Map Data map file\n");
        }else if(split_count < MAP_TILE_LENGTH)
        {
            TraceLog(LOG_FATAL, "Could not split Map Data of map file\n");
        }
        
        for (unsigned int col = 0; col < split_count; col++)
        {
            //It breaks if I dont remove spaces.   
            GAME_MAP[row][col] = TTI(map_data_line[col]);   
        }
        
    }
    
    //FIXME does not load correctly the line data
    UnloadTextLines(lines, line_count);
    UnloadFileText(file_contents);
}

#endif // __GAME_STUFF_H__
