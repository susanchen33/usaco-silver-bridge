#include <algorithm>
#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main() {
    freopen("haybales.in", "r", stdin);
    freopen("haybales.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    vector<long long> haybales(N);
    for(int i=0; i<N; i++){
        cin >> haybales[i];
    }
    sort(haybales.begin(), haybales.end());

    while(Q){
        long long A, B;
        cin >> A >> B;
        int start, stop;
        start = lower_bound(haybales.begin(), haybales.end(), A) - haybales.begin();
        stop = upper_bound(haybales.begin(), haybales.end(), B) - haybales.begin();

        if (start == N){
            cout << 0 << endl;
        }else{
            cout << stop - start << endl;
        }
        Q--;

    }

    return 0;
}
