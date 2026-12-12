#include "library.h"

int initArrayCourse(darr_t *array);
void readCourses(darr_t *array);
int compareCourseId(const void* a, const void* b);
void getCourseInfo(const course_t *course);
void checkCourseExist(const course_t *course);
int binarySearchCourse(course_t *array);
int updateCourseAttendance(course_t *array);
void removeCourseForStudent(const student_t *student, const course_t *course);
void saveCourses(daddr_t *array);

darr_t *courseArray = 0;

int main(){


    return 0;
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

        // add the qsort for studentId first then courseId
        printfCourse(&courses[array->size++]);

    }
}
