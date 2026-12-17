#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
#include "utils.h"
#include "player.h"
#include "map.h"
#include "save.h"

int main(int argc, char *argv[]) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    srand(time(NULL));

    Player *player = NULL;
    int day = START_DAY;
    int hour = START_HOUR;
    int choice = -1;

    if (argc > 1) {
        printf("Загрузка профиля из файла: %s\n", argv[1]);
        load_player(&player, &day, &hour);
    }

    do {
        printf("\n===== ВЕСЁЛЫЙ ФЕРМЕР =====\n");
        printf("[1] Создать / пересоздать персонажа\n");
        printf("[2] Карточка персонажа\n");
        printf("[3] Управление снаряжением\n");
        printf("[4] Отправиться в приключение\n");
        printf("[5] Продать зарисованные карты\n");
        printf("[6] Отдохнуть (Лечь спать)\n");
        printf("[S] Сохранить персонажа\n");
        printf("[L] Загрузить персонажа\n");
        printf("[P] Показать статистику\n");
        printf("[0] Выход\n");
        printf("===========================\n");
        printf("Ваш выбор: ");

        char input[32];
        if (fgets(input, sizeof(input), stdin) == NULL) continue;
        input[strcspn(input, "\n")] = '\0';

        if (input[0] == 's' || input[0] == 'S') {
            save_player(player);
            continue;
        }
        if (input[0] == 'l' || input[0] == 'L') {
            printf("Попытка загрузки из %s...\n", SAVE_FILE);
            if (load_player(&player, &day, &hour)) {
                printf("Загрузка прошла успешно!\n");
            } else {
                printf("Загрузка НЕ удалась!\n");
            }
            continue;
        }
        if (input[0] == 'p' || input[0] == 'P') {
            show_stats(player);
            continue;
        }

        choice = atoi(input);

        switch (choice) {
            case 1:
                if (player != NULL) {
                    if (read_number("Удалить старого? (1-Да, 0-Нет): ") == 1) {
                        show_stats(player);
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
    
    if (player != NULL) {
        printf("\n=== ИТОГОВАЯ СТАТИСТИКА ===\n");
        show_stats(player);
        free_player(player);
    }
    return 0;
}