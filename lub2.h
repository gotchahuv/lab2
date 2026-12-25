#ifndef LUB2_H
#define LUB2_H
#define DIRECTIONS_COUNT 10
#define MIN_STUDENTS 11
#define MAX_STUDENTS 99
#define NAME_LENGTH 40
#define DIRECTION_LENGTH 40
#define NO_BENEFIT 0
#define SPECIAL_QUOTA 1//ОСОБАЯ КВОТА
#define SEPARATE_QUOTA 2//ОТДЕЛЬНАЯ КВОТА
#define TARGET_ADMISSION 3//ЦЕЛЕВАЯ КВОТА
#define WITHOUT_EXAM 4//БВИ
typedef struct{
    char full_name[NAME_LENGTH];
    int russian;
    int mathematics;//Даныне студента
    int physics;
    int informatics;
    int benefit;
}Applicant;

typedef struct{
    char name[DIRECTION_LENGTH];
    int count;//Даныне направления
    Applicant students[MAX_STUDENTS];
}Direction;
typedef struct{
    double average_regular;
    double average_all;
    int min_score;
    int max_score;//Статистика по егэ и льготам
    int benefit_count[5];
    double average_russian;
    double average_mathematics;
    double average_physics;
    double average_informatics;
}Statistics;
void generate_random_data(Direction *directions);
void generate_demo_data(Direction *directions);
void calculate_statistics(Direction *directions, Statistics *statistics);
void print_menu(void);
int read_choice(int *choice);
void print_tables(Direction *directions,Statistics *statistics);
void print_sample(Direction *directions,int demo_mode);
//gcc main.c data.c stats.c input.c output.c -o lab2.exe
#endif