#pragma once

#include <fstream>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <sstream>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

struct SearchResult {
    vector<int> pathIdx;     
    long long micros = 0;     
    double totalDistance = 0; 
    int maxFrontier = 0;      
};


inline string trim(const string& s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

inline string spaces_to_underscores(string s) {
    for (auto& ch : s) if (ch == ' ') ch = '_';
    return s;
}

inline string underscores_to_spaces(string s) {
    for (auto& ch : s) if (ch == '_') ch = ' ';
    return s;
}
