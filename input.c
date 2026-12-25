#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <errno.h>
#include "lub2.h"
void print_menu(){
    printf("\n");
    printf("ЛАБОРАТОРНЯ РАБОТА №2\n");
    printf("1.Сгенерировать случайные данные\n");
    printf("2.Сгенерировать демонстрационные данные\n");
    printf("0.Выход\n");
    printf("Введите свой выбор: \n");
}
int read_choice(int *choice)
{
    char line[100];
    char extra[100];
    char *end;
    long value;
    // Чтение строки
    if (fgets(line, sizeof(line), stdin) == NULL) {//массив куда запис,размер массива, поток ввода, 
        return -1;
    }
    if (strchr(line,'\n')==NULL && strlen(line)==sizeof(line) - 1) {// Очистка слишком длинного ввода, ищем \n в массиве и проверяем что размер строки равен максимальному
         while (fgets(extra,sizeof(extra), stdin)!=NULL) {//если строка без \n и полна то остаток записывается в extra по 100 байт(1 байт уходит для \0)
            if (strchr(extra, '\n') != NULL) {//если в extra нет \n то снова записываем в extra следующие 100 байт пока не найдём /n и заканчиваем цикл
                break;
            }
        }
        return 0;
    }
    errno = 0;//при переполнении записывается ошибка из strtol ERANGE
    value = strtol(line, &end, 10);// Преобразование строки в число в end записывается адрес конца записи
    // Проверка преобразования и переполнения 
    if (end==line||errno==ERANGE ||value<INT_MIN||value>INT_MAX) {//проверка нашлось ли число при помощи strtol/выход за LONG_MAX/ переполнение для int
        return 0;
    }
    while (*end==' '||*end=='\t'||*end =='\n'||*end=='\r') {// Пропуск пробельных символов пока не встретим \o или букву
        end++;
    }
    if (*end != '\0') {// Проверка лишних символов
        return 0;
    }
    *choice = (int)value;
    return 1;
}