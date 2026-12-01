#include "library.h"

void readStudents(darr_t* array);
void printfStudent(student_t *student);
int initArrayStudent(darr_t *array);
darr_t* construct_darr();

darr_t *array = 0;

int main(){
    darr_t *array= construct_darr();
    initArrayStudent(array);
    readStudents(array);
    return 0;
}

int initArrayStudent(darr_t *array){
    array->array = malloc(sizeof(student_t)*INIT_CAP);
    if (array->array == NULL) return 0; 
    array->capacity = INIT_CAP;
    array->size = 0;
    return 1;
}

darr_t* construct_darr(){
    darr_t *array;
    array = malloc(sizeof(darr_t));
    if (array == NULL) exit(1);
    if (initArrayStudent(array)) return array;
}

void readStudents(darr_t *array){ // am , name , surname, year, 
    FILE *fp = fopen("./students.txt", "r");
    char buffer[BUFFER_SIZE];

    while(fgets(buffer, sizeof(buffer), fp)){
        buffer[strcspn(buffer, "\n")] = '\0';
        if(buffer[0] == '\0') continue;

        if(array->size == (size_t)array->capacity){
            int newCapacity = array->capacity*INIT_CAP;
            void *tmp = realloc(array->array, sizeof(student_t) * newCapacity);
            array->array = tmp;
            array->capacity = newCapacity;
        }

        student_t *students = (student_t *)array->array;
        student_t *current = &students[array->size];

        char *token = strtok(buffer, ",");
        current->studentId = (unsigned int)atoi(token);

        token = strtok(NULL, ",");
        snprintf(current->name, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        snprintf(current->surname, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        current->year = (unsigned int)atoi(token);

        // array->size++; 

        printfStudent(&students[array->size++]);
    
    }

    // do{
    //     student_t *student;
    //     char *string;
    //     string = fgets(buffer, BUFFER_SIZE, fp); // i think this should be outside
    //     student->studentId = atoi(strtok(string, ","));
    //     strcpy(student->name, strtok(string, ","));
    //     strcpy(student->surname, strtok(string, ","));
    //     student->year = atoi(strtok(NULL, ","));
    //     array->array = (student_t *)student;
    //     array++;
    // }while(!EOF);
    fclose(fp);
}


void printfStudent(student_t *student){
    printf("%u, %s, %s, %u\n", student->studentId, student->name, student->surname, student->year);
}