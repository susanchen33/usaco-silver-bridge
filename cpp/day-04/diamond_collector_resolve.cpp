#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("diamond.in", "r", stdin);
    freopen("diamond.out", "w", stdout);

    int n;
    long long k;
    cin >> n >> k;

    vector<long long> diamonds(n);
    for (auto& x : diamonds){
        cin >> x;
    }

    sort(diamonds.begin(), diamonds.end());
    vector<int> f(n), l(n);
    vector<int> bestf(n);
    for (int i=0; i<n; ++i){
        if (i==0) { 
            f[i] = 1; 
            bestf[i] = 1;
        }else {
            f[i] = i - (lower_bound(diamonds.begin(), diamonds.end(), diamonds[i]-k) - diamonds.begin()) + 1;
            bestf[i] = max(bestf[i-1], f[i]);
        }
        if (i==n-1) {
            l[i] = 1;
        }else{
            l[i] = (upper_bound(diamonds.begin(), diamonds.end(), diamonds[i]+k) - diamonds.begin()) - i;
        }
    }

    // linear scan final answer: for each position i - bestf[i] + l[i+1] where i from 0 to n-2
    int max_diamonds = 0;
    for (int i=0; i<n-1; ++i){
        max_diamonds = max(max_diamonds, bestf[i] + l[i+1]);
    }

    cout << max_diamonds << endl;


}