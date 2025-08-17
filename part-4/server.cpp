#pragma once
#include "pointsCollection.hpp"
#include <sys/socket.h>
#include <netdb.h>
#include <iostream>
#include <unistd.h>
#include <string>
#include <sstream>
#include <poll.h>
#define INITIAL_CAPACITY 10
using std::string;
using std::cin;
using std::cout;
using std::endl;

struct graphData
{
    vector<PointsCollection> graphs;
    int currnetGraphIndex=-1;
    int numOfPoints=0;
};

static graphData gData;

//function here is similar to the main in part-3
string processCommand(string command){
    std::stringstream ss1(command);
    std::stringstream ss2(command);
    int num;
    float f1,f2;
    string wordCommand;
    char comma;
    if(command=="CH"){
        if(gData.currnetGraphIndex==-1)
            return "No graph created yet! can't  calculate CH";
        else
            if(gData.numOfPoints<gData.graphs[gData.currnetGraphIndex].getAmount())
                return"You haven't added enough points to the graph yet.";
            else
                return "The CH area of your selected points is " + std::to_string(gData.graphs[gData.currnetGraphIndex].calculateArea());
    }
    else if(ss1>>wordCommand>>num&& wordCommand=="Newgraph"&&num>0 &&ss1.eof()){
        gData.graphs.push_back(PointsCollection(num));
        gData.currnetGraphIndex++;
        gData.numOfPoints=0;
        return "New graph created with "+std::to_string(num)+" points.";
    }
    else if(ss2>>wordCommand>>f1>>comma>>f2 && comma==','&&ss2.eof()){
        if(wordCommand=="Newpoint"){
            if(gData.currnetGraphIndex==-1)
                return "No graph created yet! can't add a new point";
            else{
                if(gData.numOfPoints >= gData.graphs[gData.currnetGraphIndex].getAmount()) {
                    return "You have already added the maximum number of points to the current graph.";
                }
                else{
                    if(gData.graphs[gData.currnetGraphIndex].addPoint(f1,f2)){
                        gData.numOfPoints++;
                        return "Point ("+std::to_string(f1)+","+std::to_string(f2)+") added to last graph.";
                    }
                }
            }
                
        }
        else if(wordCommand=="Removepoint"){
            if(gData.currnetGraphIndex==-1)
                return "No graph created yet! can't remove a new point";
            else{
                if(gData.graphs[gData.currnetGraphIndex].removePoint(f1,f2)){
                    gData.numOfPoints--;
                    return "Point ("+std::to_string(f1)+","+std::to_string(f2)+") removed from last graph.";
                }
            }
        }
    }
    return "Invalid command! Please try again.";
}

//function sets up the server-side socket and listens for client connections
int setup_socket(){
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0) {
        std::cerr << "Error creating socket" << std::endl;
        exit(EXIT_FAILURE);
    }
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(9034);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if(bind(sockfd, (struct sockaddr*)&serverAddress, sizeof(serverAddress))){
        std::cerr << "Error binding socket" << std::endl;
        exit(EXIT_FAILURE);
    }

    if(listen(sockfd, SOMAXCONN)<0){
        std::cerr << "Error listening on socket" << std::endl;
        exit(EXIT_FAILURE);
    }
    std::cout << "Server listening on port 9034" << std::endl;
    return sockfd;
}
int main(){
    int sockfd = setup_socket();

    vector<pollfd> fds;
    fds[0].fd = sockfd;
    fds[0].events = POLLIN;

    while(true){
        int ready = poll(&fds[0], fds.size(), -1);
        if(ready < 0) {
            std::cerr << "Error in poll" << std::endl;
            close(sockfd);
            exit(EXIT_FAILURE);
        }
        if (fds[0].revents & POLLIN){
            //client-connection events
            int client_fd = accept(sockfd, nullptr, nullptr);
            if (client_fd >= 0) {
                std::cout<< "New client connected." <<std::endl;
                fds.push_back({client_fd, POLLIN});
            }
        }
        for(int i=1;i<fds.size();i++){
            if(fds[i].revents & POLLIN){
                //program goes here when a client sends a message or disconnects
                char buffer[1024] = {0};
                int n = read(fds[i].fd, buffer, sizeof(buffer));
                if(n<=0){
                    close(fds[i].fd);
                    fds.erase(fds.begin() + i);
                    i--;
                    std::cout << "Client disconnected." <<std::endl;
                }
                else{
                    buffer[n]='\0';
                    std::cout << "Message from client: " << buffer << std::endl;
                    string bufStr(buffer);
                    string response = processCommand(bufStr);
                    cout << "Server response: " << response << std::endl;
                    send(fds[i].fd, response.c_str(), response.size(), 0);
                }
            }
        }
        
    }
    close(sockfd);
    return 0;
}