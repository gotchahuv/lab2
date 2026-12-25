#include <stdio.h>
#include "lub2.h"

static void benefit_name(int *benefit, char **name){
    if(benefit==SPECIAL_QUOTA){
        *name="Особая квота";
        return;
    }
    if(benefit==SEPARATE_QUOTA){
        *name="Отдельная квота";//преобразование числового представления льготы на слова
        return;
    }
    if(benefit==TARGET_ADMISSION){
        *name="Целевой прием";
        return;
    }
    if(benefit==WITHOUT_EXAM){
        *name="БВИ";
        return;
    }
    *name="Без льготы";
    return;
}
void print_tables(Direction *directions, Statistics *statistics){
    int total_benefits;
    Direction *direction;
    Statistics *result;
    printf("\n ТАБЛИЦА 1. Общая статистика\n");
    printf("%-30s %3s %9s %9s %5s %5s\n",
           "Направление", "N", "Сред без льгот",
           "Сред всех", "МИН", "МАКС");
    printf("------------------------------------------------------------------------------------\n");
    for (int i=0;i<DIRECTIONS_COUNT;i++){
        direction=directions+i;
        result=statistics+i;
        printf("%-30s %3d %9.2f %12.2f %7d %5d\n",
               direction->name, direction->count,
               result->average_regular, result->average_all,
               result->min_score, result->max_score);
    }       
    printf("\n ТАБЛИЦА 2. Статистика по льготам\n");
    printf("%-30s %6s %6s %6s %6s %7s\n","Направление","Особ квота","Отдельная квота","Целевой","БВИ","Итог");
    printf("------------------------------------------------------------------------------------\n");
    for (int i=0;i<DIRECTIONS_COUNT;i++){
        direction=directions+i;
        result=statistics+i;
        total_benefits=result->benefit_count[SPECIAL_QUOTA]+
                       result->benefit_count[SEPARATE_QUOTA]+
                       result->benefit_count[TARGET_ADMISSION]+
                       result->benefit_count[WITHOUT_EXAM];
        printf("%-30s %8d %10d %10d %8d %8d\n",
               direction->name,
               result->benefit_count[SPECIAL_QUOTA],
               result->benefit_count[SEPARATE_QUOTA],
               result->benefit_count[TARGET_ADMISSION],
               result->benefit_count[WITHOUT_EXAM],
               total_benefits);
    }
    printf("\n ТАБЛИЦА 3. Средние баллы по предметам\n");
    printf("%-30s %8s %8s %8s %8s\n",
           "Направление", "РУС", "МАТ", "ФИЗ", "ИНФ");
    printf("------------------------------------------------------------------------------------\n");
    for (int i = 0; i < DIRECTIONS_COUNT; i++) {
        direction = directions + i;
        result = statistics + i;
        printf("%-30s %8.2f %8.2f %8.2f %8.2f\n",
               direction->name,
               result->average_russian,
               result->average_mathematics,
               result->average_physics,
               result->average_informatics);
    }
}
void print_sample(Direction *directions, int demo_mode)
{
    char name;
    int number_to_show;
    Direction *direction;
    Applicant *student;
    direction=directions;
    number_to_show=3;
    if (demo_mode) {
        number_to_show=direction->count;
    }
    printf("\nПример исходных данных: %s\n", direction->name);
    for (int j = 0; j < number_to_show; j++) {
        student = direction->students + j;
        printf("%2d. %s\n", j + 1, student->full_name);
        printf("Русский: %d, Математика: %d, ",student->russian, student->mathematics);
        printf("Физика: %d, Информатика: %d\n",student->physics, student->informatics);
        printf("Льгота: ");
        benefit_name(student->benefit,&name);
        printf("%s",name);
        printf("\n");
    }
}