#pragma once
#include <sys/socket.h>
#include <netdb.h>
#include <stdlib.h>
#include <iostream>
#include <unistd.h>
//function sets up the client socket and connects to server
int setup_client(){
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0) {
        std::cerr << "Error creating socket" << std::endl;
        exit(EXIT_FAILURE);
    }
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(9034);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if(connect(sockfd, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0){
        std::cerr << "Error connecting to server" << std::endl;
        exit(EXIT_FAILURE);
    }
    std::cout << "Connected to server on port 9034" << std::endl;
    return sockfd;
}
int main(){
    int sockfd = setup_client();
    std::string command;
    //infinte loop to send commands to server, command "exit" will close the connection
    while(true){
        std::cout << "Enter command: (exit to quit): ";
        std::getline(std::cin, command);
        if(command == "exit") {
            close(sockfd);
            return 0;
        }
        send(sockfd, command.c_str(), command.size(), 0);
        char buf[1024];
        int n = read(sockfd, buf, sizeof(buf));
        if (n > 0) {
            std::cout << "Server response: " << std::string(buf, n) << std::endl;
        }
    }
    close(sockfd);
    return 0;
}