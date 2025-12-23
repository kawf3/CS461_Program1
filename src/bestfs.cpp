#include "bestfs.h"
#include "heuristic.h"
#include "metrics.h"

struct BFNode {
    int v;
    double h;
    bool operator<(const BFNode& other) const { return h > other.h; } 
};

SearchResult best_first(const vector<vector<int>>& adj, const vector<pair<double,double>>& coords, int src, int dst) {
    SearchResult R;
    auto t0 = chrono::high_resolution_clock::now();

    const int N = (int)adj.size();
    vector<int> parent(N, -1);
    vector<char> closed(N, 0);

    priority_queue<BFNode> pq;
    pq.push({src, heuristic_euclid(src, dst, coords)});
    R.maxFrontier = max(R.maxFrontier, (int)pq.size());

    bool found = false;
    while (!pq.empty()) {
        R.maxFrontier = max(R.maxFrontier, (int)pq.size());
        auto cur = pq.top(); pq.pop();
        int u = cur.v;

        if (u == dst) { found = true; break; }
        if (closed[u]) continue;
        closed[u] = 1;

        for (int v : adj[u]) if (!closed[v]) {
            if (parent[v] == -1) parent[v] = u;
            pq.push({v, heuristic_euclid(v, dst, coords)});
        }
    }

    if (found) {
        vector<int> path;
        for (int v = dst; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        R.pathIdx = move(path);
        R.totalDistance = total_distance_on_path(R.pathIdx, coords);
    }

    auto t1 = chrono::high_resolution_clock::now();
    R.micros = chrono::duration_cast<chrono::microseconds>(t1 - t0).count();
    return R;
}
