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

    // ===== НОВЫЕ БОЕВЫЕ СТАТЫ =====
    p->attack = BASE_ATTACK;
    p->defense = BASE_DEFENSE;

    // ===== ЭФФЕКТЫ =====
    p->bleed_damage = 0;
    p->bleed_turns = 0;
    p->is_stunned = 0;
    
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