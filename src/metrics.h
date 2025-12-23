#pragma once
#include "common.h"

inline double total_distance_on_path(const vector<int>& path, const vector<pair<double,double>>& coords) {
    if (path.size() < 2) return 0.0;
    double total = 0.0;
    for (size_t i = 1; i < path.size(); ++i) {
        auto a = coords[path[i-1]];
        auto b = coords[path[i]];
        double dx = a.first - b.first;
        double dy = a.second - b.second;
        total += sqrt(dx*dx + dy*dy);
    }
    return total;
}
