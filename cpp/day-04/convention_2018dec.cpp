#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int N, M, C;
vector<long long> arrivals;

bool dfs (int i, int cnt, long long ans) {
    if (i==N) { return true; }
    if (cnt==M) { return false; }

    int next_capacity = upper_bound(arrivals.begin(), arrivals.end(), arrivals[i] + ans) - arrivals.begin() - i;
    int next_i = i + min(C, next_capacity);
    return dfs(next_i, cnt+1, ans);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("convention.in", "r", stdin);
    freopen("convention.out", "w", stdout);

    cin >> N >> M >> C;
    arrivals.resize(N);

    for(auto& x : arrivals){
        cin >> x;
    }

    sort(arrivals.begin(), arrivals.end());

    long long low = 0, high = arrivals[arrivals.size()-1] - arrivals[0];
    while (low < high) {
        long long mid = (low+high)/2;
        if (!dfs(0, 0, mid)) {
            low = mid + 1LL;
        }else{
            high = mid;
        }
    }

    cout << low << endl;
    return 0;

}