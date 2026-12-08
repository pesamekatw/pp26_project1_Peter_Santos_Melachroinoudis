#include "library.h"

int initArrayCourses(darr_t *array); // done 
void readCourses(darr_t *array); // done
void printfCourse(course_t *course); // done

darr_t *courseArray = 0;

// Done

int main(){
    darr_t *studentArray= constructDarr();
    initArrayStudent(studentArray);
    readStudents(studentArray);

    student_t *students = (student_t *)studentArray->array;

    qsort(studentArray->array, studentArray->size, sizeof(student_t), compareStudentId);

    printf("After sorting\n");

    for(int i = 0; i <studentArray->size; i++){
        printfStudent(&students[i]);
    }

    free(studentArray->array);
    free(studentArray);
    
    // darr_t *courseArray = constructDarr();
    // initArrayCourses(courseArray);
    // // readCourses(courseArray);
    return 0;
}

int initArrayCourses(darr_t *array){
    array->array = malloc(sizeof(course_t)*INIT_CAP);
    if(array->array == NULL) return 0;
    array->capacity = INIT_CAP;
    array->size = 0;
    return 1;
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

void printfCourse(course_t *course){
    printf("%d, %s, %u, %s, %d\n", course->courseId, course->title, course->semester, course->description, course->counterOfStudents);
}

// In progrress
