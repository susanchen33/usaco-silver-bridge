#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int N, B, C;
vector<int> arrival;

bool solve(int W){
    int i = 0;
    int b = 0;
    
    while (b < B && i < N) {
        int add = 0;
        while (add < C && i+add < N && arrival[i+add]-arrival[i] <= W) {
            add++;
        }
        i += add;
        b++;
    }

    return i == N;


}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> B >> C;
    arrival.resize(N);
    for (int i = 0; i < N; i++) {
        cin >> arrival[i];
    }

    sort(arrival.begin(), arrival.end());

    // use binary search to locate the answer for the minimum W
    int low = 0, high = arrival[N-1] - arrival[0];
    while (low < high) {
        int mid = (low + high) / 2;
        if (solve(mid)) {
            high = mid; 
        }else {
            low = mid + 1;
        }
    }
    
    cout << low << "\n";

    return 0;
}
