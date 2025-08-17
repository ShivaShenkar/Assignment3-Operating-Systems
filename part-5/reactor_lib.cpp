#pragma once
#include "pointsCollection.hpp"
#include <sys/socket.h>
#include <netdb.h>
#include <iostream>
#include <unistd.h>
#include <string>
#include <sstream>
#include <poll.h>
typedef void* (*reactorFunc)(int fd);
using namespace std;

//decleration of client event handler function which is implemented in server.cpp
void* handle_client_event(int fd);


struct ReactorData{
    vector<pollfd> fds;
    vector<reactorFunc> handlers;
};

void *startReactor(){
    ReactorData *reactor = new ReactorData();
    return reactor;
}
//reacotr function handle client events (new connection,disconnection,messages)
void reactorFunction(void * reactor){
    ReactorData *r = static_cast<ReactorData*>(reactor);
    vector<pollfd> fds = r->fds;
    vector<reactorFunc> handlers = r->handlers;
    for(;;){
        int ready = poll(&fds[0], fds.size(), -1);
        if(ready < 0) {
            std::cerr << "Error in poll" << std::endl;
            stopReactor(reactor);
            exit(EXIT_FAILURE);
        }
        if(fds[0].revents & POLLIN){
            int client_fd = accept(fds[0].fd, nullptr, nullptr);

            if (client_fd >= 0) {
                std::cout<< "New client connected." <<std::endl;
            }
            addFdToReactor(reactor,client_fd,handle_client_event);
        }
        for(int i=1;i<fds.size();i++){
            if(fds[i].revents & POLLIN){
                handlers[i](fds[i].fd);
            }
        }
    }
}
int addFdToReactor(void * reactor, int fd, reactorFunc func){
    ReactorData *r = static_cast<ReactorData*>(reactor);
    r->fds.push_back({fd, POLLIN});
    r->handlers.push_back(func);
    return 0;
}
int removeFdFromReactor(void * reactor, int fd){
    ReactorData *r = static_cast<ReactorData*>(reactor);
    for(int i = 0; i < r->fds.size(); i++) {
        if(r->fds[i].fd == fd) {
            close(r->fds[i].fd);
            r->fds.erase(r->fds.begin() + i);
            r->handlers.erase(r->handlers.begin() + i);
            return 0;
        }
    }
    return -1; 
}
int stopReactor(void * reactor){
    ReactorData *r = static_cast<ReactorData*>(reactor);
    for(auto &pfd : r->fds) {
        close(pfd.fd);
    }
    delete r;
    reactor = nullptr;
    std::cout << "Reactor stopped." << std::endl;
    return 0;
}