// sort arrival times -> binary search on candidate waiting time, checker if the candidate is valid or not - if valid, move high=mid; otherwise, move low = mid+1;
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, m, c;

// m * logN
bool check_valid (long long candidate, const vector<long long>& arrivals){
    int start = 0; // index of the start arrival for the bus
    int unassigned_buses = m;
    while (unassigned_buses >= 0){
        if (start == n) { return true; }

        unassigned_buses--;
        int next_start = min((int)(upper_bound(arrivals.begin(), arrivals.end(), arrivals[start]+candidate) - arrivals.begin()), start + c);
        start = next_start;
    }
    return false;

}

int main(){
    freopen("convention.in", "r", stdin);
    freopen("convention.out", "w", stdout);
    
    cin >> n >> m >> c;

    vector<long long> arrivals(n);
    for (auto& r : arrivals){
        cin >> r;
    }

    sort(arrivals.begin(), arrivals.end());
    long long low = 0, high = arrivals[arrivals.size()-1] - arrivals[0];

    // log D * (m * logN)
    while (low < high) {
        long long mid = (low + high) / 2;
        if (check_valid(mid, arrivals)){
            high = mid;
        }else{
            low = mid + 1LL;
        }

    }
    cout << low << endl;
    return 0;
}