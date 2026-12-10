#include "library.h"

// void sendPacket(int questionId, char ...parameters);
int showMenu();


/*
- Client has to establish a connection between him and the server
    {
        - Create a socket; (socket())
        - Connect to the server; (connect())
        - Receive data; (recv())
    }
*/

int main(){


    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8000);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    int checkForConnection = connect(clientSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress));

    if(checkForConnection == -1){
        printf("Client: Error: The connection failed\n");
    } else {
        char stringData[255];

        recv(clientSocket, stringData, sizeof(stringData), 0);
        printf("Message: %s\n", stringData);
    }

    int toServer = send(clientSocket, result, sizeof(result, 0));

    close(clientSocket);
    return 0;
}

int showMenu(){
    int queryId = -1;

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

    if(scanf("%d", &queryId) != 1 || queryId < 0 || queryId > 11){
        return -1;
    }
    return queryId;
}

/* In the packet there should always be the student Id in the parametersBuffer*/

char *createPacket(int queryId, const char *parametersBuffer){ // <Query><Parameters>
    char *packet = malloc(BUFFER_SIZE);
    snrpintf(packet, BUFFER_SIZE, "%d | %s", queryId, parametersBuffer);
    return packet;
}

char *getChoice(int queryId){ // a switch case function in order to get more info
    char *parameters = malloc(BUFFER_SIZE);
    char *packet = malloc(BUFFER_SIZE);

    switch(queryId){
        case 0:
            break; // check if i should parse a disconnect
        case 1:
            parameters = enterStudentDetails();
            break;
        case 2:
            parameters = updateStudentDetails();
            break;
        case 3:
            parameters = deleteStudentDetails();
            break;
        case 4;
            parameters = enterCourse();
            break;
    }

    packet = createPacket(queryId, parameters);
    free(parameters);
    return packet;
}

char *enterStudentDetails(){
    int studentId;
    char name[BUFFER_SIZE];
    char surname[BUFFER_SIZE];
    int semester;
    int coursesOfAttendance;
    char *buffer = malloc(BUFFER_SIZE);

    printf("Enter below your details:\n");

    printf("Student ID: \n");
    scanf("%d", &studentId);

    printf("Name: \n");
    scanf("%s", &name);

    printf("Surname: \n");
    scanf("%s", &surname);
    
    printf("Semester: \n");
    scanf("%d", &semester);
    
    printf("CourseOfAttendance: \n");
    scanf("%d", &coursesOfAttendance);
    
    snprintf(buffer, BUFFER_SIZE, "%d, %s, %s, %d, %d\n", studentId, name, surname, semester, coursesOfAttendance);

    return buffer;
}

char *updateStudentDetails(){
    char name[BUFFER_SIZE];
    char surname[BUFFER_SIZE];
    int semester;
    int option;
    char *buffer = malloc(BUFFER_SIZE);

    printf("What do you want to update?\n");
    printf("1. Name\n");
    printf("2. Surname\n");
    printf("3. Semester\n");
    printf("4. Exit\n");

    if(scanf("%d", &option) != 1 || option == 4){
        free(buffer);
        return NULL;
    }

    switch(option){
        case(1):
            printf("Enter your name: \n");
            scanf("%s", &name);
            snprintf(buffer, BUFFER_SIZE, "1, %s", name);
            break;
        case(2):
            printf("Enter your surname: \n");
            scanf("%s", &surname);
            snprintf(buffer, BUFFER_SIZE, "2, %s", surname);
            break;
        case(3):
            printf("Enter your semester: \n");
            scanf("%d", &semester);
            snprintf(buffer, BUFFER_SIZE, "3, %d", semester);
            break;
        default:
            printf("Choose from 1-3");
            free(buffer);
            break;
    }
    return buffer;
}

char *deleteStudentDetails(){
    char *buffer = malloc(BUFFER_SIZE);
    int studentId;

    printf("Enter your student id:\n");
    scanf("%d", &studentId);

    snprintf(buffer, BUFFER_SIZE, "%d", studentId);
    return buffer;
}

char *enterCourse(){
    char title[BUFFER_SIZE];
    char *buffer = malloc(BUFFER_SIZE);
    
    printf("Which course would you like to attend? :\n");
    scanf("%s", &title);

    snprintf(buffer, BUFFER_SIZE, "%s", title);
    return buffer;
    /*
        I have to think whether the student can:
        1. First see the whole courses of the uni? Maybe take the data from the subjects 
        - Yes have a table of courses from each semester that they can attend based on the semester there in




        I have to check:
        1. If the course exits and if yes to match it.
        2. If the teaching semester of the course is bigger or similar with the semester of the student
    */
}

char updateCourses(){
    

}