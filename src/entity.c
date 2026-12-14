#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entity.h"

// Генерация массива сущностей на карте
Entity* generate_entities(GameMap *map, int *entity_count) {
    int max_entities = (map->width * map->height) / 3; // ~33% площади под объекты
    Entity *entities = (Entity*)malloc(max_entities * sizeof(Entity));
    if (entities == NULL) return NULL;
    
    *entity_count = 0;
    
    for (int y = 1; y < map->height - 1; y++) {
        for (int x = 1; x < map->width - 1; x++) {
            char cell = map->grid[y][x];
            
            // Если клетка не пустая и не является лестницей/руной/героем
            if (cell != '.' && cell != '#' && cell != 'U' && cell != 'D' && cell != '^' && cell != '@') {
                if (*entity_count >= max_entities) break;
                
                Entity *e = &entities[*entity_count];
                e->x = x; e->y = y;
                e->is_alive = 1;
                e->is_stunned = 0;
                e->bleed_damage = 0;
                e->bleed_turns = 0;
                e->symbol = cell;
                
                if (cell == 'T') {
                    e->type = ENT_TREE;
                    e->hp = 10 + map->current_floor * 2; 
                    e->max_hp = e->hp;
                    e->attack = 0;
                    e->drop_item_id = 1; // Дерево
                } else if (cell == 'R') {
                    e->type = ENT_ROCK;
                    e->hp = 15 + map->current_floor * 3;
                    e->max_hp = e->hp;
                    e->attack = 0;
                    e->drop_item_id = 2; // Камень
                } else if (cell == 'M') {
                    e->type = ENT_MONSTER;
                    e->hp = 15 + map->current_floor * 5;
                    e->max_hp = e->hp;
                    e->attack = 3 + map->current_floor;
                    e->drop_item_id = 0;
                } else if (cell == '+') {
                    e->type = ENT_HEAL;
                    e->hp = 1; e->max_hp = 1;
                    e->attack = 0;
                    e->drop_item_id = 0;
                } else {
                    continue; // Неизвестный символ
                }
                
                (*entity_count)++;
            }
        }
    }
    printf("[DEBUG] Сгенерировано сущностей: %d. Память массива по адресу %p\n", *entity_count, (void*)entities);
    return entities;
}

void free_entities(Entity *entities) {
    if (entities != NULL) {
        printf("Память массива сущностей по адресу %p освобождена\n", (void*)entities);
        free(entities);
    }
}

// Заглушки для Шага 3 (пока просто пустые)
void interact_with_entity(Player *p, Entity *e, GameMap *map, char *event_msg) {
    // Будет реализовано на Шаге 3
}

void update_entities_effects(Entity *entities, int count) {
    // Будет реализовано на Шаге 3
}