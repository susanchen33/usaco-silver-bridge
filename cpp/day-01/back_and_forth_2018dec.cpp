#include <algorithm>
#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>
#include <set>

using namespace std;

set<int> results;

void dayn (int i, vector<int> bkt_b1, vector<int> bkt_b2, int milk_b1, bool remove_b1){
    // base case: i == 4
    if (i==4){
        results.insert(milk_b1);
        return;
    }

    if (remove_b1){
        for(int k=0; k<bkt_b1.size(); k++){
            int bkt = bkt_b1[k];
            auto next_b1 = bkt_b1;
            auto next_b2 = bkt_b2;
            next_b1.erase(next_b1.begin() + k);
            next_b2.push_back(bkt);

            dayn(i+1, next_b1, next_b2, milk_b1-bkt, false);
        }

    }else{
        for (int k=0; k<bkt_b2.size(); k++) {
            int bkt = bkt_b2[k];
            auto next_b1 = bkt_b1;
            auto next_b2 = bkt_b2;
            next_b2.erase(next_b2.begin() + k);
            next_b1.push_back(bkt);
            dayn(i+1, next_b1, next_b2, milk_b1+bkt, true);
        }

    }

}

int main() {
    freopen("backforth.in", "r", stdin);
    freopen("backforth.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> bkt_b1, bkt_b2;

    for(int i=0; i<10; i++){
        int bkt;
        cin >> bkt;
        bkt_b1.push_back(bkt);
    }
    for(int i=0; i<10; i++){
        int bkt;
        cin >> bkt;
        bkt_b2.push_back(bkt);
    }
    dayn(0, bkt_b1, bkt_b2, 1000, true);
    cout << results.size() << endl;
    return 0;
}
