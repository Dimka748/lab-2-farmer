#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "player.h"

Player* create_player(void) {
    Player *p = (Player*)malloc(sizeof(Player));
    if (p == NULL) return NULL;
    
    printf("Введите имя фермера: ");
    read_string("", p->name, MAX_FARMER_NAME);
    if (strlen(p->name) == 0) strcpy(p->name, "Безымянный");
    
    p->max_hp = 100; p->hp = 100;
    p->max_stamina = 50; p->stamina = 50;
    p->gold = 0;
    p->maps_count = 0;

    p->attack = BASE_ATTACK;
    p->defense = BASE_DEFENSE;

    p->bleed_damage = 0;
    p->bleed_turns = 0;
    p->is_stunned = 0;

    // ===== Статистика =====
    p->stats.steps = 0;
    p->stats.resources = 0;
    p->stats.heals_collected = 0;
    p->stats.monsters_killed = 0;
    p->stats.max_floor = 1;
    p->stats.max_damage_dealt = 0;
    p->stats.max_damage_taken = 0;
    p->stats.min_floor_time = 0;
    p->stats.total_time = 0;

    // ===== Достижения =====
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
        p->achievements[i] = def_ach[i];
    }

    for (int i = 0; i < SLOT_COUNT; i++) {
        p->equip_slots[i].is_equipped = 0;
        p->equip_slots[i].bonus_hp = 0;
        p->equip_slots[i].bonus_stamina = 0;
    }
    
    printf("Персонаж создан! Память выделена по адресу %p\n", (void*)p);
    return p;
}

void free_player(Player *p) {
    if (p != NULL) {
        printf("Память структуры по адресу %p освобождена\n", (void*)p);
        free(p);
    }
}

void show_player_card(Player *p, int day, int hour) {
    if (p == NULL) {
        printf("Ошибка: персонаж не создан!\n");
        return;
    }
    printf("\n--- КАРТОЧКА ПЕРСОНАЖА ---\n");
    printf("Имя: %s\n", p->name);
    printf("HP: %d/%d | Выносливость: %d/%d\n", p->hp, p->max_hp, p->stamina, p->max_stamina);
    printf("Атака: %d | Защита: %d\n", p->attack, p->defense);
    printf("Золото: %d | Карт: %d\n", p->gold, p->maps_count);
    printf("Время: День %d, %02d:00\n", day, hour);
    printf("--------------------------\n");
}

void manage_equipment(Player *p) {
    if (p == NULL) {
        printf("Сначала создайте персонажа!\n");
        return;
    }
    int choice;
    do {
        printf("\n--- УПРАВЛЕНИЕ СНАРЯЖЕНИЕМ ---\n");
        const char* slot_names[] = {"Голова", "Тело", "Обувь"};
        for (int i = 0; i < SLOT_COUNT; i++) {
            if (p->equip_slots[i].is_equipped) {
                printf("[%d] %s: %s (+%d HP, +%d Stam)\n", i + 1, slot_names[i], 
                       p->equip_slots[i].name, p->equip_slots[i].bonus_hp, p->equip_slots[i].bonus_stamina);
            } else {
                printf("[%d] %s: Пусто\n", i + 1, slot_names[i]);
            }
        }
        printf("[0] Назад\n");
        
        choice = read_number("Выберите слот: ");
        if (choice >= 1 && choice <= SLOT_COUNT) {
            int idx = choice - 1;
            if (p->equip_slots[idx].is_equipped) {
                p->max_hp -= p->equip_slots[idx].bonus_hp;
                p->max_stamina -= p->equip_slots[idx].bonus_stamina;
                if (p->hp > p->max_hp) p->hp = p->max_hp;
                if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
                p->equip_slots[idx].is_equipped = 0;
                printf("Снаряжение снято.\n");
            } else {
                printf("Введите название вещи: ");
                read_string("", p->equip_slots[idx].name, MAX_NAME_LEN);
                p->equip_slots[idx].bonus_hp = read_number("Бонус к HP: ");
                p->equip_slots[idx].bonus_stamina = read_number("Бонус к Stamina: ");
                
                p->equip_slots[idx].is_equipped = 1;
                p->max_hp += p->equip_slots[idx].bonus_hp;
                p->max_stamina += p->equip_slots[idx].bonus_stamina;
                printf("Снаряжение надето.\n");
            }
        }
    } while (choice != 0);
}

void show_stats(Player *p) {
    if (p == NULL) {
        printf("Сначала создайте персонажа!\n");
        return;
    }
    printf("\n=== СТАТИСТИКА: %s ===\n", p->name);
    printf("Шагов пройдено: %d\n", p->stats.steps);
    printf("Ресурсов добыто: %d\n", p->stats.resources);
    printf("Аптечек собрано: %d\n", p->stats.heals_collected);
    printf("Монстров побеждено: %d\n", p->stats.monsters_killed);
    printf("Макс. этаж: %d\n", p->stats.max_floor);
    printf("Макс. нанесённый урон: %d\n", p->stats.max_damage_dealt);
    printf("Макс. полученный урон: %d\n", p->stats.max_damage_taken);
    if (p->stats.min_floor_time > 0)
        printf("Рекорд этажа: %d сек\n", p->stats.min_floor_time);
    else
        printf("Рекорд этажа: пока нет\n");
    printf("Общее время в игре: %ld сек\n", p->stats.total_time);

    printf("\n--- ДОСТИЖЕНИЯ ---\n");
    for (int i = 0; i < MAX_ACHIEVEMENTS; i++) {
        if (p->achievements[i].unlocked) {
            printf("[\033[32mX\033[0m] %s — %s\n", p->achievements[i].name, p->achievements[i].description);
        } else {
            printf("[ ] %s — %s\n", p->achievements[i].name, p->achievements[i].description);
        }
    }
    printf("===========================\n");
}

void check_achievements(Player *p) {
    if (p == NULL) return;
    int unlocked_any = 0;

    // 0. Первая кровь — +10 к макс. выносливости
    if (!p->achievements[0].unlocked && p->stats.monsters_killed >= 1) {
        p->achievements[0].unlocked = 1;
        p->max_stamina += p->achievements[0].reward_stamina;
        p->stamina = p->max_stamina;
        printf("\033[33m🏆 Достижение: %s! +%d к макс. выносливости\033[0m\n",
               p->achievements[0].name, p->achievements[0].reward_stamina);
        unlocked_any = 1;
    }

    // 1-9. Остальные достижения — +100 золота
    for (int i = 1; i < MAX_ACHIEVEMENTS; i++) {
        if (p->achievements[i].unlocked) continue;

        int condition = 0;
        switch (i) {
            case 1: condition = (p->stats.resources >= 20); break;
            case 2: condition = (p->stats.max_floor >= 5); break;
            case 3: condition = (p->gold >= 500); break;
            case 4: condition = (p->stats.steps >= 100); break;
            case 5: condition = (p->stats.monsters_killed >= 10); break;
            case 6: condition = (p->stats.heals_collected >= 5); break;
            case 7: condition = (p->stats.min_floor_time > 0 && p->stats.min_floor_time < 30); break;
            case 8: condition = (p->stats.max_damage_dealt >= 100); break;
            case 9: condition = (p->stats.max_damage_taken >= 200); break;
        }

        if (condition) {
            p->achievements[i].unlocked = 1;
            p->gold += p->achievements[i].reward_gold;
            printf("\033[33m🏆 Достижение: %s! +%d золота\033[0m\n",
                   p->achievements[i].name, p->achievements[i].reward_gold);
            unlocked_any = 1;
        }
    }

    if (unlocked_any) {
        printf("Нажмите Enter...\n");
        getchar();
    }
}