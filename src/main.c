#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include "utils.h"
#include "player.h"

int main(void) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    
    Player *player = NULL; // Изначально пусто (NULL)!
    int choice;
    
    do {
        printf("\n===== ВЕСЁЛЫЙ ФЕРМЕР =====\n");
        printf("[1] Создать / пересоздать персонажа\n");
        printf("[2] Карточка персонажа\n");
        printf("[0] Выход\n");
        printf("===========================\n");
        
        choice = read_number("Ваш выбор: ");
        
        switch (choice) {
            case 1:
                if (player != NULL) {
                    if (read_number("Удалить старого? (1-Да, 0-Нет): ") == 1) {
                        free_player(player); // Освобождаем старую память
                        player = create_player();
                    }
                } else {
                    player = create_player(); // Выделяем новую
                }
                break;
            case 2:
                show_player_card(player, 1, 8); // Пока хардкод времени
                break;
        }
    } while (choice != 0);
    
    // При выходе ОБЯЗАТЕЛЬНО чистим память
    if (player != NULL) {
        free_player(player);
    }
    
    return 0;
}