#ifndef MAP_H
#define MAP_H

#include "utils.h"

// Константы карты
#define MAP_MIN_SIZE 8
#define MAP_MAX_SIZE 30
#define TREE_CHANCE 15
#define STONE_CHANCE 10
#define RUNE_CHANCE 10

// ТВОЙ ВАРИАНТ 6: Перечисление биомов
typedef enum {
    BIOME_WOODS = 0,  // Редколесье (обычный)
    BIOME_SWAMP,      // Топь (шаг дороже)
    BIOME_RUINS,      // Каменные руины (много камней)
    BIOME_CRYSTAL     // Кристальная пещера (много золота)
} Biome;

// Структура карты
typedef struct {
    char **grid;      // Двумерный массив
    int width;
    int height;
    int current_floor;
    Biome biome;      // Текущий биом
    int is_mapped;    // Зарисован ли этаж (0 или 1)
} GameMap;

// Прототипы
char** create_map(int height, int width);
void free_map(GameMap *map);
void start_adventure(int *day, int *hour);

#endif