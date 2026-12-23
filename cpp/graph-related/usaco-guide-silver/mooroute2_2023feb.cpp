#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<vector<int>> flights; // the flight vectors
vector<int> res; // n+1 - initialize at -1
vector<int> layover; // n+1 - layover vector at 1-n

void dfs(int i, int s){
    if (res[i] != -1 && s >= res[i]){
        return;
    }
    res[i] = s;

    for (auto flight : flights){
        if(flight[0]==i){
            if (flight[1] >= s + layover[i]){
                dfs(flight[2], flight[3]);
            }
        }
    }
    return;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    flights.resize(m);
    for (int i=0; i<m; ++i){
        int c, r, d, s;
        cin >> c >> r >> d >> s;
        flights[i] = {c, r, d, s};
    }
    sort(flights.begin(), flights.end(),
         [](const vector<int>&x, const vector<int>&y) {
            return x[1] > y[1];
         });

    layover.resize(n+1);
    for (int i=1; i<=n; ++i){
        cin >> layover[i];
    }

    res.assign(n+1, -1);
    res[1] = 0;
    for (auto flight : flights){
        if (flight[0]==1){
            dfs(flight[2], flight[3]);
        }
    }

    for (int i=1; i<=n; i++){
        cout << res[i] << endl;
    }

    return 0;

}