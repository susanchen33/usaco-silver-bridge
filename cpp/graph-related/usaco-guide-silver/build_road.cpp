#include <algorithm>
#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// form one element from each connected cluster - counts = number of clusters - 1, just form c1-element - c2-element, c2-element - c3-element...
vector<bool> visited;
vector<vector<int>> adj;
void dfs(int u){
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v);
        }
    }
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    visited.assign(n+1, false);
    adj.resize(n+1);

    for(int i=0; i<m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> reprs;
    for (int i=1; i<=n; i++) {
        if (!visited[i]) {
            reprs.push_back(i);
            dfs(i);
        }
    }

    cout << reprs.size() - 1 << endl;
    // reprs.size() returns unsighed int, if i is int type then i<reprs.size() will throw compiling warning that comparing two different types
    for (size_t i=1; i<reprs.size(); ++i){
        cout << reprs[i-1] << ' ' << reprs[i] << endl;
    }

    return 0;
}
