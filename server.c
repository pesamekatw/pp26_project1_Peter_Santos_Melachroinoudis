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
        int pipeFd[2];
        int clientSocket = accept(serverSocket, NULL, NULL);
        if(clientSocket == -1){
            perror("Couldn't accept the client");
            return -1;
        }
        pipe(pipeFd);
        pid = fork();
        if (pid == 0) { //child process
            close(serverSocket);
            // send the query to another process trough a pipe.
            ssize_t bytesRead = recv(clientSocket, clientMessage, sizeof(clientMessage) - 1, 0);
            if (bytesRead > 0) {
                clientMessage[bytesRead] = '\0';
                printf("Client (%d) received: %s", getpid(), clientMessage);
                write(pipeFd[1], clientMessage, strlen(clientMessage));
                char pipeMessage[strlen(clientMessage)];
                ssize_t totalRead = 0;

                while(totalRead < strlen(clientMessage)){
                    ssize_t n = read(pipeFd[0], pipeMessage + totalRead, strlen(clientMessage) - totalRead);
                    if(n<=0){
                        break;
                    }
                    totalRead+= (size_t)n;
                }
                pipeMessage[totalRead] = '\0';
                printf("Client (%d) got from pipe: %s", getpid(), pipeMessage);
                send(clientSocket, serverMessage, strlen(serverMessage), 0);
            } else if (bytesRead < 0) {
                perror("recv failed");
            }

            close(clientSocket);
            return 0;
        } else if (pid < 0) {
            perror("Error in the fork");
            close(clientSocket);
            continue;
        }

    // Parent closes its copy of clientSocket and keeps listening
    close(clientSocket);
    waitpid(-1, NULL, WNOHANG);
    }
    close(serverSocket);
    return 0;
}

