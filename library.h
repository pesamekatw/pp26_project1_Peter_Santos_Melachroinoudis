#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <ctype.h>
#include <string.h>

#define BUFFER_SIZE 255
#define MAX_DESCRIPTION 500
#define INIT_CAP 2

typedef struct DynamicArray{ // used for students and courses
    void* array;
    int capacity;
    size_t size;
}darr_t;

typedef struct node{ // used for the scores
    void* data;
    struct node *next;
}node_t;

typedef struct DynamicList{
    node_t *head;
    node_t *end; 
}dlist_t;

typedef struct Course {
    int courseId;
    char title[BUFFER_SIZE];
    char description[MAX_DESCRIPTION];
    int semester;
    int counterOfStudents;
}course_t;

typedef struct Student {
    int studentId;
    char name[BUFFER_SIZE];
    char surname[BUFFER_SIZE];
    int semester;
    int coursesOfAttendance;
}student_t;

typedef struct Score {
    int studentId;
    int courseId;
    float grade; // 8.6 *see if there is a round to the first decimal.
}score_t;

int init_arr(darr_t *array){
    array->array = malloc(sizeof(int)*INIT_CAP);
    if (array->array == NULL) return 0; 
    array->capacity = INIT_CAP;
    array->size = 0;
    return 1;
}

darr_t* constructDarr(){
    darr_t *array;
    array = malloc(sizeof(darr_t));
    if (array == NULL) exit(1);
    if (init_arr(array)) return array;
}

void printfStudent(const student_t *student){
    printf("%d, %s, %s, %d\n", student->studentId, student->name, student->surname, student->semester);
}

void printfCourse(course_t *course){
    printf("%d, %s, %d, %s, %d\n", course->courseId, course->title, course->semester, course->description, course->counterOfStudents);
}

// Maybe put all of the printf's in here to use them in the files