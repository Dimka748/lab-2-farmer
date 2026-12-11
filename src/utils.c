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