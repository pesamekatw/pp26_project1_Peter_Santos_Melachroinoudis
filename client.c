#include "library.h"

// void sendPacket(int questionId, char ...parameters);
// int showMenu();
// void readLine(const char *prompt, char *string, size_t stringSize);
int showMenu();
char* createQuery(int queryId, char *buffer, int size);
void readLine(const char *prompt, char *string, size_t stringSize);

/*
- Client has to establish a connection between him and the server
    {
        - Create a socket; (socket())
        - Connect to the server; (connect())
        - Receive data; (recv())
    }
*/

int main(){

    char serverMessage[255];
    char clientMessage[255] = "Message from client\n";

    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    int checkForConnection = connect(clientSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress));
    if(checkForConnection == -1){
        perror("Couldn't connect with the server\n");
        return -1;
    } 
    while(1){
        int option;
        char buffer[BUFFER_SIZE];
        char *newBuffer;
        option = showMenu();
        newBuffer = createQuery(option, buffer, BUFFER_SIZE);
        printf("%s", newBuffer);
        if(send(clientSocket, clientMessage, strlen(clientMessage), 0) == -1){
            perror("Could't send the message to the server");
            return -1;
        }
        ssize_t n = recv(clientSocket, serverMessage, sizeof(serverMessage)-1, 0);
        if(n >0){
            serverMessage[n] ='\0';
            printf("%s", serverMessage);
        }
        close(clientSocket);
        return 0;
    }
}

int showMenu(){
    int queryId = -1;
    char line[32];

    printf("--------MENU--------\n");
    printf("0. Disconnect\n");
    printf("1. Enter details\n");
    printf("2. Update details\n");
    printf("3. Delete details\n");
    printf("4. Enter course\n");
    printf("5. Update courses\n");
    printf("6. Delete Courses\n");
    printf("7. Enter score\n");
    printf("8. Update score\n");
    printf("9. Delete score\n");
    printf("10. Search grades\n");
    printf("11. Grade per course\n");

    if(!fgets(line, sizeof(line), stdin)) {
        return -1;
    }
    if(sscanf(line, "%d", &queryId) != 1 || queryId < 0 || queryId > 11) {
        return -1;
    }
    return queryId;
}

// /* In the packet there should always be the student Id in the parametersBuffer*/


char* createQuery(int queryId, char *buffer, int size){
    char firstParameter[PARAMETER_SIZE];
    char secondParameter[PARAMETER_SIZE];
    char thirdParameter[PARAMETER_SIZE];
    char fourthParameter[PARAMETER_SIZE];
    char fifthParameter[PARAMETER_SIZE];

    switch(queryId){
        case 1:
            readLine("AM: ", firstParameter, sizeof(firstParameter));
            readLine("Name: ", secondParameter, sizeof(secondParameter));
            readLine("Surname: ", thirdParameter, sizeof(thirdParameter));
            readLine("Year: ", fourthParameter, sizeof(fourthParameter));
            snprintf(buffer, size, "1 | %s, %s, %s, %s\n", firstParameter, secondParameter, thirdParameter, fourthParameter);
            return buffer;
        case 2:
            readLine("AM: ", firstParameter, sizeof(firstParameter));
            readLine("Name: ", secondParameter, sizeof(secondParameter));
            readLine("Surname: ", thirdParameter, sizeof(thirdParameter));
            readLine("Year: ", fourthParameter, sizeof(fourthParameter));
            snprintf(buffer, size, "2 | %s, %s, %s, %s\n", firstParameter, secondParameter, thirdParameter, fourthParameter);
        case 3:
            readLine("AM: ", firstParameter, sizeof(firstParameter));
            snprintf(buffer, size, "3 | %s\n", firstParameter);
        case 4:
            // i have to show the courses based on the year and the have the student select
        case 5:
            // the student can only change the description of the course based on his preferences and nothing else
        case 6:
            // remove the course for only him
        case 7:
            // enter score for course with the studentId and the courseId
        case 8:
            // update only the score, and the new update would count as a try
        case 9:
            // delete the score for the student
        case 10:
            // scores of the student for all the courses
        case 11:
            // get courseId 
        case 0:
            // exit 
        default:
            return 0;
    }

}

void readLine(const char *prompt, char *string, size_t stringSize){
    printf("%s", prompt);
    fflush(stdout);
    if(!fgets(string, (int)stringSize, stdin)){
        string[0] = '\0';
        return;
    }
    int stringLength = strlen(string);
    if(stringLength > 0 && string[stringLength - 1] == '\n'){
        string[stringLength - 1] = '\0';
    }
}