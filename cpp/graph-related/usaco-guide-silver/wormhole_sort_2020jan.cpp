#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>

using namespace std;

vector<int> cows; // n+1
vector<bool> visited; // n+1 initialize as false
vector<vector<pair<int, int>>> adj; // n+1 - row index corresponds id from 1 - n

int group; // global flag for which group the element to assign to
int n;

void dfs(int i, int ans, vector<int>& components) {
    if (!visited[i]) {
        visited[i] = true;
        components[i] = group;
        for (auto x : adj[i]) {
            if (x.second >= ans) {
                dfs(x.first, ans, components);
            }
        }
    }else{
        return;
    }
}

bool valid(vector<int> components) {
    for (int i=1; i<=n; ++i){
        if (components[i] != components[cows[i]]){
            return false;
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("wormsort.in", "r", stdin);
    freopen("wormsort.out", "w", stdout);

    int m;
    cin >> n >> m;
    adj.resize(n+1);

    cows.assign(n+1, 0);
    bool sorted = true;
    for(int i=1; i<=n; ++i){
        cin >> cows[i];
        if (cows[i] != i) sorted = false;
    }

    int low, high;
    for (int i=0; i<m; ++i) {
        int a, b, w;
        cin >> a >> b >> w;
        if(i==0){
            low = w;
            high = w;
        }else{
            low = min(low, w);
            high = max(high, w);
        }
        adj[a].push_back({b, w});
        adj[b].push_back({a, w});
    }

    if (sorted) {
        cout << -1 << endl;
    }else{
        // initialize components, visited for each candidate answer
        vector<int> init_components(n+1);
        for (int i=1; i<=n; i++) {
            init_components[i] = -i;
        }
        vector<int> components(n+1);

        // find connected components
        while (low < high){
            int mid = low+(high-low+1)/2;

            components = init_components;
            visited.assign(n+1, false);
            group = 0;
            for (int i=1; i<=n; ++i){
                if(!visited[i]){
                    dfs(i, mid, components);
                    group++;
                }
            }
            if (valid(components)){
                low = mid;
            }else{
                high = mid - 1;
            }
        }
        cout << low << endl;
    }

    return 0;

}