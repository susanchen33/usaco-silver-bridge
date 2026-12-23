#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("haybales.in", "r", stdin);
    freopen("haybales.out", "w", stdout);

    int n, q;
    cin >> n >> q;

    vector<int> haybales(n);
    for(auto& x : haybales){
        cin >> x;
    }
    sort(haybales.begin(), haybales.end());

    while(q--){
        int a, b;
        cin >> a >> b;
        int stop = upper_bound(haybales.begin(), haybales.end(), b) - haybales.begin();
        int start = lower_bound(haybales.begin(), haybales.end(), a) - haybales.begin();
        cout << stop - start << endl;

    }

    return 0;
}