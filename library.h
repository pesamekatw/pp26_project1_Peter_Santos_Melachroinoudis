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

typedef struct DynamicArray{
    void* array;
    int capacity;
    size_t size;
}darr_t;

typedef struct node{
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
    unsigned int semester;
    unsigned int counterOfStudents;
}course_t;

typedef struct Student {
    int studentId;
    char name[BUFFER_SIZE];
    char surname[BUFFER_SIZE];
    unsigned int year;
    course_t coursesOfAttendance[BUFFER_SIZE];
}student_t;

typedef struct Score {
    int studentId;
    int courseId;
    float grade; // 8.6 *see if there is a round to the first decimal.
    bool status; // not_passed = 0, passed = 1;
}score_t;


darr_t* constructDarr(){
    darr_t *array;
    array = malloc(sizeof(darr_t));
    if (array == NULL) exit(1);
    if (init_arr(array)) return array;
}