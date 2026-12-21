#include <algorithm>
#include <cstdio>
#include <iostream>
#include <vector>
#include <set>
#include <map>

using namespace std;

set<int> results;

void dayn (int i, map<int, int> bkt_b1, map<int, int> bkt_b2, int milk_b1, bool remove_b1){
    // base case: i == 4
    if (i==4){
        results.insert(milk_b1);
        return;
    }

    if (remove_b1){
        for(auto x : bkt_b1){
            int bkt = x.first;
            auto next_b1 = bkt_b1;
            auto next_b2 = bkt_b2;
            next_b1[bkt]--;
            if(next_b1[bkt]==0){
                next_b1.erase(bkt);
            }
            if(next_b2.find(bkt)==next_b2.end()){
                next_b2[bkt]=1;
            }else{
                next_b2[bkt]++;
            }

            dayn(i+1, next_b1, next_b2, milk_b1-bkt, false);
        }

    }else{
        for (auto x : bkt_b2) {
            int bkt = x.first;
            auto next_b1 = bkt_b1;
            auto next_b2 = bkt_b2;
            next_b2[bkt]--;
            if(next_b2[bkt]==0){
                next_b2.erase(bkt);
            }
            if(next_b1.find(bkt)==next_b1.end()){
                next_b1[bkt]=1;
            }else{
                next_b1[bkt]++;
            }
            dayn(i+1, next_b1, next_b2, milk_b1+bkt, true);
        }

    }

}

int main() {
    freopen("backforth.in", "r", stdin);
    freopen("backforth.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    map<int, int> bkt_b1, bkt_b2;

    for(int i=0; i<10; i++){
        int bkt;
        cin >> bkt;
        if(bkt_b1.find(bkt)==bkt_b1.end()){
            bkt_b1[bkt] = 1;
        }else{
            bkt_b1[bkt]++;
        }
    }
    for(int i=0; i<10; i++){
        int bkt;
        cin >> bkt;
        if(bkt_b2.find(bkt)==bkt_b2.end()){
            bkt_b2[bkt] = 1;
        }else{
            bkt_b2[bkt]++;
        }
    }
    dayn(0, bkt_b1, bkt_b2, 1000, true);
    cout << results.size() << endl;
    return 0;
}
