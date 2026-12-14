#include <stdio.h>
#include <string.h>
#include "utils.h"

int read_number(const char *text) {
    char buffer[32];
    while (1) {
        printf("%s", text);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            int value;
            if (sscanf(buffer, "%d", &value) == 1) {
                return value;
            } else {
                printf("Ошибка! Введите число.\n");
            }
        }
    }
}

void read_string(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) != NULL) {
        buf[strcspn(buf, "\n")] = '\0';
    }
}

void write_adventure_log(int day, int floor, int resources, int monsters, int gold_change) {
    FILE *f = fopen("diary.txt", "a");
    if (f == NULL) {
        printf("Ошибка: не удалось открыть diary.txt для записи!\n");
        return;
    }
    fprintf(f, "=== ПОХОД: День %d, Этаж %d ===\n", day, floor);
    fprintf(f, "Добыто ресурсов: %d | Побеждено монстров: %d\n", resources, monsters);
    fprintf(f, "Изменение золота: %+d\n\n", gold_change);
    fclose(f);
    printf("Отчёт о походе записан в diary.txt\n");
}