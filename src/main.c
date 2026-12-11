#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
#include "utils.h"
#include "player.h"
#include "map.h"

int main(void) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    srand(time(NULL));
    
    Player *player = NULL;
    int day = START_DAY;
    int hour = START_HOUR;
    int choice;
    
    do {
        printf("\n===== ВЕСЁЛЫЙ ФЕРМЕР =====\n");
        printf("[1] Создать / пересоздать персонажа\n");
        printf("[2] Карточка персонажа\n");
        printf("[3] Управление снаряжением\n");
        printf("[4] Отправиться в приключение\n");
        printf("[5] Продать зарисованные карты\n");
        printf("[6] Отдохнуть (Лечь спать)\n");
        printf("[0] Выход\n");
        printf("===========================\n");
        
        choice = read_number("Ваш выбор: ");
        
        switch (choice) {
            case 1:
                if (player != NULL) {
                    if (read_number("Удалить старого? (1-Да, 0-Нет): ") == 1) {
                        free_player(player); 
                        player = create_player();
                    }
                } else {
                    player = create_player(); 
                }
                break;
            case 2:
                show_player_card(player, day, hour);
                break;
            case 3:
                manage_equipment(player);
                break;
            case 4:
                if (player == NULL) printf("Сначала создайте персонажа!\n");
                else start_adventure(player, &day, &hour); 
                break;
            case 5:
                sell_maps(player);
                break;
            case 6:
                if (player == NULL) {
                    printf("Сначала создайте персонажа!\n");
                } else {
                    day++; 
                    hour = START_HOUR;
                    player->hp = player->max_hp;
                    player->stamina = player->max_stamina;
                    printf("Вы хорошо выспались! День %d, 08:00.\n", day);
                }
                break;
        }
    } while (choice != 0);
    
    if (player != NULL) free_player(player);
    return 0;
}