#include "library.h"

int initArrayStudents(darr_t *array);
darr_t* constructDarr();
void readStudents(darr_t *array);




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

darr_t* constructDarr(){
    darr_t *array;
    array = malloc(sizeof(darr_t));
    if (array == NULL) exit(1);
    if (init_arr(array)) return array;
}

int initArrayCourses(darr_t *array); 
int initArrayScore(darr_t *array);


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
        current->studentId = (unsigned int)atoi(token);

        token = strtok(NULL, ",");
        snprintf(current->name, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        snprintf(current->surname, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        current->year = (unsigned int)atoi(token);

        // array->size++; 

        printfStudent(&students[array->size++]);
    
    }
    fclose(fp);
}

int initArrayCourses(darr_t *array){
    array->array = (course_t *)malloc(sizeof(course_t)*INIT_CAP);
    if(array->array == NULL) return 0;
    array->capacity = INIT_CAP;
    array->size = -1;
    return 1;
}

int initArrayScore(darr_t *array){
    array->array = (score_t *)malloc(sizeof(score_t)*INIT_CAP);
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

void updateScoreCourse(unsigned int studentId);

void checkStudentExist(unsigned int studentId);

void getPacket();
void analyzePacket();


void stripNewLine(); // -> \n, 

