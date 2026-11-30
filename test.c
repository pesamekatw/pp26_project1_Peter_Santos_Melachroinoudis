#include "library.h"

void readStudents();
void printfStudent(student_t *student);
int initArrayStudent(darr_t *array);
darr_t* construct_darr();

darr_t *arr;

int main(){
    
    arr = construct_darr();
    initArrayStudent(arr);
    readStudents();
    for(int i = 0; i < 2; ++i){
        printfStudent((student_t *)arr->array);
    }


    return 0;
}

int initArrayStudent(darr_t *array){
    arr->array = malloc(sizeof(int)*INIT_CAP);
    if (arr->array == NULL) return 0; 
    arr->capacity = INIT_CAP;
    arr->size = -1;
    return 1;
}

darr_t* construct_darr(){
    darr_t *arr;
    arr = malloc(sizeof(darr_t));
    if (arr == NULL) exit(1);
    if (initArrayStudent(arr)) return arr;
    exit(1);
}

void readStudents(){ // am , name , surname, year, 
    FILE *fp = fopen("students.txt", "r");
    do{
        student_t *student;
        char buffer[BUFFER_SIZE];
        char *string;
        string = fgets(buffer, BUFFER_SIZE, fp); // i think this should be outside
        student->studentId = atoi(strtok(string, ","));
        strcpy(student->name, strtok(string, ","));
        strcpy(student->surname, strtok(string, ","));
        student->year = atoi(strtok(NULL, ","));
        arr->array = (student_t *)student;
        arr++;
    }while(!EOF);
    fclose(fp);
}


void printfStudent(student_t *student){
    printf("%d , %s, %s, %d", student->studentId, student->name, student->surname, student->year);
}