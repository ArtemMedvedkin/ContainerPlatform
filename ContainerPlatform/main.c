#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>

#define NODE_SIZE 32
#define LINE_SIZE 128
#define MAX_EVENTS 100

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
    Event events[MAX_EVENTS];

    int status;
    int count = 0;

    while (count < MAX_EVENTS)
    {
        status = readEvent(&event);

        if (status == 0)
            break;

        if (status == 1)
        {
            events[count] = event;
            count++;

            printf("Запись принята: %02d:%02d %s %d %d\n", event.h, event.m, event.node, event.containers, event.restarts);
        }
    }

    printf("Записей в массиве: %d\n", count);
    return ferror(stdin) ? 1 : 0;
}

int readEvent(Event* event)
{
    char line[LINE_SIZE];
    char extra;

    printf("Введите сообщение или exit: ");

    if (fgets(line, LINE_SIZE, stdin) == NULL)
        return 0;

    line[strcspn(line, "\n")] = '\0';

    if (strcmp(line, "exit") == 0)
        return 0;

    if (sscanf(line, "%2d:%2d %31s %d %d %c",
        &(*event).h, &(*event).m, (*event).node, &(*event).containers, &(*event).restarts, &extra) != 5)
    {
        printf("Ошибка формата сообщения.\n");
        return -1;
    }

    if ((*event).h < 0 || (*event).h > 23 || (*event).m < 0 || (*event).m > 59 || (*event).containers < 0 || (*event).restarts < 0)
    {
        printf("Недопустимые значения.\n");
        return -1;
    }

    return 1;
}