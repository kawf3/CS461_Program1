#pragma once
#include "common.h"

class Graph {
public:
    bool load(const string& coordinatesTsv, const string& adjacenciesTxt, string& err);

    const vector<vector<int>>& adj() const { return adjList_; }
    const vector<pair<double,double>>& coords() const { return coords_; }
    int cityCount() const { return (int)indexToCity_.size(); }

    bool hasCityKey(const string& key) const { return cityToIndex_.count(key); }
    int indexOf(const string& key) const { return cityToIndex_.at(key); }
    const string& keyAt(int idx) const { return indexToCity_[idx]; }

    string prettyPath(const vector<int>& path) const;

private:
    vector<vector<int>> adjList_;
    vector<pair<double,double>> coords_;
    unordered_map<string,int> cityToIndex_; 
    vector<string> indexToCity_;            

    bool parseCoordinatesTSV(const string& path, string& err);
    bool parseAdjacencies(const string& path, string& err);
    void addEdge(int u, int v);
};
