#ifndef MAP_H
#define MAP_H

#include "player.h"
#include "utils.h"

#define MAP_MIN_SIZE 8
#define MAP_MAX_SIZE 30
#define TREE_CHANCE 15
#define STONE_CHANCE 10
#define RUNE_CHANCE 10
#define GOLD_MULTIPLIER 10

typedef enum {
    BIOME_WOODS = 0,
    BIOME_SWAMP,
    BIOME_RUINS,
    BIOME_CRYSTAL
} Biome;

typedef struct {
    char **grid;
    int width;
    int height;
    int current_floor;
    Biome biome;
    int is_mapped;
} GameMap;

char** create_map(int height, int width);
void free_map(GameMap *map);
void start_adventure(Player *player, int *day, int *hour);
void sell_maps(Player *player);

#endif