#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

#define NODE_SIZE 32
#define LINE_SIZE 128

typedef struct
{
    int h;
    int m;
    char node[NODE_SIZE];
    int containers;
    int restarts;
} Event;

int readEvent(Event* event);

int main(void) {
	setlocale(LC_CTYPE, ".UTF-8");

    printf("====================================\n");
    printf("       КОНТЕЙНЕРНАЯ ПЛАТФОРМА\n");
    printf("====================================\n");

    printf("Курсовой проект. Вариант 7.\n");
    printf("Программа успешно запущена.\n");
    printf("Формат: HH:MM node containers restarts\n");

    Event event;
    int status;

    while (1)
    {
        status = readEvent(&event);
        if (status == 0)
            break;
        if (status == 1)
            printf("Запись принята: %02d:%02d %s %d %d\n", event.h, event.m, event.node, event.containers, event.restarts);
    }
    return ferror(stdin) ? 1 : 0;
}