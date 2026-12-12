#include "library.h"

int initListScore(dlist_t *list);
void readScores(dlist_t *list);


float getMedian(const student_t *student); 
// We need the studentId in order to retrieve the grades

void getScoreInfo(const student_t *student);
// prints all of the students score for every subject

void updateScorePerCourse(const student_t *student, const course_t *course);
// we have to keep track of how many tries has a student been examined

void removeScorePerCourse(const student_t *student, const course_t *course);



/* We can use the functions of sorting the students and the courses 
in order to sort the scores list.
*/

/*
    In score.c we have to get the data from the files and store them in a linked list by first studentId
    and then by courseId. 

    In the function arguments we have to pass pointers to students and courses in order to retrieve the
    data from the dynamic arrays where there are stored.
*/







int main(){


    return 0;
}



