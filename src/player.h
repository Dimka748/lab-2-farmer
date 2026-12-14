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

    // ===== НОВОЕ ДЛЯ ЛР6 =====
    int attack;
    int defense;

    // ===== ЭФФЕКТЫ (Вариант 7) =====
    int bleed_damage;
    int bleed_turns;
    int is_stunned;
} Player;

Player* create_player(void);
void free_player(Player *p);
void show_player_card(Player *p, int day, int hour);
void manage_equipment(Player *p);

#endif