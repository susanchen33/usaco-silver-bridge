#include <iostream>
#include <vector>
#include <algorithm>
#include <deque>

using namespace std;

vector<bool> visited;

// dfs call: discover any unvisited accessible barns
void dfs(int i, const vector<vector<int>>& adj) {
    if (visited[i]) { return; }

    visited[i] = true;
    for (auto& x : adj[i]) {
        dfs(x, adj);
    }
}

int main() {
    freopen("closing.in", "r", stdin);
    freopen("closing.out", "w", stdout);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n+1);

    for (int i=0; i<m; ++i){
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    deque<int> closing;
    for (int i=1; i<=n; ++i){
        int id;
        cin >> id;
        closing.push_back(id);
    }

    int closing_cnt = n;

    while (closing_cnt--){
        int cnt = 0;
        visited.assign(n+1, false);
        for (auto& x : closing){
            if (!visited[x]){
                cnt++;
                dfs(x, adj);
            }
        }
        if (cnt > 1) { 
            cout << "NO" << endl; 
        }else{
            cout << "YES" << endl;
        }

        // update after closing
        int close_id = closing.front();
        
        for (auto& i : closing){
            if (i == close_id) {
                adj[i] = {};
            }else{
                auto it = find(adj[i].begin(), adj[i].end(), close_id);
                if (it != adj[i].end()) {
                    adj[i].erase(it);
                }
                
            }
        }

        closing.pop_front();

    }
    return 0;
}