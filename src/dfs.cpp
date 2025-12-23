#include "dfs.h"
#include "metrics.h"

SearchResult dfs(const vector<vector<int>>& adj, const vector<pair<double,double>>& coords, int src, int dst) {
    SearchResult R;
    auto t0 = chrono::high_resolution_clock::now();

    const int N = (int)adj.size();
    vector<int> parent(N, -1);
    vector<char> vis(N, 0);
    stack<int> st;
    st.push(src);
    vis[src] = 1;
    R.maxFrontier = max(R.maxFrontier, (int)st.size());

    bool found = false;
    while (!st.empty()) {
        R.maxFrontier = max(R.maxFrontier, (int)st.size());
        int u = st.top(); st.pop();
        if (u == dst) { found = true; break; }
        for (int v : adj[u]) if (!vis[v]) {
            vis[v] = 1;
            parent[v] = u;
            st.push(v);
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
