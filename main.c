#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include "lub2.h"

int main(void)
{
    Direction directions[DIRECTIONS_COUNT];
    Statistics statistics[DIRECTIONS_COUNT];
    int choice;
    int status;
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    srand((unsigned int)time(NULL));
    while (1) {//беск цикл
        print_menu();//вывод меню
        status = read_choice(&choice);
        if (status == -1) {//конец проги при обнаружение eof
            printf("Конец ввода.\n");
            break;
        }
        if (status == 0) {
            printf("Ошибка ввода!\n");
            continue;
        }
        if (choice == 0) {
            printf("Завершение программы.\n");
            break;
        }
        if (choice == 1) {
            generate_random_data(directions);
        }
        else if (choice == 2) {
            generate_demo_data(directions);
        }
        else {
            printf("Такого пункта нет.\n");
            continue;
        }
        calculate_statistics(directions, statistics);
        print_tables(directions, statistics);
        print_sample(directions, choice == 2);

        printf("\nРабота завершена.\n");
        printf("Можно повторить вычисления.\n");
    }
    return 0;
}
