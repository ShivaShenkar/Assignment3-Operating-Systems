#include <vector>
#include <utility>
#include <algorithm>
#include <cmath>
using std::vector;
using std::pair;
/// @brief Class to manage a collection of points and compute the convex hull and area.
/// @details This class allows adding points, removing points, calculating the convex hull, and computing
/// the area of the polygon formed by the convex hull using the shoelace formula.
class PointsCollection{
private:
    int amount;
    vector<pair<float,float>> points;
public:
    PointsCollection(int amount);
    void addPoint(float x,float y);
    double calculateArea();
    float cross(const std::pair<float, float>& O, const std::pair<float, float>& A, const std::pair<float, float>& B);
    vector<pair<float,float>> convex_hull();
    double shoelace_formula(const vector<pair<float,float>>& poly);
    
};