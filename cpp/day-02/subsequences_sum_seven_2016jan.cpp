#include <algorithm>
#include <iostream>
#include <vector>
#include <map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("div7.in", "r", stdin);
    freopen("div7.out", "w", stdout);

    int N;
    cin >> N;

    vector<long long> prefix_sum(N+1);
    map<int, int> first_occurrence;
    first_occurrence[0] = 0;

    int ans = 0;

    for(int i=1; i<=N; i++){
        long long id;
        cin >> id;
        prefix_sum[i] = prefix_sum[i-1] + id;
        int mod = prefix_sum[i] % 7;
        if (first_occurrence.find(mod) == first_occurrence.end()){
            first_occurrence[mod] = i;
        }else{
            ans = max(ans, i - first_occurrence[mod]);
        }
    }

    cout << ans << endl;

    return 0;
}
