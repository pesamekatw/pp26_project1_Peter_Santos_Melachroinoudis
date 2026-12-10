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


// The init functions should be moved to their corresponding file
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


/*Before we create the dynamic arrays we have to read the files
where the info is stored*/
