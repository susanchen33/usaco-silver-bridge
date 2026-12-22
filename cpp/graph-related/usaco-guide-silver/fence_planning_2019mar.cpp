#include <iostream>
#include <vector>
#include <limits>

using namespace std;

int xmin, xmax, ymin, ymax;
vector<bool> visited;
vector<vector<int>> cows;
vector<vector<int>> adj;

void dfs (int i) {
    if (!visited[i]) {
        // update xmin, xmax, ymin, ymax
        xmin = min(xmin, cows[i][0]);
        xmax = max(xmax, cows[i][0]);

        ymin = min(ymin, cows[i][1]);
        ymax = max(ymax, cows[i][1]);

        visited[i] = true;
        for (auto x : adj[i]){
            dfs(x);
        }
    }else{
        return;
    }
}

int main() {
    freopen("fenceplan.in", "r", stdin);
    freopen("fenceplan.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    cows.resize(n+1);
    visited.assign(n+1, false);
    adj.resize(n+1);

    for (int i=1; i<=n; ++i) {
        int x, y;
        cin >> x >> y;
        cows[i] = {x, y};
    }

    for (int i=0; i<m; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int best = numeric_limits<int>::max();
    for (int i=1; i<=n; ++i) {
        if (!visited[i]) {
            xmin = cows[i][0];
            xmax = cows[i][0];
            ymin = cows[i][1];
            ymax = cows[i][1];
            dfs(i);
            best = min(best, (xmax - xmin + ymax - ymin) * 2);
        }
    }

    cout << best << endl;

    return 0;
}