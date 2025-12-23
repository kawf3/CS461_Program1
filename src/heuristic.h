#pragma once
#include "common.h"

inline double euclid_pair(pair<double,double> a, pair<double,double> b) {
    double dx = a.first - b.first;
    double dy = a.second - b.second;
    return sqrt(dx*dx + dy*dy);
}

inline double heuristic_euclid(int node, int goal, const vector<pair<double,double>>& coords) {
    return euclid_pair(coords[node], coords[goal]);
}
