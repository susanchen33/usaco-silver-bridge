#include <iostream>
#include <vector>
#include <numeric>
#include <tuple>
#include <utility>

using namespace std;

vector<bool> visited;
vector<bool> emitted;
vector<int> order;
void dfs(int start, const vector<vector<pair<int, int>>>& tree){
    vector<pair<int, int>> pending = {{start, -1}};
    while (!pending.empty()){
        auto [u, cow_id] = pending.back();
        pending.pop_back();
        if (visited[u]) { continue; }
        visited[u] = true;

        if (cow_id != -1){
            order.push_back(cow_id);
            emitted[cow_id] = true;
        }

        for (auto [v, next_cow] : tree[u]){
            if (!visited[v]){
                pending.push_back({v, next_cow});
            }
        }
    }
}

struct DSU {
    vector<int> p;
    vector<int> sz;

    DSU(int n) : p(n), sz(n, 1) {
        iota(p.begin(), p.end(), 0);
    }

    int find(int u){
        return p[u] == u ? u : p[u] = find(p[u]);
    }

    bool unite(int u, int v){
        int rootU = find(u);
        int rootV = find(v);
        if (rootU == rootV) {
            return false;
        }
        if (sz[rootU] < sz[rootV]) { swap(rootU, rootV); }
        p[rootV] = rootU;
        sz[rootU] += sz[rootV];
        return true;
    }

};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<tuple<int, int, int>> edges(n);
    for (int i=0; i<n; ++i){
        int c1, c2;
        cin >> c1 >> c2;
        --c1;
        --c2;
        edges[i] = {i, c1, c2};
    }
    
    DSU dsu(m);
    vector<vector<pair<int, int>>> tree(m);
    vector<int> extra;
    for (auto [cow_id, c1, c2] : edges){
        if (dsu.unite(c1, c2)){
            tree[c1].push_back({c2, cow_id});
            tree[c2].push_back({c1, cow_id});
        }else{
            extra.push_back(cow_id);
        }
    }

    // Resolve starters after all unions, since component roots can change.
    vector<int> starter(m, -1);
    for (int cow_id : extra){
        int favorite = get<1>(edges[cow_id]);
        starter[dsu.find(favorite)] = cow_id;
    }

    visited.assign(m, false);
    emitted.assign(n, false);
    order.reserve(n);
    for (int i=0; i<m; ++i){
        if (dsu.find(i) != i) { continue; }
        int start = i;
        if (starter[i] != -1){
            int cow_id = starter[i];
            order.push_back(cow_id);
            emitted[cow_id] = true;
            start = get<1>(edges[cow_id]);
        }
        dfs(start, tree);
    }

    int hungry = n - static_cast<int>(order.size());
    for (int cow_id=0; cow_id<n; ++cow_id){
        if (!emitted[cow_id]){
            order.push_back(cow_id);
        }
    }

    cout << hungry << '\n';
    for (int cow_id : order){
        cout << cow_id + 1 << '\n';
    }
    return 0;
}