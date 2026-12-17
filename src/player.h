#ifndef PLAYER_H
#define PLAYER_H

#include "utils.h"

typedef enum {
    SLOT_HEAD = 0,
    SLOT_BODY,
    SLOT_BOOTS,
    SLOT_COUNT
} EquipSlot;

typedef struct {
    char name[MAX_NAME_LEN];
    EquipSlot slot;
    int bonus_hp;
    int bonus_stamina;
    int is_equipped;
} Equipment;

// ===== НОВОЕ (ЛР7): Статистика =====
typedef struct {
    int steps;              // Всего шагов в походах
    int resources;          // Добыто деревьев и камней
    int heals_collected;    // Собрано аптечек (+)
    int monsters_killed;    // Побеждено монстров
    int max_floor;          // Максимальный этаж
    int max_damage_dealt;   // Макс. нанесённый урон за удар
    int max_damage_taken;   // Макс. полученный урон за удар
    int min_floor_time;     // Мин. время прохождения этажа (сек), 0 = нет рекорда
    long total_time;        // Суммарное реальное время в игре (сек)
} Stats;

// ===== НОВОЕ (ЛР7): Достижение (Вариант 1) =====
typedef struct {
    char name[64];
    char description[128];
    int unlocked;           // 0 или 1
    int reward_gold;        // Награда золотом
    int reward_hp;          // Награда к max_hp
    int reward_stamina;     // Награда к max_stamina
} Achievement;

typedef struct {
    char name[MAX_FARMER_NAME];
    int hp;
    int max_hp;
    int stamina;
    int max_stamina;
    int gold;
    int inventory[INVENTORY_SIZE];
    Equipment equip_slots[SLOT_COUNT];
    int maps_count;
    int attack;
    int defense;

    // ===== ЭФФЕКТЫ =====
    int bleed_damage;
    int bleed_turns;
    int is_stunned;

    // ===== НОВОЕ (ЛР7) =====
    Stats stats;
    Achievement achievements[MAX_ACHIEVEMENTS];
} Player;

Player* create_player(void);
void free_player(Player *p);
void show_player_card(Player *p, int day, int hour);
void manage_equipment(Player *p);
void show_stats(Player *p);
void check_achievements(Player *p);

#endif