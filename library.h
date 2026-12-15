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
#include <errno.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024
#define PARAMETER_SIZE 256
#define INIT_CAP 2
#define NUMBER_OF_CLIENTS 4
#define PORT 8000

typedef struct DynamicArray{ // used for students and courses
    void* array;
    int capacity;
    size_t size;
}darr_t;

typedef struct node{ // used for the scores
    void* data;
    struct node *next;
}node_t;

typedef struct LinkedList{
    node_t *head;
    node_t *end; 
}list_t;

typedef struct Course {
    int courseId;
    char title[BUFFER_SIZE];
    char description[BUFFER_SIZE];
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


// Student
int initArrayStudents(darr_t *array);
void readStudents(darr_t *array);
int compareStudentId(const void* a, const void* b);
void getStudentInfo(const student_t *student);
void checkStudentExist(const student_t *student);
int authorizeStudent(const student_t *student);
int binarySearchStudents(student_t *array, int size, int key);
void saveStudents(daddr_t *array);
void addStudent(darr_t *array, student_t student);

// Course
void readCourses(darr_t *array);
int initArrayCourse(darr_t *array);
int compareCourseId(const void* a, const void* b);
void getCourseInfo(const course_t *course);
void checkCourseExist(const course_t *course);
int binarySearchCourse(course_t *array);
int updateCourseAttendance(course_t *array);
void removeCourseForStudent(const student_t *student, const course_t *course);
void saveCourses(daddr_t *array);

// Score
int initListScore(list_t *list);
void readScores(list_t *list);
void removeScorePerCourse(const student_t *student, const course_t *course);
void updateScorePerCourse(const student_t *student, const course_t *course);
void getScoreInfo(const student_t *student);
float getMedian(const student_t *student); 

// Maybe put all of the printf's in here to use them in the files