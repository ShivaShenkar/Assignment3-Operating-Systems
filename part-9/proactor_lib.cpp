#pragma once
#include <poll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stack>
#include <string>
#include <stdlib.h>
#include <unistd.h>
#include <vector>
#include <iostream>
#include <map>
using namespace std;

typedef void * (*proactorFunc) (void* sockfd);
map<pthread_t,int*> threadsMap;


pthread_t startProactor(int sockfd,proactorFunc threadFunc){

    int client_fd = accept(sockfd, nullptr, nullptr);
    if (client_fd >= 0) {
        cout << "New client connected." << endl;
        pthread_t tid;
        int* socket_ptr = new int(client_fd);
        pthread_create(&tid,nullptr,threadFunc,socket_ptr);
        //map stores thread ID and its associated socket pointer
        //in order to not make memory leaks
        threadsMap[tid] = socket_ptr;
        return tid; 
    }
    return pthread_t(); //empty thread if accept fails
}

int stopProactor(pthread_t tid){
    pthread_cancel(tid);
    if(threadsMap.find(tid) != threadsMap.end()) {
        int* socket_ptr = threadsMap[tid];
        close(*socket_ptr);
        delete socket_ptr;
        threadsMap.erase(tid);
    }
    return 0;
}