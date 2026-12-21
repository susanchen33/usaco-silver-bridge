#include <algorithm>
#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main() {
    freopen("diamond.in", "r", stdin);
    freopen("diamond.out", "w", stdout);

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
    vector<int> f(n), l(n), bestprefix(n, 0);
    for (int i=0; i<n; ++i){
        long long item = diamonds[i];
        f[i] = i - (lower_bound(diamonds.begin(), diamonds.end(), item - k)-diamonds.begin()) + 1;
        if (i==0) { bestprefix[i] = f[i]; } else { bestprefix[i] = max(bestprefix[i-1], f[i]); }
        l[i] = (upper_bound(diamonds.begin(), diamonds.end(), item + k) - diamonds.begin()) - i;
    }

    int best = 0;
    for (int j=1; j<n; ++j){
        best = max(best, l[j] + bestprefix[j-1]);
    }

    cout << best << endl;

    return 0;
}