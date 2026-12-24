#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){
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
    vector<int> prefix(n), suffix(n), bestprefix(n);
    for (int i=0; i<n; ++i){
        int f, e;
        f = lower_bound(diamonds.begin(), diamonds.end(), diamonds[i] - k) - diamonds.begin();
        e = upper_bound(diamonds.begin(), diamonds.end(), diamonds[i] + k) - diamonds.begin();
        suffix[i] = e - i;
        if (f == n){
            prefix[i] = i+1;
        }else{
            prefix[i] = i - f + 1;
        }
        if (i==0){
            bestprefix[i] = prefix[i];
        }else{
            bestprefix[i] = max(bestprefix[i-1], prefix[i]);
        }

    }

    // locate final answer
    int best = 0;
    for (int i=0; i<n-1; ++i){
        best = max(best, bestprefix[i] + suffix[i+1]);
    }

    cout << best << endl;

    return 0;
}