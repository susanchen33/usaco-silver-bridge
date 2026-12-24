// connected components - then count how many pairs 
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

int n, k, r;
vector<bool> visited;
vector<int> dx = {-1, 1, 0, 0};
vector<int> dy = {0, 0, -1, 1};

int dfs(pair<int, int> loc, const vector<pair<int, int>>& cow_pos, const map<pair<int, int>, vector<pair<int, int>>>& roads){
    int idx = (loc.first - 1) * n + loc.second;
    if (visited[idx]){ return 0; }

    visited[idx] = true;
    int count = 0;
    if (find(cow_pos.begin(), cow_pos.end(), loc) != cow_pos.end()){
        count++;
    }

    for (int i=0; i<4; ++i){
        int r_next = loc.first + dx[i];
        int c_next = loc.second + dy[i];
        if(r_next >= 1 && r_next <= n && c_next >= 1 && c_next <= n){
            if (roads.find(loc) == roads.end()){
                count += dfs({r_next, c_next}, cow_pos, roads);               
            }else{
                vector<pair<int, int>> excl = roads.at(loc);
                if (find(excl.begin(), excl.end(), pair<int, int>{r_next, c_next}) == excl.end()){
                    count += dfs({r_next, c_next}, cow_pos, roads);
                }
            }
        }
    }
    return count;
}

int main(){
    freopen("countcross.in", "r", stdin);
    freopen("countcross.out", "w", stdout);

    cin >> n >> k >> r;
    visited.assign(n*n + 1, false);

    // construct roads map<pair<int, int>, vector<pair<int, int>>>& roads
    map<pair<int,int>, vector<pair<int, int>>> roads;
    for (int i=0; i<r; ++i){
        int r1, c1, r2, c2;
        cin >> r1 >> c1 >> r2 >> c2;
        if (roads.find({r1, c1})==roads.end()){
            roads[{r1,c1}] = {{r2, c2}};
        }else{
            roads[{r1,c1}].push_back({r2, c2});
        }
        if (roads.find({r2, c2})==roads.end()){
            roads[{r2,c2}] = {{r1, c1}};
        }else{
            roads[{r2,c2}].push_back({r1, c1});
        }        
    }

    // construct cows
    vector<pair<int, int>> cow_pos(k);
    for(int i=0; i<k; ++i){
        int r, c;
        cin >> r >> c;
        cow_pos[i] = {r, c};
    }

    vector<int> counts;
    for (auto& cow : cow_pos){
        if (!visited[(cow.first-1)*n+cow.second]){
            int cnt = dfs(cow, cow_pos, roads);
            if(cnt > 0){
                counts.push_back(cnt);
            }
        }       
    }

    int ans = 0;
    int nclusters = counts.size();
    for (int i=0; i<nclusters-1; ++i){
        for (int j=i+1; j<nclusters; ++j){
            ans += counts[i] * counts[j];
        }
    }
    cout << ans << endl;
    return 0;
}