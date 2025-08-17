#include "pointsCollection.hpp"
#include <iostream>
#include <string>
#include <sstream>
using std::cin; 
using std::cout; 
using std::endl; 
using std::string;

bool isFloatPair(const string& input, float& a, float& b) {
    std::stringstream ss(input);
    char comma;

    if (ss >> a >> comma >> b && comma == ',' && ss.eof()) {
        return true;
    }
    return false;
} 

int main(){
    char cont='y';
    do{
        cout<<"Select type of points allocation (0 for deque, 1 for list):"<<endl;
        int choice;
        while (!(cin >> choice) || (choice != 0 && choice != 1)){
            cout<<"Invalid input! Please enter 0 for deque or 1 for list."<<endl;
            cin.clear(); // Clear the error state
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
        }
        cout<<"Type in the amount of points"<<endl;
        int num=0;
        while (!(cin>>num)||num <= 0){
            cout<<"wrong input! Try again."<<endl;
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            
        }
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        string line;
        float x,y;
        if(choice==0){
            pcDeque pcdq(num);
            for(int i=1;i<=num;++i){
                cout<<"insert pair #"<<i<<" (formatted as \"<float>,<float>\")"<<endl;
                std::getline(cin,line);
                while(!isFloatPair(line,x,y)){
                    cout<<"wrong input! Try again."<<endl;
                    std::getline(cin,line);
                }
                pcdq.addPoint(x,y);
            }
            cout<<"Deque: The CH area of your selected points is "<<pcdq.calculateArea()<<endl;

        }
        else{
            pcList pclst(num);
            for(int i=1;i<=num;++i){
                cout<<"insert pair #"<<i<<" (formatted as \"<float>,<float>\")"<<endl;
                std::getline(cin,line);
                while(!isFloatPair(line,x,y)){
                    cout<<"wrong input! Try again."<<endl;
                    std::getline(cin,line);
                }
                pclst.addPoint(x,y);
            }
            cout<<"List: The CH area of your selected points is "<<pclst.calculateArea()<<endl;
        }
        cout<<"Do you want to continue? (y/n)"<<endl;
        
        while (true) {
            cin >> cont;
            if (cont == 'y' || cont == 'Y' || cont == 'n' || cont == 'N') {
                break; // Valid input, exit the loop
            } else {
                cout << "Invalid input! Please enter 'y' or 'n': ";
                cin.clear(); // Clear the error state
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
            }
        }
    }while(cont == 'y' || cont == 'Y');

    return 0;
}
