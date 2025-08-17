
#pragma once
#include "reactor_lib.cpp"
#include "pointsCollection.hpp"
#include <sys/socket.h>
#include <sstream>
#include <vector>
#include <iostream>


struct graphData
{
    vector<PointsCollection> graphs;
    int currnetGraphIndex=-1;
    int numOfPoints=0;
};

static graphData gData;
static void* reactor = startReactor();

string processCommand(string command){
    stringstream ss1(command);
    stringstream ss2(command);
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
                return "The CH area of your selected points is " + to_string(gData.graphs[gData.currnetGraphIndex].calculateArea());
    }
    else if(ss1>>wordCommand>>num&& wordCommand=="Newgraph"&&num>0 &&ss1.eof()){
        gData.graphs.push_back(PointsCollection(num));
        gData.currnetGraphIndex++;
        gData.numOfPoints=0;
        return "New graph created with "+to_string(num)+" points.";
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
                        return "Point ("+to_string(f1)+","+to_string(f2)+") added to last graph.";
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
                    return "Point ("+to_string(f1)+","+to_string(f2)+") removed from last graph.";
                }
                return "Point ("+to_string(f1)+","+to_string(f2)+") was not found.";
            }
        }
    }
    return "Invalid command! Please try again.";
}

int setup_socket(){
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0) {
        cerr << "Error creating socket" << endl;
        exit(EXIT_FAILURE);
    }
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(9034);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if(bind(sockfd, (struct sockaddr*)&serverAddress, sizeof(serverAddress))){
        perror("bind");
        cerr << "Error binding socket" << endl;
        exit(EXIT_FAILURE);
    }

    if(listen(sockfd, SOMAXCONN)<0){
        cerr << "Error listening on socket" << endl;
        exit(EXIT_FAILURE);
    }
    cout << "Server listening on port 9034" << endl;
    return sockfd;
}


//implementation of handle_client_event in reactor_lib.cpp
void* handle_client_event(int fd){
    char buffer[1024];
    int n = read(fd, buffer, sizeof(buffer) - 1);
    if (n <= 0) {
        removeFdFromReactor(reactor,fd);
        cout<< "Client disconnected or error occurred." << endl;
        return nullptr;
         // Client disconnected or error
    }
    buffer[n] = '\0'; // Null-terminate the string
    string command(buffer);
    cout<< "Received command: " << command << endl;

    string response = processCommand(command);
    cout<< "Server response: " << response << endl;
    send(fd, response.c_str(), response.size(), 0);
    
    return reactor; 
}


int main(){
   
    int sockfd = setup_socket();
    addFdToReactor(reactor, sockfd, nullptr);
    reactorFunction(reactor);
    stopReactor(reactor);
    return 0;
}