#include "lub2.h"

void calculate_statistics(Direction *directions, Statistics *statistics){
    int total_score;
    int best_third_subject;
    int sum_regular;
    int sum_all;
    int regular_count;
    int sum_russian;
    int sum_mathematics;
    int sum_physics;
    int sum_informatics;
    Direction *direction;
    Applicant *student;
    Statistics *result;
    for (int i=0;i<DIRECTIONS_COUNT;i++){
        direction=directions+i;
        result=statistics+i;
        sum_regular=0;
        sum_all=0;
        regular_count=0;
        sum_russian=0;
        sum_mathematics=0;//обнуление всех статистик
        sum_physics=0;
        sum_informatics=0;
        for (int k=0;k<5;k++){
            result->benefit_count[k]=0;//обнуление льгот на направлении
        }
        for (int j=0;j<direction->count;j++){
            student=direction->students+j;
            best_third_subject=student->physics;//выбор 3 лучшего среди физика и информатики
            if(student->informatics>best_third_subject){
                best_third_subject=student->informatics;
            }
            total_score=student->russian+student->mathematics+best_third_subject;//общая сумма баллов у студента
            if(j==0 || total_score<result->min_score){
                result->min_score=total_score;//минимальное колво баллов направлении
            }
            if(j==0 || total_score>result->max_score){
                result->max_score=total_score;//макс колво баллов на направлении
            }
            if(student->benefit==NO_BENEFIT){
                sum_regular+=total_score;//проверка на льготу и сложение баллов в обычную сумму и колво без льгот
                regular_count++;
            }
            if(student->benefit==WITHOUT_EXAM){
                sum_all+=300;//БВИ==300Б
            }
            else{
                sum_all+=total_score;//ВСЕ БАЛЛЫ +БВИ
            }
            result->benefit_count[student->benefit]++;
            sum_russian+=student->russian;
            sum_mathematics+=student->mathematics;//сумма баллов по предмету
            sum_physics+=student->physics;
            sum_informatics+=student->informatics;
        }
        if(regular_count>0){
            result->average_regular=(double)sum_regular/regular_count;//ср балл всех без льгот
        }else{
            result->average_regular=0;//если нет без льгот
        }
        result->average_all=(double)sum_all/direction->count;
        result->average_russian=(double)sum_russian/direction->count;
        result->average_mathematics=(double)sum_mathematics/direction->count;//ср баллы
        result->average_physics=(double)sum_physics/direction->count;
        result->average_informatics=(double)sum_informatics/direction->count;
    }
}