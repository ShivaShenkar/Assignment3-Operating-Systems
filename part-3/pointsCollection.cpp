#include "pointsCollection.hpp"


PointsCollection::PointsCollection(int amount){
        this->amount = amount;
}
bool PointsCollection::removePoint(float x,float y){
    auto it = std::find(points.begin(), points.end(), std::make_pair(x, y));
    if (it != points.end()) {
        points.erase(it);
    } else {
        std::cout << "Point (" << x << "," << y << ") was not found." << std::endl;
        return false;
    }
    return true;
}
bool PointsCollection::addPoint(float x,float y){
    auto it = std::find(points.begin(), points.end(), std::make_pair(x, y));
    if (it == points.end()) {
        points.emplace_back(x,y);
    } else {
        std::cout << "Point (" << x << "," << y << ") is already added." << std::endl;
        return false;
    }
    return true;
    
}
float PointsCollection::cross(const std::pair<float, float>& O, const std::pair<float, float>& A, const std::pair<float, float>& B) {
    return (A.first - O.first) * (B.second - O.second) - (A.second - O.second) * (B.first - O.first);
}
vector<pair<float,float>> PointsCollection::convex_hull(){
    std::vector<std::pair<float, float>> pts = points;
    int n = pts.size();
    if (n <= 1) return pts;

    // Sort points lexicographically
    std::sort(pts.begin(), pts.end());

    std::vector<std::pair<float, float>> hull;

    // Build lower hull
    for (const auto& p : pts) {
        while (hull.size() >= 2 && cross(hull[hull.size()-2], hull[hull.size()-1], p) <= 0)
            hull.pop_back();
        hull.push_back(p);
    }

    // Build upper hull
    size_t t = hull.size() + 1;
    for (int i = n-2; i >= 0; --i) {
        const auto& p = pts[i];
        while (hull.size() >= t && cross(hull[hull.size()-2], hull[hull.size()-1], p) <= 0)
            hull.pop_back();
        hull.push_back(p);
    }

    // Remove last point because it's the same as the first one
    if (!hull.empty())
        hull.pop_back();

    return hull;
}
double PointsCollection::shoelace_formula(const std::vector<std::pair<float, float>>& poly) {
    int n = poly.size();
    if (n < 3) return 0; // Not a polygon

    float area = 0;
    for (int i = 0; i < n; ++i) {
        const auto& [x1, y1] = poly[i];
        const auto& [x2, y2] = poly[(i + 1) % n];
        area += x1 * y2 - x2 * y1;
    }
    return std::abs(area) * 0.5;
}
double PointsCollection::calculateArea(){
    vector<pair<float,float>> ch = convex_hull();
    return shoelace_formula(ch);
}
