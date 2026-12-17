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
    char *clientMessage;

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
        option = showMenu();
        clientMessage = createQuery(option, buffer, BUFFER_SIZE);
        printf("%s", clientMessage);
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
    }
     return 0;
}

int showMenu(){
    int queryId = -1;
    char line[32];

    printf("\n--------MENU--------\n");
    printf("0. Disconnect\n");
    printf("1. Enter details\n");
    printf("2. Update details\n");
    printf("3. Delete details\n");
    printf("4. Enter course\n");
    printf("5. Update courses\n");
    printf("6. Delete course\n");
    printf("7. Enter score\n");
    printf("8. Update score\n");
    printf("9. Delete score\n");
    printf("10. Search grades\n");
    printf("11. Grade per course\n");

    if(!fgets(line, sizeof(line), stdin)) {
        return -1;
    }
    if(sscanf(line, "%d", &queryId) != 1 || queryId < 0 || queryId > 11) {
        printf("Wrong Input: Enter a number 0-11\n");
        return -1;
    }
    return queryId;
}

// /* In the packet there should always be the student Id in the parametersBuffer*/


char* createQuery(int queryId, char *buffer, int size){
    char a[PARAMETER_SIZE];
    char b[PARAMETER_SIZE];
    char c[PARAMETER_SIZE];
    char d[PARAMETER_SIZE];
    char e[PARAMETER_SIZE];

    darr_t courseArray;
    initArrayCourses(&courseArray);

    switch(queryId){
        case 1:
            readLine("AM: ", a, sizeof(a));
            readLine("Name: ", b, sizeof(b));
            readLine("Surname: ", c, sizeof(c));
            readLine("Year: ", d, sizeof(d));
            snprintf(buffer, size, "1 | %s, %s, %s, %s\n", a, b, c, d);
            return buffer;
        case 2:
            readLine("AM: ", a, sizeof(a));
            readLine("Name: ", b, sizeof(b));
            readLine("Surname: ", c, sizeof(c));
            readLine("Year: ", d, sizeof(d));
            snprintf(buffer, size, "2 | %s, %s, %s, %s\n", a, b, c, d);
            return buffer;
        case 3:
            readLine("AM: ", a, sizeof(a));
            snprintf(buffer, size, "3 | %s\n", a);
            return buffer; // check what the user wants to change
        case 4:
            readCourses(&courseArray);
            readLine("AM: ", a, sizeof(a));
            readLine("Course AM: ", b, sizeof(b));
            snprintf(buffer, size, "4 | %s, %s\n", a, b);
            return buffer; // check if the student->year > course->semester ? yes : no
        case 5:
            readCourses(&courseArray);
            readLine("Course AM: ", a, sizeof(a));
            readLine("Add your description: ", b, sizeof(b));
            snprintf(buffer, size, "5 | %s, %s\n", a, b);
            return buffer; // check if the courseId exists
        case 6: // deletion
            list_t courseList; // stil haven't see nthe 
            
            readLine("AM: ", a, sizeof(a));
            readLine("Course AM: ", b, sizeof(b));
            snprintf(buffer, size, "6 | %s, %s\n", a, b);
            return buffer; // check if the student has this course
        case 7:
            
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
            return NULL;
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