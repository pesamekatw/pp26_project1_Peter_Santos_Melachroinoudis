#include "library.h"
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
    arr->arr = malloc(sizeof(int)*INIT_CAP);
    if (arr->arr == NULL) return 0; 
    arr->cap = INIT_CAP;
    arr->size = -1;
    return 1;
}


darr_t* construct_darr(){
    darr_t *arr;
    arr = malloc(sizeof(darr_t));
    if (arr == NULL) exit(1);
    if (init_arr(arr)) return arr;
    exit(1);
}


int initArrayCourses(darr_t *array); 
int initArrayScore(darr_t *array);


/*Before we create the dynamic arrays we have to read the files
where the info is stored*/

int readStudents(){ // am , name , surname, year, 
    FILE *fp = fopen("students.txt", "r");
    int i = 0;
    // initArrayStudents();
    do{
        student_t *student;
        char buffer[BUFFER_SIZE];
        char *string;
        string = fgets(buffer, BUFFER_SIZE, fp); // i think this should be outside
        int j = 0;
        student->studentId = atoi(strtok(string, ","));
        strcpy(student->name, strtok(string, ","));
        strcpy(student->surname, strtok(string, ","));
        student->year = atoi(strtok(NULL, ","));

    }while(!EOF);
    fclose(fp);
    return 0;
}

int initArrayStudents(darr_t *array){
    array->(student_t *)(array) = (student_t *)malloc(sizeof(student_t)*INIT_CAP)
    if(array->array == NULL) return 0;
    array->capacity = INIT_CAP;
    array->size = -1;
    return 1;
}

int initArrayCourses(darr_t *array){
    size_t effectiveSize = 0;
    array->(course_t *)(array) = (course_t *)malloc(sizeof(course_t)*INIT_CAP)
    if(array->array == NULL) return 0;
    array->capacity = INIT_CAP;
    array->size = -1;
    return 1;
}

int initArrayScore(darr_t *array){
    size_t effectiveSize = 0;
    array->(score_t *)(array) = (score_t *)malloc(sizeof(score_t)*INIT_CAP)
    if(array->array == NULL) return 0;
    array->capacity = INIT_CAP;
    array->size = -1;
    return 1;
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

void updateScoreCourse(unsigned int studentId)

void checkStudentExist(unsigned int studentId);

void getPacket();
void analyzePacket();


void stripNewLine() // -> \n, 

