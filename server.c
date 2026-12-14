#include "library.h"


int main(){

    char serverMessage[255] = "Message from the server\n";
    char clientMessage[255];
    int serverSocket;
    int opt = 1;
    pid_t pid;

    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if(serverSocket == -1){
        perror("Couldn't create the server socket");
        return -1;
    }else{
        printf("Server socket was succesfully created\n");
    }

    if(setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) != 0) {
        perror("Coudln't use the same address or port");
        return -1;
    }else{
        printf("Socket options have been set\n");
    }

    if(bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) != 0){
        perror("Couldn't bind the server socket");
        return -1;
    }else{
        printf("Server socket was succesfully binded\n");
    }

    if(listen(serverSocket, NUMBER_OF_CLIENTS) != 0){
        perror("Couldn't listen for clients");
        return -1;
    }else{
        printf("Server socket is listening...\n");
    }

    while(1){
        int clientSocket = accept(serverSocket, NULL, NULL);
        if(clientSocket == -1){
            perror("Couldn't accept the client");
            return -1;
        }
        pid = fork();
        if(pid == -1){
            perror("Couldn't create a child process");
            return -1;
        }else{
            printf("Process: %d\n", pid);
        }


        recv(clientSocket, clientMessage, sizeof(clientMessage)-1, 0);
        printf("%s", clientMessage);
        send(clientSocket, serverMessage, strlen(serverMessage), 0);
        close(clientSocket);
    }
    close(serverSocket);
    return 0;
}

