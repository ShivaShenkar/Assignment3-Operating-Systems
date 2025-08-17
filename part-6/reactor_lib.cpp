#pragma once
#include <netdb.h>
#include <unistd.h>
#include <string>
#include <poll.h>
#include <vector>
#include <iostream>
typedef void* (*reactorFunc)(int fd);
using namespace std;

void* handle_client_event(int fd);


struct ReactorData{
    vector<pollfd> fds;
    vector<reactorFunc> handlers;
};

void *startReactor(){
    ReactorData *reactor = new ReactorData();
    return reactor;
}
int stopReactor(void * reactor){
    ReactorData *r = static_cast<ReactorData*>(reactor);
    for(auto &pfd : r->fds) {
        close(pfd.fd);
    }
    delete r;
    reactor = nullptr;
    cout << "Reactor stopped." << endl;
    return 0;
}

int addFdToReactor(void * reactor, int fd, reactorFunc func){
    ReactorData *r = static_cast<ReactorData*>(reactor);
    r->fds.push_back({fd, POLLIN});
    r->handlers.push_back(func);
    return 0;
}
int removeFdFromReactor(void * reactor, int fd){
    ReactorData *r = static_cast<ReactorData*>(reactor);
    for(int i = 1; i < r->fds.size(); i++) {
        if(r->fds[i].fd == fd) {
            close(r->fds[i].fd);
            r->fds.erase(r->fds.begin() + i);
            r->handlers.erase(r->handlers.begin() + i);
            return 0;
        }
    }
    return -1; 
}

void reactorFunction(void * reactor){
    ReactorData *r = static_cast<ReactorData*>(reactor);
    for(;;){
        int ready = poll(&((r->fds)[0]), r->fds.size(), -1);
        if(ready < 0) {
            cerr << "Error in poll" << endl;
            stopReactor(reactor);
            exit(EXIT_FAILURE);
        }
        if(r->fds[0].revents & POLLIN){
            int client_fd = accept(r->fds[0].fd, nullptr, nullptr);

            if (client_fd >= 0) {
                cout<< "New client connected." <<endl;
                addFdToReactor(reactor,client_fd,handle_client_event);
            }
            
        }
        for(int i=1;i<r->fds.size();i++){
            if(r->fds[i].revents & POLLIN){
                r->handlers[i](r->fds[i].fd);
            }
        }
    }
}

