#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<int> res;

// iterate through cow 1 to n: for cow i - pick the top preferred till its current assigned - for each one check if it can create a cycle back to i, if yes, then we are done;
// wishlists (original one - n+1, n+1); ranks - ranks[i][gift] = pos for cow i, the gift is at pos in its wishlist

// cow i wants to get j gift - true if a cycle, false otherwise
bool dfs(int j, const int& i, const vector<vector<int>>& adj, vector<bool>& visited) {
    if (j==i) {
        return true;
    }
    if (visited[j]) {return false;}

    visited[j] = true;

    for (auto& exchange : adj[j]){
        if(dfs(exchange, i, adj, visited)){
            return true;
        }
    }

    return false;

}

// res(n+1, 0-n); adj(n+1, ) - cow i - the gifts that rank higher than gift i; ranks(n+1,) - ranks[i][gift] = pos - cow i and gift's pos in the wishlist
int main(){
    int n;
    cin >> n;
    res.assign(n+1, 0);
    for (int i=1; i<=n; i++){
        res[i] = i;
    }

    vector<vector<int>> adj(n+1);
    vector<vector<int>> wishlists(n+1, vector<int>(n+1));
    vector<vector<int>> ranks(n+1, vector<int>(n+1));
    vector<bool> visited(n+1, false);
    
    for (int i=1; i<=n; ++i){
        for (int j=1; j<=n; ++j){
            cin >> wishlists[i][j];
            ranks[i][wishlists[i][j]] = j;
        }
    }

    // create adj
    for (int i=1; i<=n; ++i){
        int pos_i = ranks[i][i];
        for (int j=1; j<pos_i; ++j){
            adj[i].push_back(wishlists[i][j]);
        }
    }

    // iterate through cows to get the most preferred gift
    for (int cow=1; cow<=n; ++cow){
        fill(visited.begin(), visited.end(), false);
        int pos = ranks[cow][cow];
        int j = 1;
        while (j < pos){
            
            if (dfs(wishlists[cow][j], cow, adj, visited)){
                res[cow] = wishlists[cow][j];
                break;
            }
            j++;
        }
    }

    for (int i=1; i<=n; ++i){
        cout << res[i] << endl;
    }

    return 0;

}