#ifndef ENTITY_H
#define ENTITY_H

#include "utils.h"
#include "player.h"
#include "map.h"

typedef enum {
    ENT_TREE = 0,
    ENT_ROCK,
    ENT_HEAL,
    ENT_MONSTER
} EntityType;

typedef struct {
    EntityType type;
    char symbol;
    int x, y;
    int hp, max_hp;
    int attack;
    int drop_item_id;
    int is_alive;

    // Вариант 7
    int is_stunned;
    int bleed_damage;
    int bleed_turns;
} Entity;

Entity* generate_entities(GameMap *map, int *entity_count);
void free_entities(Entity *entities);
void interact_with_entity(Player *p, Entity *e, GameMap *map, char *event_msg, int *res_count, int *mon_count);
void update_entities_effects(Entity *entities, int count);

#endif