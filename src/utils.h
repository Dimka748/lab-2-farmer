#ifndef UTILS_H
#define UTILS_H

// ===== Константы =====
#define INVENTORY_SIZE 10
#define MAX_HOURS 24
#define START_DAY 1
#define START_HOUR 8
#define MAX_FARMER_NAME 32
#define MAX_ITEMS 10
#define MAX_NAME_LEN 32

// ===== Боевые константы  =====
#define BASE_ATTACK 5
#define BASE_DEFENSE 2
#define BLEED_PERCENT 20
#define STUN_CHANCE 15
#define BLEED_CHANCE 15

// ===== Шансы генерации =====
#define MONSTER_CHANCE 10
#define HEAL_CHANCE 10

// ===== Прототипы =====
int read_number(const char *text);
void read_string(const char *prompt, char *buf, int size);
void write_adventure_log(int day, int floor, int resources, int monsters, int gold_change);

// ===== Константы ЛР7 =====
#define MAX_ACHIEVEMENTS 10
#define SAVE_FILE "save.txt"

#endif