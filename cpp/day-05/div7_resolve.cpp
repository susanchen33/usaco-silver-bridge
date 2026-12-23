// prefix sum first and then take mod 7 and log first occurrence of each mod and update the max length of the other endpoint
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    freopen("div7.in", "r", stdin);
    freopen("div7.out", "w", stdout);

    int n;
    cin >> n;

    vector<long long> cows(n+1, 0);
    for(int i=1; i<=n; ++i){
        cin >> cows[i];
    }

    // sort(cows.begin(), cows.end());
    int best = 0;
    vector<int> mod_first(7, -1);
    vector<long long> prefix(n+1, 0);
    mod_first[0] = 0;

    for(int i=1; i<=n; ++i){
        prefix[i] = prefix[i-1] + cows[i];
        int mod = prefix[i] % 7;
        if (mod_first[mod] == -1) {
            mod_first[mod] = i;
        }else{
            best = max(best, i - mod_first[mod]);
        }
    }

    cout << best << endl;
    return 0;

}