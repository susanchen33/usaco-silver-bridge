#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<bool> visited; // reset for starting with another cow

struct Cow {
    int x;
    int y;
    long long p;
};

int dfs(int i, const vector<vector<int>>& adj){
    if (visited[i]){return 0;}
    visited[i] = true;

    int count = 1;
    for (auto& neighbor : adj[i]){
        count += dfs(neighbor, adj);
    }
    return count;
}

int main(){
    freopen("moocast.in", "r", stdin);
    freopen("moocast.out", "w", stdout);

    int n;
    cin >> n;

    vector<Cow> cows(n);
    for (auto& c : cows){
        cin >> c.x >> c.y >> c.p;
    }

    // construct adj list
    vector<vector<int>> adj(n);
    for (int i=0; i<n; ++i){
        for (int j=i+1; j<n; ++j){
            long long dx = cows[i].x - cows[j].x;
            long long dy = cows[i].y - cows[j].y;
            long long dist = dx * dx + dy * dy;
            if (cows[i].p * cows[i].p >= dist){
                adj[i].push_back(j);
            }
            if (cows[j].p * cows[j].p >= dist){
                adj[j].push_back(i);
            }

        }
    }

    int best = 0;
    for (int i=0; i<n; ++i){
        visited.assign(n, false);
        best = max(best, dfs(i, adj));
    }

    cout << best << endl;
    return 0;


}