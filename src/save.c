#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "save.h"

int save_player(Player *p) {
    if (p == NULL) {
        printf("Нет персонажа для сохранения!\n");
        return 0;
    }
    FILE *f = fopen(SAVE_FILE, "w");
    if (f == NULL) {
        printf("Ошибка: не удалось открыть %s для записи.\n", SAVE_FILE);
        return 0;
    }

    // Имя
    fprintf(f, "%s\n", p->name);
    // Статы и золото
    fprintf(f, "%d %d %d %d %d\n", p->hp, p->max_hp, p->stamina, p->max_stamina, p->gold);
    // Боевые статы и карты
    fprintf(f, "%d %d %d\n", p->attack, p->defense, p->maps_count);

    // Инвентарь
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        fprintf(f, "%d ", p->inventory[i]);
    }
    fprintf(f, "\n");

    // Экипировка (пустые имена пишем как EMPTY)
    for (int i = 0; i < SLOT_COUNT; i++) {
        if (strlen(p->equip_slots[i].name) == 0) {
            fprintf(f, "EMPTY %d %d %d\n",
                    p->equip_slots[i].bonus_hp,
                    p->equip_slots[i].bonus_stamina,
                    p->equip_slots[i].is_equipped);
        } else {
            fprintf(f, "%s %d %d %d\n",
                    p->equip_slots[i].name,
                    p->equip_slots[i].bonus_hp,
                    p->equip_slots[i].bonus_stamina,
                    p->equip_slots[i].is_equipped);
        }
    }

    // Статистика
    fprintf(f, "%d %d %d %d %d %d %d %d %ld\n",
            p->stats.steps, p->stats.resources, p->stats.heals_collected,
            p->stats.monsters_killed, p->stats.max_floor,
            p->stats.max_damage_dealt, p->stats.max_damage_taken,
            p->stats.min_floor_time, p->stats.total_time);

    // Достижения (только флаги unlocked)
    for (int i = 0; i < MAX_ACHIEVEMENTS; i++) {
        fprintf(f, "%d ", p->achievements[i].unlocked);
    }
    fprintf(f, "\n");

    fclose(f);
    printf("Персонаж сохранён в %s\n", SAVE_FILE);
    return 1;
}

int load_player(Player **p, int *day, int *hour) {
    FILE *f = fopen(SAVE_FILE, "r");
    if (f == NULL) {
        printf("ОШИБКА: файл %s не найден!\n", SAVE_FILE);
        return 0;
    }

    Player *np = (Player*)malloc(sizeof(Player));
    if (np == NULL) {
        fclose(f);
        return 0;
    }

    char buf[256];
    if (fgets(buf, sizeof(buf), f) == NULL) {
        printf("ОШИБКА: файл пуст.\n");
        free(np); fclose(f); return 0;
    }
    buf[strcspn(buf, "\n")] = '\0';
    strcpy(np->name, buf);

    if (fscanf(f, "%d %d %d %d %d", &np->hp, &np->max_hp, &np->stamina, &np->max_stamina, &np->gold) != 5) {
        printf("ОШИБКА: не читаются базовые статы.\n");
        free(np); fclose(f); return 0;
    }
    if (fscanf(f, "%d %d %d", &np->attack, &np->defense, &np->maps_count) != 3) {
        printf("ОШИБКА: не читаются боевые статы.\n");
        free(np); fclose(f); return 0;
    }

    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (fscanf(f, "%d", &np->inventory[i]) != 1) {
            printf("ОШИБКА: не читается инвентарь.\n");
            free(np); fclose(f); return 0;
        }
    }

    for (int i = 0; i < SLOT_COUNT; i++) {
        if (fscanf(f, "%31s %d %d %d", np->equip_slots[i].name,
                   &np->equip_slots[i].bonus_hp,
                   &np->equip_slots[i].bonus_stamina,
                   &np->equip_slots[i].is_equipped) != 4) {
            printf("ОШИБКА: не читается экипировка.\n");
            free(np); fclose(f); return 0;
        }
        if (strcmp(np->equip_slots[i].name, "EMPTY") == 0) {
            np->equip_slots[i].name[0] = '\0';
        }
    }

    if (fscanf(f, "%d %d %d %d %d %d %d %d %ld",
               &np->stats.steps, &np->stats.resources, &np->stats.heals_collected,
               &np->stats.monsters_killed, &np->stats.max_floor,
               &np->stats.max_damage_dealt, &np->stats.max_damage_taken,
               &np->stats.min_floor_time, &np->stats.total_time) != 9) {
        printf("ОШИБКА: не читается статистика.\n");
        free(np); fclose(f); return 0;
    }

    for (int i = 0; i < MAX_ACHIEVEMENTS; i++) {
        if (fscanf(f, "%d", &np->achievements[i].unlocked) != 1) {
            printf("ОШИБКА: не читаются достижения.\n");
            free(np); fclose(f); return 0;
        }
    }

    // Восстанавливаем тексты достижений
    Achievement def_ach[MAX_ACHIEVEMENTS] = {
        {"Первая кровь",     "Победить 1 монстра",             0,   0, 0, 10},
        {"Лесоповал",        "Добыть 20 ресурсов",             0, 100, 0,  0},
        {"Спелеолог",        "Достичь 5 этажа",                0, 100, 0,  0},
        {"Богач",            "Накопить 500 золота",            0, 100, 0,  0},
        {"Марафонец",        "Пройти 100 шагов",               0, 100, 0,  0},
        {"Гроза монстров",   "Победить 10 монстров",           0, 100, 0,  0},
        {"Травник",          "Собрать 5 аптечек",              0, 100, 0,  0},
        {"Скороход",         "Пройти этаж быстрее 30 сек",     0, 100, 0,  0},
        {"Терминатор",       "Нанести 100 урона за удар",      0, 100, 0,  0},
        {"Бессмертный",      "Выжить, получив 200 урона",      0, 100, 0,  0}
    };
    for (int i = 0; i < MAX_ACHIEVEMENTS; i++) {
        int unlocked = np->achievements[i].unlocked;
        np->achievements[i] = def_ach[i];
        np->achievements[i].unlocked = unlocked;
    }

    // Эффекты сбрасываем
    np->bleed_damage = 0;
    np->bleed_turns = 0;
    np->is_stunned = 0;

    fclose(f);

    if (*p != NULL) {
        free_player(*p);
    }
    *p = np;
    printf("Персонаж загружен из %s! Память выделена по адресу %p\n", SAVE_FILE, (void*)np);
    return 1;
}