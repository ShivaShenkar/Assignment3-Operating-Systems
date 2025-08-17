#pragma once
#include "pointsCollection.hpp"
#include <sys/socket.h>
#include <netdb.h>
#include <iostream>
#include <unistd.h>
#include <string>
#include <sstream>
#include <poll.h>
#include <thread>
#include <mutex>
#define INITIAL_CAPACITY 10
using namespace std;

struct graphData
{
    vector<PointsCollection> graphs;
    int currnetGraphIndex=-1;
    int numOfPoints=0;
};

static graphData gData;
static mutex mtx;

string processCommand(string command){
    //mutex is set on entrance of the proccessCommand function to ensure thread safety
    lock_guard<mutex> lock(mtx);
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
            }
        }
    }
    //mutex is unlocked automatically when it goes out of scope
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

void handle_client_event(int fd,char* buffer){
    cout << "Message from client: " << buffer << endl;
    string bufStr(buffer);
    string response = processCommand(bufStr);
    cout << "Server response: " << response << endl;
    send(fd, response.c_str(), response.size(), 0);
}


int main(){
    int sockfd = setup_socket();
    
    vector<pollfd> fds;
    vector<thread> threads;
    fds.push_back({sockfd,POLLIN});

    while(true){
        int ready = poll(&fds[0], fds.size(), -1);
        if(ready < 0) {
            cerr << "Error in poll" << endl;
            close(sockfd);
            exit(EXIT_FAILURE);
        }
        if (fds[0].revents & POLLIN){
            int client_fd = accept(sockfd, nullptr, nullptr);
            if (client_fd >= 0) {
                cout<< "New client connected." <<endl;
                fds.push_back({client_fd, POLLIN});
                
            }
        }
        for(int i=1;i<fds.size();i++){
            if(fds[i].revents & POLLIN){
                char buffer[1024] = {0};
                int n = read(fds[i].fd, buffer, sizeof(buffer));
                if(n<=0){
                    close(fds[i].fd);
                    fds.erase(fds.begin() + i);
                    i--;
                    cout << "Client disconnected." <<endl;
                }
                else{
                    buffer[n]='\0';
                    //when a new client arrives, a new thread is created to handle the client
                    //this thread runs independently from main thread
                    thread th(handle_client_event,fds[i].fd,buffer);
                    th.detach();
                    threads.push_back(move(th));
                }
            }
        }
        
    }
    close(sockfd);
    return 0;
}