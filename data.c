#include <stdio.h>
#include <stdlib.h>
#include "lub2.h"

static char *direction_names[DIRECTIONS_COUNT] = {
    "Информатика","Прикладная математика",
    "Программная инженерия","Информационная безопасность",
    "Прикладная информатика","Математическое моделирование",
    "Физика","Автоматизация",//НАЗВАНИЯ НАПРАВЛЕННЯ
    "Искусственный интеллект","Ядерная физика"
};

static void make_full_name(Applicant *student, int number){
    char *surnames[28] = {
        "Ананьев", "Башев", "Белов", "Герасимов",
        "Голдовский", "Горбачев", "Громов", "Закиров",
        "Кузнецов", "Кузнецов", "Ларютин", "Лялькин",
        "Майер", "Мамедова", "Нечаева", "Ридель", //ФАМИЛИИ
        "Рудко", "Самсонов", "Семенов", "Синко",
        "Старовойтов", "Унтилов", "Федосеева", "Холодило",
        "Церенова", "Чигладзе", "Чигладзе", "Чумазин"
    };
    char *names[28] = {
        "Артём", "Егор", "Вячеслав", "Иван",
        "Арсений", "Иван", "Олег", "Егор",
        "Даниил", "Тимофей", "Максим", "Вадим",
        "Александр", "Фатима", "Мария", "Александр",//ИМЕНА
        "Евгений", "Тимур", "Артём", "Илья",
        "Вадим", "Павел", "Анастасия", "Иван",
        "Айтана", "Давид", "Нодар", "Никита"
    };
     char *patronymics[28] = {
        "Сергеевич", "Алексеевич", "Валерьевич",
        "Сергеевич", "Антонович", "Сергеевич",
        "Петрович", "Амирович", "Денисович",
        "Михайлович", "Евгеньевич", "Игоревич",
        "Алексеевич", "Гидаят кызы", "Михайловна",
        "Сергеевич", "Константинович", "Евгеньевич", //ОТЧЕСТВА
        "Евгеньевич", "Юрьевич", "Константинович",
        "Антонович", "Алексеевна", "Андреевич",
        "Баатровна", "Кобаевич", "Кобаевич",
        "Арсеньевич"
    };
    snprintf(student->full_name,NAME_LENGTH, "%s %s %s",
        surnames[number%28],names[number%28+3],patronymics[number%28+6]); //собираем полное ФИО 1.куда записываем. 2размер. 3 формат. 4значения
}

void generate_random_data(Direction *directions){
    int random_benefit;
    Direction *direction;//Direction[direction1[0],directions[1],directions.....]
    Applicant *student;
    for(int i=0; i<DIRECTIONS_COUNT;i++){
        direction = directions+i;
        snprintf(direction->name, DIRECTION_LENGTH, "%s", direction_names[i]);//массив, размер, "формат", значения
        direction->count=MIN_STUDENTS+rand()%(MAX_STUDENTS-MIN_STUDENTS+1);
        for (int j=0;j<direction->count;j++){
            student=direction->students+j;
            make_full_name(student, rand()%28);//генерация случ фио
            student->russian=70+rand()%31;
            student->mathematics = 75 + rand() % 26;
            student->physics = 75 + rand() % 26;// запись баллов за предметы 
            student->informatics = 75 + rand() % 26;
            random_benefit=rand() % 10;
            if (random_benefit<6){
                student->benefit=NO_BENEFIT;
            }else{// если random_benefit 6,7,8,9 то мы назначим льготу
                student->benefit=random_benefit-5;
            }
            
        }
    direction->students[0].benefit=NO_BENEFIT;//нужен хотя бы 1 студент без льгот 
    }
}

void generate_demo_data(Direction *directions){
    Direction *direction;
    Applicant *student;
    for (int i=0;i<DIRECTIONS_COUNT;i++){
        direction=directions+i;
        snprintf(direction->name,DIRECTION_LENGTH,"%s",direction_names[i]);
        direction->count=11;
        for (int j=0;j<direction->count;j++){
            student=direction->students+j;
            make_full_name(student,rand()%28);
            student->russian=90;
            student->mathematics=90;
            student->physics=90;
            student->informatics=90;
            if (j<6){
                student->benefit=NO_BENEFIT;
            }else{
                student->benefit=j-5;
            }
        }
    }
}