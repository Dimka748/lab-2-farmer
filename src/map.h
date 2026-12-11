#ifndef MAP_H
#define MAP_H

#include "player.h" // <--- ЭТА СТРОКА ОБЯЗАТЕЛЬНА! Она подтягивает Player
#include "utils.h"

// Константы карты
#define MAP_MIN_SIZE 8
#define MAP_MAX_SIZE 30
#define TREE_CHANCE 15
#define STONE_CHANCE 10
#define RUNE_CHANCE 10

// Вариант 6: Перечисление биомов
typedef enum {
    BIOME_WOODS = 0,  
    BIOME_SWAMP,      
    BIOME_RUINS,      
    BIOME_CRYSTAL     
} Biome;

// Структура карты
typedef struct {
    char **grid;      
    int width;
    int height;
    int current_floor;
    Biome biome;      
    int is_mapped;    
} GameMap;

// Функции
char** create_map(int height, int width);
void free_map(GameMap *map);
void start_adventure(Player *player, int *day, int *hour); // Теперь компилятор знает Player

#endif