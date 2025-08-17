#include "pointsCollection.hpp"
#include <stdio.h>
#include <string>
#include <sstream>
using std::string;
using std::cin;
using std::cout;
using std::endl;
int main(){
    cout<<"Type in your desired command! (type exit to exit program)"<<endl;
    vector<PointsCollection> graphs;
    int currnetGraphIndex=-1;
    int numOfPoints=0;
    string command;
    while (true) {
        std::getline(cin,command);
        std::stringstream ss1(command);
        std::stringstream ss2(command);
        int num;
        float f1,f2;
        string wordCommand;
        char comma;
        if(command=="exit"){
            cout<<"Exiting program..."<<endl;
            break;
        }
        else if(command=="CH"){
            if(currnetGraphIndex==-1)
                cout<<"No graph created yet! can't  calculate CH"<<endl;
            else
                if(numOfPoints<graphs[currnetGraphIndex].getAmount())
                    cout<<"You haven't added enough points to the graph yet."<<endl;
                else
                    cout<<"The CH area of your selected points is "<<graphs[currnetGraphIndex].calculateArea()<<endl;
        }
        else if(ss1>>wordCommand>>num&& wordCommand=="Newgraph"&&num>0 &&ss1.eof()){
            graphs.push_back(PointsCollection(num));
            currnetGraphIndex++;
            numOfPoints=0;
            cout<<"New graph created with "<<num<<" points."<<endl;
        }
        else if(ss2>>wordCommand>>f1>>comma>>f2 && comma==','&&ss2.eof()){
            if(wordCommand=="Newpoint"){
                if(currnetGraphIndex==-1)
                    cout<<"No graph created yet! can't add a new point"<<endl;
                else{
                    if(numOfPoints >= graphs[currnetGraphIndex].getAmount()) {
                        cout<<"You have already added the maximum number of points to the current graph."<<endl;
                    }
                    else{
                        if(graphs[currnetGraphIndex].addPoint(f1,f2)){
                            numOfPoints++;
                            cout<<"Point ("<<f1<<","<<f2<<") added to last graph."<<endl;
                        }
                    }
                }
                    
            }
            else if(wordCommand=="Removepoint"){
                if(currnetGraphIndex==-1)
                    cout<<"No graph created yet! can't remove a new point"<<endl;
                else{
                    if(graphs[currnetGraphIndex].removePoint(f1,f2)){
                        numOfPoints--;
                        cout<<"Point ("<<f1<<","<<f2<<") removed last graph."<<endl;
                    }
                }
            }
            else{
                cout<<"Invalid command! Please try again."<<endl;
            }
        }
        else{
            cout<<"Invalid command! Please try again."<<endl;
        }
    }

    return 0;
}