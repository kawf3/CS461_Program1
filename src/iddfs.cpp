#include "iddfs.h"
#include "metrics.h"

static bool dls(const vector<vector<int>>& adj, int u, int dst, int depth,
                vector<int>& path, vector<char>& onPath, int& maxFrontier) {
    path.push_back(u);
    onPath[u] = 1;
    maxFrontier = max(maxFrontier, (int)path.size()); 

    if (u == dst) return true;
    if (depth == 0) { onPath[u] = 0; path.pop_back(); return false; }

    for (int v : adj[u]) if (!onPath[v]) {
        if (dls(adj, v, dst, depth - 1, path, onPath, maxFrontier)) return true;
    }
    onPath[u] = 0;
    path.pop_back();
    return false;
}

SearchResult iddfs(const vector<vector<int>>& adj, const vector<pair<double,double>>& coords, int src, int dst, int maxDepth) {
    SearchResult R;
    auto t0 = chrono::high_resolution_clock::now();

    const int N = (int)adj.size();
    for (int depth = 0; depth <= maxDepth; ++depth) {
        vector<int> path;
        vector<char> onPath(N, 0);
        int localMax = 0;
        if (dls(adj, src, dst, depth, path, onPath, localMax)) {
            R.pathIdx = move(path);
            R.totalDistance = total_distance_on_path(R.pathIdx, coords);
            R.maxFrontier = max(R.maxFrontier, localMax);
            break;
        }
        R.maxFrontier = max(R.maxFrontier, localMax);
    }

    auto t1 = chrono::high_resolution_clock::now();
    R.micros = chrono::duration_cast<chrono::microseconds>(t1 - t0).count();
    return R;
}
