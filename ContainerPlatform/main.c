#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <stdlib.h>

#define NODE_SIZE 32
#define LINE_SIZE 128
#define MAX_EVENTS 100
#define TIME_LIMIT 10

typedef struct
{
    int h;
    int m;
    char node[NODE_SIZE];
    int containers;
    int restarts;
} Event;

int readEvent(Event* event);
int isDuplicate(Event events[], int count, Event event, long archiveStart);
int archiveEvents(Event events[], int count);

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
    int received = 0;
    int duplicates = 0;
    int archived = 0;
    int saved;
    int duplicateStatus;
    long archiveStart;

    FILE* file = fopen("archive.txt", "a+b");

    if (file == NULL)
    {
        printf("Ошибка открытия архива.\n");
        return 1;
    }

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return 1;
    }

    archiveStart = ftell(file);
    fclose(file);

    if (archiveStart < 0)
        return 1;

    while (1)
    {
        status = readEvent(&event);

        if (status == 0)
            break;

        if (status == 1)
        {
            received++;

            duplicateStatus = isDuplicate(events, count, event, archiveStart);

            if (duplicateStatus == -1)
            {
                printf("Ошибка чтения архива.\n");
                return 1;
            }

            if (duplicateStatus == 1)
            {
                duplicates++;
                printf("Дубликат отброшен.\n");
            }
            else
            {
                events[count] = event;
                count++;

                printf("Запись принята: %02d:%02d %s %d %d\n",
                    event.h, event.m, event.node,
                    event.containers, event.restarts);
            }
            if (received % MAX_EVENTS == 0)
            {
                saved = archiveEvents(events, count);

                if (saved == -1)
                    return 1;

                archived += saved;
                count = 0;

                printf("Архивация выполнена.\n");
            }
        }
    }
    if (count > 0)
    {
        saved = archiveEvents(events, count);

        if (saved == -1)
            return 1;

        archived += saved;
        count = 0;
    }
    printf("\nПолучено сообщений: %d\n", received);
    printf("Отброшено дубликатов: %d\n", duplicates);
    printf("Записано в архив: %d\n", archived);

    return 0;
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

    if (sscanf(line, "%2d:%2d %31s %d %d %c", &(*event).h, &(*event).m, (*event).node, &(*event).containers, &(*event).restarts, &extra) != 5)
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
int isDuplicate(Event events[], int count, Event event, long archiveStart)
{
    int time = event.h * 60 + event.m;

    for (int i = 0; i < count; i++)
    {
        int oldTime = events[i].h * 60 + events[i].m;

        if (strcmp(events[i].node, event.node) == 0 && events[i].containers == event.containers && events[i].restarts == event.restarts && abs(time - oldTime) <= TIME_LIMIT)
        {
            return 1;
        }
    }

    FILE* file = fopen("archive.txt", "rb");
    Event old;
    int result;

    if (file == NULL)
        return -1;

    if (fseek(file, archiveStart, SEEK_SET) != 0)
    {
        fclose(file);
        return -1;
    }

    while ((result = fscanf(file, "%2d:%2d %31s %d %d",
        &old.h, &old.m, old.node, &old.containers, &old.restarts)) == 5)
    {
        int oldTime = old.h * 60 + old.m;

        if (strcmp(old.node, event.node) == 0 &&
            old.containers == event.containers &&
            old.restarts == event.restarts &&
            abs(time - oldTime) <= TIME_LIMIT)
        {
            fclose(file);
            return 1;
        }
    }

    if (ferror(file) || result != EOF)
    {
        fclose(file);
        return -1;
    }

    fclose(file);

    return 0;
}

int archiveEvents(Event events[], int count)
{
    FILE* file = fopen("archive.txt", "ab");

    if (file == NULL)
    {
        printf("Ошибка открытия файла.\n");
        return -1;
    }

    for (int i = 0; i < count; i++)
    {
        if (fprintf(file, "%02d:%02d %s %d %d\n", events[i].h, events[i].m, events[i].node, events[i].containers, events[i].restarts) < 0)
        {
            fclose(file);
            return -1;
        }
    }

    if (fclose(file) != 0)
        return -1;

    return count;
}