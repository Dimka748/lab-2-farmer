#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entity.h"

Entity* generate_entities(GameMap *map, int *entity_count) {
    int max_entities = (map->width * map->height) / 3;
    Entity *entities = (Entity*)malloc(max_entities * sizeof(Entity));
    if (entities == NULL) return NULL;
    
    *entity_count = 0;
    
    for (int y = 1; y < map->height - 1; y++) {
        for (int x = 1; x < map->width - 1; x++) {
            char cell = map->grid[y][x];
            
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
                    e->drop_item_id = 1;
                } else if (cell == 'R') {
                    e->type = ENT_ROCK;
                    e->hp = 15 + map->current_floor * 3;
                    e->max_hp = e->hp;
                    e->attack = 0;
                    e->drop_item_id = 2;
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
                    continue;
                }
                (*entity_count)++;
            }
        }
    }
    printf("[DEBUG] Сгенерировано сущностей: %d. Память по адресу %p\n", *entity_count, (void*)entities);
    return entities;
}

void free_entities(Entity *entities) {
    if (entities != NULL) {
        printf("Память массива сущностей по адресу %p освобождена\n", (void*)entities);
        free(entities);
    }
}

void interact_with_entity(Player *p, Entity *e, GameMap *map, char *event_msg, int *res_count, int *mon_count) {
    if (!e->is_alive) return;

    if (e->type == ENT_HEAL) {
        p->hp += 20; if (p->hp > p->max_hp) p->hp = p->max_hp;
        p->stamina += 10; if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
        e->is_alive = 0;
        map->grid[e->y][e->x] = '.';
        p->stats.heals_collected++;
        check_achievements(p);
        sprintf(event_msg, "Вы собрали ягоды (+20 HP, +10 Stamina).");
        return;
    }

    int def = (e->type == ENT_MONSTER) ? (map->current_floor) : 0;
    int damage = p->attack - (def / 2);
    if (damage < 1) damage = 1;

    // Статистика макс. урона
    if (damage > p->stats.max_damage_dealt) p->stats.max_damage_dealt = damage;

    int roll = rand() % 100;
    if (roll < STUN_CHANCE) {
        e->is_stunned = 1;
        sprintf(event_msg, "Вы нанесли %d урона и ОГЛУШИЛИ цель!", damage);
    } else if (roll < STUN_CHANCE + BLEED_CHANCE) {
        e->bleed_damage = (damage * BLEED_PERCENT) / 100;
        if (e->bleed_damage < 1) e->bleed_damage = 1;
        e->bleed_turns = 3;
        sprintf(event_msg, "Вы нанесли %d урона и вызвали КРОВОТЕЧЕНИЕ!", damage);
    } else {
        sprintf(event_msg, "Вы нанесли %d урона!", damage);
    }

    e->hp -= damage;

    if (e->hp <= 0) {
        e->is_alive = 0;
        map->grid[e->y][e->x] = '.';
        
        if (e->type == ENT_MONSTER) {
            int reward = 10 * map->current_floor;
            p->gold += reward;
            p->stats.monsters_killed++;
            if (mon_count) (*mon_count)++;
            char buf[100];
            sprintf(buf, " Монстр повержен! +%d золота.", reward);
            strcat(event_msg, buf);
        } else {
            int placed = 0;
            for (int i = 0; i < INVENTORY_SIZE; i++) {
                if (p->inventory[i] == 0) {
                    p->inventory[i] = e->drop_item_id;
                    placed = 1;
                    p->stats.resources++;
                    if (res_count) (*res_count)++;
                    strcat(event_msg, " Ресурс в рюкзаке.");
                    break;
                }
            }
            if (!placed) strcat(event_msg, " Рюкзак полон!");
        }
        check_achievements(p);
        return;
    }

    if (e->type == ENT_MONSTER && e->hp > 0) {
        if (e->is_stunned) {
            strcat(event_msg, " Монстр оглушен!");
            e->is_stunned = 0;
        } else {
            int monster_dmg = e->attack - (p->defense / 2);
            if (monster_dmg < 1) monster_dmg = 1;
            p->hp -= monster_dmg;

            // Статистика макс. полученного урона
            if (monster_dmg > p->stats.max_damage_taken) p->stats.max_damage_taken = monster_dmg;

            char buf[100];
            sprintf(buf, " Монстр ударил на %d HP!", monster_dmg);
            strcat(event_msg, buf);

            int effect_roll = rand() % 100;
            if (effect_roll < 25) {
                p->bleed_damage = 2;
                p->bleed_turns = 4;
                strcat(event_msg, " ВЫ ИСТЕКАЕТЕ КРОВЬЮ (4 хода)!");
            } else if (effect_roll < 40) {
                p->is_stunned = 1;
                strcat(event_msg, " ВЫ ОГЛУШЕНЫ! Пропуск хода!");
            }
            check_achievements(p);
        }
    }
}

void update_entities_effects(Entity *entities, int count) {
    for (int i = 0; i < count; i++) {
        if (!entities[i].is_alive) continue;
        
        if (entities[i].bleed_turns > 0) {
            entities[i].hp -= entities[i].bleed_damage;
            entities[i].bleed_turns--;
            
            if (entities[i].hp <= 0) {
                entities[i].is_alive = 0;
            }
        }
    }
}