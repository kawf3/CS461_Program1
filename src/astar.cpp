#include "astar.h"
#include "heuristic.h"
#include "metrics.h"

struct AStarNode {
    int v;
    double f;
    bool operator<(const AStarNode& o) const { return f > o.f; } 
};

SearchResult astar(const vector<vector<int>>& adj, const vector<pair<double,double>>& coords, int src, int dst) {
    SearchResult R;
    auto t0 = chrono::high_resolution_clock::now();

    const int N = (int)adj.size();
    vector<double> g(N, numeric_limits<double>::infinity());
    vector<int> parent(N, -1);
    vector<char> closed(N, 0);

    priority_queue<AStarNode> pq;
    g[src] = 0.0;
    pq.push({src, heuristic_euclid(src, dst, coords)});
    R.maxFrontier = max(R.maxFrontier, (int)pq.size());

    while (!pq.empty()) {
        R.maxFrontier = max(R.maxFrontier, (int)pq.size());
        auto cur = pq.top(); pq.pop();
        int u = cur.v;

        if (u == dst) {
            vector<int> path;
            for (int v = dst; v != -1; v = parent[v]) path.push_back(v);
            reverse(path.begin(), path.end());
            R.pathIdx = move(path);
            // For A*, totalDistance is g[dst]
            R.totalDistance = g[dst];
            auto t1 = chrono::high_resolution_clock::now();
            R.micros = chrono::duration_cast<chrono::microseconds>(t1 - t0).count();
            return R;
        }
        if (closed[u]) continue;
        closed[u] = 1;

        for (int v : adj[u]) {
            double cost = euclid_pair(coords[u], coords[v]); 
            double tentative = g[u] + cost;
            if (tentative < g[v]) {
                g[v] = tentative;
                parent[v] = u;
                double f = tentative + heuristic_euclid(v, dst, coords);
                pq.push({v, f});
            }
        }
    }

    auto t1 = chrono::high_resolution_clock::now();
    R.micros = chrono::duration_cast<chrono::microseconds>(t1 - t0).count();
    return R; 
}
