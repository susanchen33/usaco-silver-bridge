#include <algorithm>
#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// https://cses.fi/problemset/task/1668 

vector<int> ans;
vector<vector<int>> friends;

bool dfs (int i) {
    for (auto x : friends[i]){
        if (ans[x] == 0){
            ans[x] = 1;
            if (ans[i]==1){
                ans[x] = 2;
            }
            if (!dfs(x)) { return false; }
        }else{
            if(ans[i]==ans[x]){
                return false;
            }

        }
    }
    return true;
 
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    friends.resize(n+1);
    for (int i=0; i<m; i++){
        int f1, f2;
        cin >> f1 >> f2;
        friends[f1].push_back(f2);
        friends[f2].push_back(f1);
    }

    bool res = true;
    ans.assign(n+1, 0);
    
    for (int i=1; i<=n; ++i){
        if (ans[i]==0){
            ans[i] = 1;
            if (!dfs(i)){
                res = false;
                break;
            }
        }
    }

    if (!res){
        cout << "IMPOSSIBLE" << endl;
    }else{
        for (int i=1; i<=n; ++i){
            cout << ans[i] << (i < n ? ' ' : '\n');
        }
    }



    return 0;
}