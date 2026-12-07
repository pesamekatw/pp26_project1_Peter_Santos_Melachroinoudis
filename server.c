#include "library.h"

int initArrayStudents(darr_t *array);
int initArrayCourses(darr_t *array); 
int initArrayScore(darr_t *array);
darr_t* constructDarr();
void readStudents(darr_t *array);
int compareStudentId(const void* a, const void* b);
// Global declarations 

darr_t *studentArray = 0;

/*

Server Side of Socket
    {
        - Create a socket; (socket())
        - Bind the socket; (bind())
        - Listen for connections; (listen())
        - Accept a client connection; (accept())
    }

*/
int main(){

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    char serverMessage[255] = "Message from the server";

    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8000);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));

    listen(serverSocket, 1);

    int clientSocket = accept(serverSocket, NULL, NULL);

    send(clientSocket, serverMessage, sizeof(serverMessage), 0);

    close(serverSocket);
    return 0;
}

/*In the functions of getting and updating i have to use dynamic arrays in order to store the data i read
and for the functions with deletion lists*/

int initArrayStudents(darr_t *array){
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

int initArrayScore(darr_t *array){
    array->array = malloc(sizeof(score_t)*INIT_CAP);
    if(array->array == NULL) return 0;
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



/*Before we create the dynamic arrays we have to read the files
where the info is stored*/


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
        current->studentId = atoi(token);

        token = strtok(NULL, ",");
        snprintf(current->name, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        snprintf(current->surname, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        current->year = atoi(token);

        // array->size++; 

        qsort(studentArray->array, studentArray->size, sizeof(student_t), compareStudentId);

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

        // add the qsort for studentId first then courseId
        printfCourse(&courses[array->size++]);

    }
}

student_t getStudentInfo(const student_t *student);
student_t updateStudentInfo(student_t *student);
student_t deleteStudent(const student_t *student);

course_t getCourseInfo(const course_t *course);
void courseEnrollment(student_t *student); // add the name of the course in the students array.
void dropEnrollment(student_t *student);

void getCourseScore(const score_t *score);
score_t getAllScores(const score_t *score);
void getMedian(const score_t *score); // inside call the getAllScores and divide it by the number of passed courses

void updateScoreCourse(int studentId);

void checkStudentExist(int studentId);

void getPacket();
void analyzePacket();



int authorizeUser(const student_t *student){

    int storedId = 0;

    if(strcmp(storedId, student->studentId) == 0){
        return 1;
    }else{
        return 0;
    }
}

int compareStudentId(const void *a, const void *b){
    const student_t *studentA = (const student_t* )a;
    const student_t *studentB = (const student_t* )b;

    if(studentA->studentId < studentB->studentId){
        return -1;
    }else if(studentA->studentId > studentB->studentId){
        return 1;
    }else{
        return 0;
    }
}

/*
    I have to use a generic compare function in order to authenticate the student
    In that case these are the steps to make it:
    - Read all the entries from the files and store them in an array (preferably sorted)
    - Using strcmp compare the name, surname and id, or only id
    - 
*/ 

