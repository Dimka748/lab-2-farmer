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

// ===== Прототипы =====
int read_number(const char *text);
void read_string(const char *prompt, char *buf, int size);

#endif