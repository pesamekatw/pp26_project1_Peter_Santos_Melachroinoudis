#include "library.h"

int initArrayCourses(darr_t *array); // done 
void readCourses(darr_t *array); // done
int compareCourseId(const void* a, const void* b);

darr_t *courseArray = 0;

// Done

int main(){
    darr_t *courseArray= constructDarr();
    initArrayCourses(courseArray);
    readCourses(courseArray);

    course_t *courses = (course_t *)courseArray->array;

    for(int i = 0; i <courseArray->size; i++){
        printfCourse(&courses[i]);
    }        

    free(courseArray->array);
    free(courseArray);
    
    return 0;
}

int initArrayCourses(darr_t *array){
    array->array = malloc(sizeof(course_t)*INIT_CAP);
    if(array->array == NULL) return 0;
    array->capacity = INIT_CAP;
    array->size = 0;
    return 1;
}

int compareCourseId(const void* a, const void* b){
    const course_t *courseA = (const course_t* )a;
    const course_t *courseB = (const course_t* )b;

    if(courseA->courseId < courseB->courseId){
        return -1;
    }else if(courseA->courseId > courseB->courseId){
        return 1;
    }else{
        return 0;
    }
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
        current->courseId = (int)atoi(token);

        token = strtok(NULL, ",");
        snprintf(current->title, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        current->semester = (int)atoi(token);

        token = strtok(NULL, ",");
        snprintf(current->description, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        current->counterOfStudents = (int)atoi(token); 

        array->size++;
        qsort(array->array, array->size, sizeof(course_t), compareCourseId);

    }
}

// In progrress
