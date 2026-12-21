#include <algorithm>
#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main() {
    // freopen("diamond.in", "r", stdin);
    // freopen("diamond.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;

    vector<long long> diamonds(n);

    for (int i=0; i<n; ++i){
        cin >> diamonds[i];
    }

    sort(diamonds.begin(), diamonds.end());

    // locate f(i) - the longest seq from i back; l(j) - the longest seq from j forward
    vector<int> f(n), l(n);
    for (int i=0; i<n; ++i){
        long long item = diamonds[i];
        f[i] = i - (lower_bound(diamonds.begin(), diamonds.end(), item - k)-diamonds.begin()) + 1;
        l[i] = (upper_bound(diamonds.begin(), diamonds.end(), item + k) - diamonds.begin()) - i;
    }

    int best = 0;
    for (int i=0; i<n-1; ++i){
        for (int j=i+1; j<n; ++j){
            best = max(best, f[i] + l[j]);
        }
    }

    cout << best << endl;

    return 0;
}