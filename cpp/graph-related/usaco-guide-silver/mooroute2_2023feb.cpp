#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

struct Flight {
    int departure;
    int dest;
    int arrival;
};

vector<int> res; // n+1 - initialize at -1
vector<int> layover; // n+1 - layover vector at 1-n

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<Flight>> outgoing(n+1);
    for (int i=0; i<m; ++i){
        int c, r, d, s;
        cin >> c >> r >> d >> s;
        outgoing[c].push_back({r, d, s});
    }

    for (auto& list : outgoing){
        sort(list.begin(), list.end(),
             [](const Flight& x, const Flight&y) {
                return x.departure < y.departure;
             }
        );
    }

    layover.resize(n+1);
    for (int i=1; i<=n; ++i){
        cin >> layover[i];
    }

    res.assign(n+1, -1);
    res[1] = 0;

    queue<int> todo;
    todo.push(1);

    while (!todo.empty()) {
        int u = todo.front();
        todo.pop();

        int readyTime = (u==1 ? 0 : res[u] + layover[u]);
        auto& list = outgoing[u];
        while (!list.empty() && list.back().departure >= readyTime) {
            Flight flight = list.back();
            list.pop_back();

            int v = flight.dest;
            if (res[v] == -1 || flight.arrival < res[v]){
                res[v] = flight.arrival;
                todo.push(v);
            }
        }
    }


    for (int i=1; i<=n; i++){
        cout << res[i] << endl;
    }

    return 0;

}