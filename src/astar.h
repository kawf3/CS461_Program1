#pragma once
#include "common.h"

SearchResult astar(const vector<vector<int>>& adj, const vector<pair<double,double>>& coords, int src, int dst);
