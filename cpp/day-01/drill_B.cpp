#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int N, B, C;
vector<int> arrival;
int min_cost = INT_MAX;

void solve(int i, int b, int w){
    // Base case: invalid or completed
    if (i == N) {
        min_cost = min(min_cost, w);
        return;
    }
    if (b == B) {
        return;
    }

    for (int add=1; add<=C; add++) {
        if (i + add <= N) {
            int next_w = max(w, arrival[i+add-1]-arrival[i]);
            solve(i+add, b+1, next_w);
        }
    }

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> B >> C;
    arrival.resize(N);
    for (int i = 0; i < N; i++) {
        cin >> arrival[i];
    }
    solve(0, 0, 0);
    cout << min_cost << "\n";

    return 0;
}
