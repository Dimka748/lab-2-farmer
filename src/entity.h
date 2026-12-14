#ifndef ENTITY_H
#define ENTITY_H

#include "utils.h"
#include "player.h"
#include "map.h"

// Перечисление типов объектов (Вариант 6 лабы)
typedef enum {
    ENT_TREE = 0,     // Дерево (символ T)
    ENT_ROCK,         // Камень (символ R)
    ENT_HEAL,         // Аптечка/ягоды (символ +)
    ENT_MONSTER       // Монстр (символ M)
} EntityType;

// Структура сущности
typedef struct {
    EntityType type;
    char symbol;      // Символ на карте
    int x, y;         // Координаты
    int hp, max_hp;   // Прочность / здоровье
    int attack;       // Урон монстра (0 для ресурсов)
    int drop_item_id; // ID предмета из items.txt
    int is_alive;     // 1 - жив, 0 - уничтожен

    // ===== ВАРИАНТ 7: Эффекты =====
    int is_stunned;   // 1 - оглушен (пропускает удар)
    int bleed_damage; // Урон от кровотечения
    int bleed_turns;  // Оставшиеся ходы кровотечения
} Entity;

// Прототипы
Entity* generate_entities(GameMap *map, int *entity_count);
void free_entities(Entity *entities);
void interact_with_entity(Player *p, Entity *e, GameMap *map, char *event_msg);
void update_entities_effects(Entity *entities, int count);

#endif