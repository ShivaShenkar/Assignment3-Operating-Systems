#include "pointsCollection.hpp"
#include <iostream>
#include <string>
#include <sstream>
using std::cin; 
using std::cout; 
using std::endl; 
using std::string;

/// function checks if input was a valid float pair
bool isFloatPair(const string& input, float& a, float& b) {
    std::stringstream ss(input);
    char comma;

    if (ss >> a >> comma >> b && comma == ',' && ss.eof()) {
        return true;
    }
    return false;
} 

int main(){
    cout<<"Type in the amount of points"<<endl;
    int num;
    while (!(cin>>num))
    {
        cout<<"wrong input! Try again."<<endl;
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //clear the input buffer
        cout<<"Type in the amount of points"<<endl;
    }
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    string line;
    float x,y;
    PointsCollection pc(num);
    //loop to insert all points
    for(int i=1;i<=num;++i){
        cout<<"insert pair #"<<i<<" (formatted as \"<float>,<float>\")"<<endl;
        std::getline(cin,line);
        while(!isFloatPair(line,x,y)){
            cout<<"wrong input! Try again."<<endl;
            std::getline(cin,line);
        }
        pc.addPoint(x,y);
    }

    
     cout<<"The CH area of your selected points is "<<pc.calculateArea()<<endl;
    return 0;
}
