#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<bool> visited;
int n;
vector<long long> one;

void find_connected(int i, const vector<vector<long long>>& adj){
    if (visited[i]) { return; }

    visited[i] = true;
    one.push_back(i);
    for (auto& neighbor : adj[i]){
        find_connected(neighbor, adj);
    }
}

// comp1 is sorted
long long best_cost(const vector<long long>& comp1, const vector<long long>& comp2){
    long long cost = 1LL * (n-1) * (n-1);
    for (int i=0; i < comp2.size(); ++i){
        int idx = lower_bound(comp1.begin(), comp1.end(), comp2[i]) - comp1.begin();
        if(idx != comp1.size()){
            cost = min(cost, (comp1[idx] - comp2[i]) * (comp1[idx] - comp2[i]));
            if (idx != 0){
                cost = min(cost, (comp1[idx-1] - comp2[i]) * (comp1[idx-1] - comp2[i]));
            }
        }else{
            cost = min(cost, (comp1[idx-1] - comp2[i])*(comp1[idx-1] - comp2[i]));
        }

    }
    return cost;
}

int main(){
    int T;
    cin >> T;

    while (T--){
        int m;
        cin >> n >> m;

        vector<vector<long long>> adj(n+1);
        for (int i=0; i<m; ++i){
            long long a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        visited.assign(n+1, false);

        // locate connected groups
        vector<long long> comp_one, comp_n;
        vector<vector<long long>> comp_others;

        for (int i=1; i<=n; ++i){
            if (!visited[i]){
                one = {};
                find_connected(i, adj);
                if (find(one.begin(), one.end(), 1) != one.end()){
                    comp_one = one;
                }else if (find(one.begin(), one.end(), n) != one.end()){
                    comp_n = one;
                }else{
                    comp_others.push_back(one);
                }
            }
        }

        if (find(comp_one.begin(), comp_one.end(), n) != comp_one.end()){
            cout << 0 << endl;
            continue;
        }

        sort(comp_one.begin(), comp_one.end());
        sort(comp_n.begin(), comp_n.end());

        long long min_cost = best_cost(comp_one, comp_n);
        for (int i=0; i<comp_others.size(); ++i){          
            min_cost = min(min_cost, best_cost(comp_one, comp_others[i]) + best_cost(comp_n, comp_others[i]));
        }

        cout << min_cost << endl;     
    }

    return 0;


}