#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <iterator>

using namespace std;

int n;

vector<bool> visited;
void dfs(int i, int x, const vector<vector<int>>& dist){
    if (visited[i]) {
        return;
    }

    if (!visited[i]){
        visited[i] = true;
        for (int j=0; j<n; ++j){
            if (dist[i][j] <= x){
                dfs(j, x, dist);
            }
        }
    }
}

int main() {
    freopen("moocast.in", "r", stdin);
    freopen("moocast.out", "w", stdout);
    
    cin >> n;

    vector<pair<int, int>> coords(n);
    for (int i=0; i<n; ++i){
        int x, y;
        cin >> x >> y;
        coords[i] = {x, y};

    }

    vector<vector<int>> dist(n, vector<int>(n, 0));
    set<int> flat_dist;
    for (int i=0; i<n-1; ++i){
        for (int j=i+1; j<n; ++j){
            dist[i][j] = (coords[i].first - coords[j].first)*(coords[i].first - coords[j].first) + (coords[i].second - coords[j].second)*(coords[i].second - coords[j].second);
            dist[j][i] = dist[i][j];
            flat_dist.insert(dist[i][j]);

        }

    }

    int low = 0, high = flat_dist.size() - 1;
    while (low < high){
        int mid = (low + high) / 2;
        auto it = next(flat_dist.begin(), mid);
        int cnt = 0;
        visited.assign(n, false);
        for (int cow=0; cow<n; ++cow){
            if (!visited[cow]){
                cnt++;
                if (cnt > 1) {
                    break;
                }
                dfs(cow, *it, dist);
            }

        }
        if (cnt > 1) {
            low = mid + 1;
        }else{
            high = mid;
        }
        
    }

    auto it = next(flat_dist.begin(), low);

    cout << *it << endl;

    return 0;

}