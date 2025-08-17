#include <vector>
#include <utility>
#include <algorithm>
#include <iostream>
#include <cmath>
using std::vector;
using std::pair;
class PointsCollection{
private:
    int amount;
    vector<pair<float,float>> points;
public:
    PointsCollection(int amount);
    int getAmount() const { return amount; }
    bool removePoint(float x,float y);
    bool addPoint(float x,float y);
    double calculateArea();
    float cross(const std::pair<float, float>& O, const std::pair<float, float>& A, const std::pair<float, float>& B);
    vector<pair<float,float>> convex_hull();
    double shoelace_formula(const vector<pair<float,float>>& poly);
    
};