#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int cnt;
vector<vector<int>> adj;
vector<bool> visited;

void dfs(int i){
    if (!visited[i]){
        cnt++;
        visited[i] = true;
        for (auto x : adj[i]) {
            dfs(x);
        }
    }else{
        return;
    }

}

int main() {
    freopen("moocast.in", "r", stdin);
    freopen("moocast.out", "w", stdout);

    int n;
    cin >> n;

    vector<vector<int>> cows(n);
    for (int i=0; i<n; ++i) {
        int x, y, p;
        cin >> x >> y >> p;
        cows[i].push_back(x);
        cows[i].push_back(y);
        cows[i].push_back(p);
    }
    adj.resize(n);

    // create adj list
    for (int i=0; i<n; ++i) {
        for (int j=i+1; j<n; ++j) {
            long long dist2 = (cows[i][0] - cows[j][0])*(cows[i][0] - cows[j][0]) + (cows[i][1] - cows[j][1])*(cows[i][1] - cows[j][1]);
            if (1LL * cows[i][2] * cows[i][2] >= dist2){
                adj[i].push_back(j);
            }
            if (1LL * cows[j][2] * cows[j][2] >= dist2){
                adj[j].push_back(i);
            }
        }
    }

    int best = 0;
    for (int i=0; i<n; ++i){
        visited.assign(n, false);
        cnt = 0;
        dfs(i);
        best = max(best, cnt);
    }

    cout << best << endl;
    return 0;
}