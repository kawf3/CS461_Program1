#include "graph.h"

bool Graph::load(const string& coordinatesTsv, const string& adjacenciesTxt, string& err) {
    adjList_.clear(); coords_.clear(); cityToIndex_.clear(); indexToCity_.clear();

    if (!parseCoordinatesTSV(coordinatesTsv, err)) return false;
    adjList_.assign(indexToCity_.size(), {});

    if (!parseAdjacencies(adjacenciesTxt, err)) return false;
    return true;
}

bool Graph::parseCoordinatesTSV(const string& path, string& err) {
    ifstream in(path);
    if (!in) { err = "Failed to open coordinates TSV: " + path; return false; }
    string line;
    int lineNo = 0;
    while (getline(in, line)) {
        lineNo++;
        line = trim(line);
        if (line.empty()) continue;
        vector<string> parts;
        {
            string cur; 
            for (char c: line) {
                if (c == '\t') { parts.push_back(cur); cur.clear(); }
                else cur.push_back(c);
            }
            parts.push_back(cur);
        }
        if (parts.size() != 3) {
            err = "Bad TSV format at line " + to_string(lineNo) + ": expected 3 columns (City<TAB>Lat<TAB>Lon)";
            return false;
        }
        string cityRaw = trim(parts[0]);
        string latS = trim(parts[1]);
        string lonS = trim(parts[2]);

        string key = spaces_to_underscores(cityRaw);

        char* endp = nullptr;
        double lat = strtod(latS.c_str(), &endp);
        if (endp == latS.c_str()) { err = "Invalid latitude at line " + to_string(lineNo); return false; }
        endp = nullptr;
        double lon = strtod(lonS.c_str(), &endp);
        if (endp == lonS.c_str()) { err = "Invalid longitude at line " + to_string(lineNo); return false; }

        if (!cityToIndex_.count(key)) {
            int idx = (int)indexToCity_.size();
            cityToIndex_[key] = idx;
            indexToCity_.push_back(key);
            coords_.push_back({lat, lon});
        } else {
            int idx = cityToIndex_[key];
            coords_[idx] = {lat, lon};
        }
    }
    return true;
}

bool Graph::parseAdjacencies(const string& path, string& err) {
    ifstream in(path);
    if (!in) { err = "Failed to open adjacencies: " + path; return false; }
    string line;
    int lineNo = 0;
    while (getline(in, line)) {
        lineNo++;
        line = trim(line);
        if (line.empty()) continue;
        string a, b;
        {
            stringstream ss(line);
            if (!(ss >> a >> b)) {
                if (!a.empty() && a[0] == '#') continue;
                err = "Bad adjacency line " + to_string(lineNo) + ": expected two city tokens";
                return false;
            }
        }
        if (!cityToIndex_.count(a) || !cityToIndex_.count(b)) {
            err = "Adjacency references unknown city at line " + to_string(lineNo) +
                  " -> '" + a + "' or '" + b + "'. Ensure coordinates TSV includes it.";
            return false;
        }
        addEdge(cityToIndex_[a], cityToIndex_[b]);
    }
    return true;
}

void Graph::addEdge(int u, int v) {
    if (u == v) return;
    auto link = [&](int x, int y) {
        auto& L = adjList_[x];
        if (find(L.begin(), L.end(), y) == L.end())
            L.push_back(y);
    };
    link(u, v);
    link(v, u);
}

string Graph::prettyPath(const vector<int>& path) const {
    if (path.empty()) return "(no path)";
    string out;
    for (size_t i = 0; i < path.size(); ++i) {
        out += underscores_to_spaces(indexToCity_[path[i]]);
        if (i + 1 < path.size()) out += " -> ";
    }
    return out;
}
