/*
    Have each id for the query and not use course.c and score.c and student.c

    We will use something called conditional compilation where the id of the query passed from the 
    client will choose what the executable will be

    So we need 11 different conditionals each based on the query id provided by the packet


*/

#include "library.h"
#ifndef QUERY_ID
#endif

int main(argc, char *argv[]){
#if QUERY_ID == 1
// enter details 
darr_t *studentArray;
student_t student;


initArrayStudents(studentArray);

/*

*/
#elif QUERY_ID == 2
// update details
#elif QUERY_ID == 3
// delete details
#elif QUERY_ID == 4
// enter course (by enter i think i have to choose a course)
#elif QUERY_ID == 5
// update courses 
#elif QUERY_ID == 6
// delete courses
#elif QUERY_ID == 7
// enter score
#elif QUERY_ID == 8
// update score
#elif QUERY_ID == 9
// delete score
#elif QUERY_ID == 10
// search grades
#elif QUERY_ID == 11
// grade per course

}