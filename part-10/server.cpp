
#pragma once
#include "proactor_lib.cpp"
#include "pointsCollection.hpp"
#include <sstream>


struct graphData
{
    vector<PointsCollection> graphs;
    int currnetGraphIndex=-1;
    int numOfPoints=0;
};

static graphData gData;
pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
bool is_ch_over_100=false;

string processCommand(string command){
    
    stringstream ss1(command);
    stringstream ss2(command);
    int num;
    float f1,f2;
    string wordCommand;
    char comma;
    string res;
    if(command=="CH"){
        if(gData.currnetGraphIndex==-1)
            return "No graph created yet! can't  calculate CH";
        else
            if(gData.numOfPoints<gData.graphs[gData.currnetGraphIndex].getAmount())
                return"You haven't added enough points to the graph yet.";
            else{
                pthread_mutex_lock(&mtx);
                double ch_res =gData.graphs[gData.currnetGraphIndex].calculateArea(); 
                res = "The CH area of your selected points is " + to_string(ch_res);
                if(ch_res>=100 &&!is_ch_over_100){
                    is_ch_over_100=true;
                    pthread_cond_signal(&cond);
                }
                else if(ch_res<100 &&is_ch_over_100){
                    is_ch_over_100=false;
                    pthread_cond_signal(&cond);
                }
                pthread_mutex_unlock(&mtx);
                return res;
                
            }
    }
    else if(ss1>>wordCommand>>num&& wordCommand=="Newgraph"&&num>0 &&ss1.eof()){
        pthread_mutex_lock(&mtx);
        gData.graphs.push_back(PointsCollection(num));
        gData.currnetGraphIndex++;
        gData.numOfPoints=0;
        res = "New graph created with "+to_string(num)+" points.";
        pthread_mutex_unlock(&mtx);
        return res;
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
                        pthread_mutex_lock(&mtx);
                        gData.numOfPoints++;
                        res = "Point ("+to_string(f1)+","+to_string(f2)+") added to last graph.";
                        pthread_mutex_unlock(&mtx);
                        return res;
                    }
                    else{
                        return "Point ("+to_string(f1)+","+to_string(f2)+") is already added.";
                    }
                }
            }
                
        }
        else if(wordCommand=="Removepoint"){
            if(gData.currnetGraphIndex==-1)
                return "No graph created yet! can't remove a new point";
            else{
                if(gData.graphs[gData.currnetGraphIndex].removePoint(f1,f2)){
                    pthread_mutex_lock(&mtx);
                    gData.numOfPoints--;
                    res = "Point ("+to_string(f1)+","+to_string(f2)+") removed from last graph.";
                    pthread_mutex_unlock(&mtx);
                    return res;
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



void* handle_client_event(void* fd){
    while (true){
        char buffer[1024];
        int n = read(*(int*)fd, buffer, sizeof(buffer) - 1);
        if (n <= 0) {
            cout<< "Client disconnected or error occurred." << endl;
            break;
        }
        buffer[n] = '\0'; // Null-terminate the string
        string command(buffer);
        cout<< "Received command: " << command << endl;

        string response = processCommand(command);
        cout<< "Server response: " << response << endl;
        send(*(int*)fd, response.c_str(), response.size(), 0);
    }
    close(*(int*)fd);
    return nullptr;
}

//function is called when a thread signals via pthread_cond_signal()
//lines 41 and 45
void *worker (void* ptr){
    while(true){
        pthread_mutex_lock(&mtx);
        pthread_cond_wait(&cond, &mtx);
        //code here is after the signal is sent
        if(is_ch_over_100)
            cout<<"At Least 100 units belongs to CH"<<endl;
        else
            cout<<"At Least 100 units no longer belongs to CH"<<endl;
        pthread_mutex_unlock(&mtx);
        
    }
}

int main(){
   
    int sockfd = setup_socket();
    pollfd pfd = {sockfd,POLLIN,0};
    pthread_t worker_thread;
    //creates an extra thread that waits for the conditions to happen
    pthread_create(&worker_thread, nullptr, worker, nullptr);
    pthread_detach(worker_thread);
    while(true){
        int ready = poll(&pfd, 1, -1);
        if(ready < 0) {
            cerr << "Error in poll" << endl;
            close(sockfd);
            exit(EXIT_FAILURE);
        }
        if (pfd.revents & POLLIN){
            pthread_t tid = startProactor(sockfd, handle_client_event);
        }
    }
    close(sockfd);
    return 0;
}