#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "player.h"

// Создание персонажа (выделение памяти в куче)
Player* create_player(void) {
    Player *p = (Player*)malloc(sizeof(Player));
    if (p == NULL) {
        printf("Ошибка: не удалось выделить память под персонажа!\n");
        return NULL;
    }
    
    printf("Введите имя фермера: ");
    read_string("", p->name, MAX_FARMER_NAME);
    if (strlen(p->name) == 0) {
        strcpy(p->name, "Безымянный");
    }
    
    // Стартовые характеристики
    p->max_hp = 100; 
    p->hp = 100;
    p->max_stamina = 50; 
    p->stamina = 50;
    p->gold = 0;
    p->maps_count = 0;
    
    // Очищаем слоты экипировки
    for (int i = 0; i < SLOT_COUNT; i++) {
        p->equip_slots[i].is_equipped = 0;
        p->equip_slots[i].bonus_hp = 0;
        p->equip_slots[i].bonus_stamina = 0;
    }
    
    // По требованию лабы выводим адрес памяти
    printf("Персонаж создан! Память структуры выделена по адресу %p\n", (void*)p);
    return p;
}

// Удаление персонажа (очистка памяти)
void free_player(Player *p) {
    if (p != NULL) {
        // По требованию лабы выводим адрес перед очисткой
        printf("Память структуры по адресу %p освобождена\n", (void*)p);
        free(p);
    }
}

// Вывод карточки
void show_player_card(Player *p, int day, int hour) {
    if (p == NULL) {
        printf("Ошибка: персонаж не создан!\n");
        return;
    }
    printf("\n--- КАРТОЧКА ПЕРСОНАЖА ---\n");
    printf("Имя: %s\n", p->name);
    printf("HP: %d/%d\n", p->hp, p->max_hp);
    printf("Выносливость: %d/%d\n", p->stamina, p->max_stamina);
    printf("Золото: %d\n", p->gold);
    printf("Карт зарисовано: %d\n", p->maps_count);
    printf("Время: День %d, %02d:00\n", day, hour);
    printf("--------------------------\n");
}