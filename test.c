#include "library.h"

void readStudents(darr_t* array);
void printfStudent(student_t *student);
int initArrayStudent(darr_t *array);
int initArrayCourses(darr_t *array);
void readCourses(darr_t *array);
void printfCourse(course_t *course);

darr_t* constructDarr();

darr_t *studentArray = 0;
darr_t *courseArray = 0;

int main(){
    darr_t *studentArray= constructDarr();
    initArrayStudent(studentArray);
    readStudents(studentArray);

    darr_t *courseArray = constructDarr();
    initArrayCourses(courseArray);
    readCourses(courseArray);
    return 0;
}

int initArrayStudent(darr_t *array){
    array->array = malloc(sizeof(student_t)*INIT_CAP);
    if (array->array == NULL) return 0; 
    array->capacity = INIT_CAP;
    array->size = 0;
    return 1;
}

int initArrayCourses(darr_t *array){
    array->array = malloc(sizeof(course_t)*INIT_CAP);
    if(array->array == NULL) return 0;
    array->capacity = INIT_CAP;
    array->size = 0;
    return 1;
}

darr_t* constructDarr(){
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
    fclose(fp);
}

void readCourses(darr_t *array){
    FILE *fp = fopen("./courses.txt", "r");
    char buffer[BUFFER_SIZE];

    while(fgets(buffer, sizeof(buffer), fp)){
        buffer[strcspn(buffer, "\n")] = '\0';
        if(buffer[0] == '\0') continue;

        if(array->size == (size_t)array->capacity){
            int newCapacity = array->capacity*INIT_CAP;
            void *tmp = realloc(array->array, sizeof(course_t) * newCapacity);
            array->array = tmp;
            array->capacity = newCapacity;
        }

        course_t *courses = (course_t *)array->array;
        course_t *current = &courses[array->size];

        char *token = strtok(buffer, ",");
        current->courseId = (unsigned int)atoi(token);

        token = strtok(NULL, ",");
        snprintf(current->title, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        current->semester = (unsigned int)atoi(token);

        token = strtok(NULL, ",");
        snprintf(current->description, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        current->counterOfStudents = (unsigned int)atoi(token); 

        // array->size++; 

        printfCourse(&courses[array->size++]);

    }
}

void printfStudent(student_t *student){
    printf("%u, %s, %s, %u\n", student->studentId, student->name, student->surname, student->year);
}

void printfCourse(course_t *course){
    printf("%u, %s, %u, %s, %u\n", course->courseId, course->title, course->semester, course->description, course->counterOfStudents);
}