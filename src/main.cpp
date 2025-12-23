#include "common.h"
#include "graph.h"
#include "bfs.h"
#include "dfs.h"
#include "iddfs.h"
#include "bestfs.h"
#include "astar.h"
#include "metrics.h"

static int ask_choice() {
    cout << "\nSelect a search algorithm:\n"
         << "  1) Breadth-First Search (BFS)\n"
         << "  2) Depth-First Search (DFS)\n"
         << "  3) Iterative Deepening DFS (IDDFS)\n"
         << "  4) Best-First Search (Euclidean)\n"
         << "  5) A* (Euclidean)\n"
         << "Enter choice (1-5): ";
    int c;
    if (!(cin >> c)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); return -1; }
    return c;
}

static void print_result(const Graph& G, const SearchResult& R, const string& name) {
    cout << "\n=== " << name << " Results ===\n";
    if (R.pathIdx.empty()) {
        cout << "Path: (no path found)\n";
    } else {
        cout << "Path: " << G.prettyPath(R.pathIdx) << "\n";
        cout << "Node count (path length): " << R.pathIdx.size() << "\n";
    }
    cout << "Time: " << R.micros << " microseconds\n";
    cout << "Total Euclidean distance: " << fixed << setprecision(4) << R.totalDistance << "\n";
    cout << "Max frontier size: " << R.maxFrontier << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string coordPath = "coordinates.csv"; 
    string adjPath   = "Adjacencies.txt";

    Graph G;
    string err;
    if (!G.load(coordPath, adjPath, err)) {
        cout << "Error loading graph: " << err << "\n";
        return 1;
    }

    cout << "Loaded " << G.cityCount() << " cities.\n";

    while (true) {
        //City prompt
        cout << "\nEnter start city: ";
        string startRaw; cin >> ws; getline(cin, startRaw);
        cout << "Enter goal city: ";
        string goalRaw; getline(cin, goalRaw);

        string startKey = spaces_to_underscores(trim(startRaw));
        string goalKey  = spaces_to_underscores(trim(goalRaw));

        if (!G.hasCityKey(startKey) || !G.hasCityKey(goalKey)) {
            cout << "One or both cities not found. Check names (hint: try underscores or spaces).\n";
            continue;
        }

        int s = G.indexOf(startKey);
        int t = G.indexOf(goalKey);

        int choice = ask_choice();
        if (choice < 1 || choice > 5) {
            cout << "Invalid choice.\n";
            continue;
        }

        SearchResult R;
        const auto& A = G.adj();
        const auto& C = G.coords();

        switch (choice) {
            case 1: R = bfs(A, C, s, t);            print_result(G, R, "BFS"); break;
            case 2: R = dfs(A, C, s, t);            print_result(G, R, "DFS"); break;
            case 3: {
                cout << "Enter max depth for IDDFS (default 50): ";
                int md; 
                if (!(cin >> md)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); md = 50; }
                R = iddfs(A, C, s, t, md);
                print_result(G, R, "IDDFS");
                break;
            }
            case 4: R = best_first(A, C, s, t);     print_result(G, R, "Best-First (Euclidean)"); break;
            case 5: R = astar(A, C, s, t);          print_result(G, R, "A* (Euclidean)"); break;
        }

        cout << "\nRun again? (y/n): ";
        string ans; cin >> ans;
        if (ans.size() && (ans[0]=='n' || ans[0]=='N')) break;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
    }

    return 0;
}
