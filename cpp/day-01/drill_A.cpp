#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>
#include <map>

using namespace std;

// step 1: prefix sum (length of N + 1)
// step 2: hash map to store prefix sums % M; dynamically update the max length

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<long long> prefix_sum(N+1);
    for (int i=1; i<=N; i++) {
        long long x;
        cin >> x;
        prefix_sum[i] = prefix_sum[i-1] + x;
    }

    map<int, int> first_occurence;
    first_occurence[0] = 0;
    int max_length = 0;
    for (int i=1; i<=N; i++) {
        int mod = prefix_sum[i] % M;
        if (first_occurence.find(mod) == first_occurence.end()) {
            first_occurence[mod] = i;
        } else {
            max_length = max(max_length, i - first_occurence[mod]);
        }
    }

    cout << max_length << endl;

    return 0;
}
