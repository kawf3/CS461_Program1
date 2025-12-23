#pragma once
#include "common.h"

SearchResult iddfs(const vector<vector<int>>& adj, const vector<pair<double,double>>& coords, int src, int dst, int maxDepth=50);
