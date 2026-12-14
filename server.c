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

    char serverMessage[255] = "Message from the server";
    char clientMessage[255];

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if(serverSocket == -1){
        perror("Couldn't create the server socket");
        return -1;
    }

    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8000);
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    // pid_t pid;

    if(bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == -1){
        perror("Couldn't bind the server socket");
        return -1;
    }

    if(listen(serverSocket, NUMBER_OF_CLIENTS) == -1){
        perror("Couldn't listen for clients");
        return -1;
    }

    while(1){
        int clientSocket = accept(serverSocket, NULL, NULL);
        if(clientSocket == -1){
            perror("Couldn't accept the client");
            return -1;
        }
        recv(clientSocket, clientMessage, sizeof(clientMessage), 0);
        printf("%s", clientMessage);
        send(clientSocket, serverMessage, sizeof(serverMessage),0);
    }
    return 0;
}

