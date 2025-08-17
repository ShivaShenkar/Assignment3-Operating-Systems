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
using namespace std;


using namespace std;

typedef void * (*proactorFunc) (void* sockfd);



pthread_t startProactor(int sockfd,proactorFunc threadFunc){

    int client_fd = accept(sockfd, nullptr, nullptr);
    if (client_fd >= 0) {
        cout << "New client connected." << endl;
        pthread_t tid;
        int* socket_ptr = new int(client_fd);
        pthread_create(&tid,nullptr,threadFunc,socket_ptr);
        pthread_detach(tid);
        return tid; 
    }
    return pthread_t(); //empty thread if accept fails
}

int stopProactor(pthread_t tid){
    pthread_cancel(tid);
    return 0;
}