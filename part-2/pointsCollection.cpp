#include "pointsCollection.hpp"

/// cross function is the same for both classes
float cross(const std::pair<float, float>& O, const std::pair<float, float>& A, const std::pair<float, float>& B) {
    return (A.first - O.first) * (B.second - O.second) - (A.second - O.second) * (B.first - O.first);
}

/////////////////////////////////////Deque Implementation//////////////////////////////////////
pcDeque::pcDeque(int amount){
        this->amount = amount;
}
void pcDeque::addPoint(float x,float y){
        points.emplace_back(x,y);
}
double pcDeque::shoelace_formula(const deque<std::pair<float, float>>& poly) {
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
deque<pair<float,float>> pcDeque::convex_hull(){
    std::deque<std::pair<float, float>> pts = points;
    int n = pts.size();
    if (n <= 1) return pts;

    // Sort points lexicographically
    std::sort(pts.begin(), pts.end());

    deque<std::pair<float, float>> hull;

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

double pcDeque::calculateArea(){
    deque<pair<float,float>> ch = convex_hull();
    return shoelace_formula(ch);
}

/////////////////////////////////////List Implementation//////////////////////////////////////


pcList::pcList(int amount){
        this->amount = amount;
}
void pcList::addPoint(float x,float y){
        points.emplace_back(x,y);
}

double pcList::shoelace_formula(const list<std::pair<float, float>>& poly) {
    
    int n = poly.size();
    if (n < 3) return 0; // Not a polygon

    float area = 0;
    auto polyIt = poly.begin();
    for (int i = 0; i < n; ++i) {
        auto tempIt =poly.begin(); 
        const auto& [x1, y1] = *polyIt;
        for(int j=0;j<(i+1)%n;j++){
            tempIt++;
        }
        const auto& [x2, y2] = *tempIt;
        area += x1 * y2 - x2 * y1;
        ++polyIt;
    }
    return std::abs(area) * 0.5;
}
list<pair<float,float>> pcList::convex_hull(){
    list<pair<float, float>> pts = points;
    int n = pts.size();
    if (n <= 1) return pts;

    // Sort points lexicographically
    pts.sort([](const pair<float, float>& a, const pair<float, float>& b) {
        return a.first < b.first || (a.first == b.first && a.second < b.second);
    });

    list<std::pair<float, float>> hull;

    // Build lower hull
    //list doesn't support random access, so I used iterators
    for (const auto& p : pts) {
        auto lastIt = hull.end();
        --lastIt;
        auto secIt = lastIt;
        --secIt;
        while (hull.size() >= 2 && cross(*secIt, *lastIt, p) <= 0)
            hull.pop_back();
        hull.push_back(p);
    }

    // Build upper hull
    //same here regarding to iterators
    size_t t = hull.size() + 1;
    auto it = pts.end();
    ----it; 
    for (int i = n-2; i >= 0; --i) {
        const auto& p = *it;
        auto lastIt = hull.end();
        --lastIt;
        auto secIt = lastIt;
        --secIt;
        while (hull.size() >= t && cross(*secIt, *lastIt,p) <= 0)
            hull.pop_back();
        hull.push_back(p);
        --it;
    }

    // Remove last point because it's the same as the first one
    if (!hull.empty())
        hull.pop_back();

    return hull;
}

double pcList::calculateArea(){
    list<pair<float,float>> ch = convex_hull();
    return shoelace_formula(ch);
}