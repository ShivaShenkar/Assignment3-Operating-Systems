#include <list>
#include <utility>
#include <algorithm>
#include <cmath>
#include <deque>
using std::list;
using std::deque;
using std::pair;
/// @brief file contains two types of pointsCollection class. One with implementation of deque and the other with a list.
class pcDeque{
private:
    int amount;
    deque<pair<float,float>> points;
public:
    pcDeque(int amount);
    void addPoint(float x,float y);
    double calculateArea();
    deque<pair<float,float>> convex_hull();
    double shoelace_formula(const deque<pair<float,float>>& poly);
    
};
class pcList{
private:
    int amount;
    list<pair<float,float>> points;
public:
    pcList(int amount);
    void addPoint(float x,float y);
    double calculateArea();
    list<pair<float,float>> convex_hull();
    double shoelace_formula(const list<pair<float,float>>& poly);
    
};