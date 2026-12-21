#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#include <set>

using namespace std;

int N, M;

bool valid(const vector<int>& pos, const vector<string>& spot, const vector<string>& unspot){
    set<string> spot_pattern;

    for(auto& gene : spot){
        string pattern;
        for(auto x : pos){
            pattern += gene[x];
        }
        spot_pattern.insert(pattern);
    }
    
    for(auto& gene : unspot){
        string u_pattern;
        for(auto x : pos){
            u_pattern += gene[x];
        }
        if(spot_pattern.count(u_pattern) > 0){
            return false;
        }
    }
    return true;

}

int res=0;
void find_set(vector<int> pos, vector<string>& spot, vector<string>& unspot){
    if(pos.size()==3){
        if(valid(pos, spot, unspot)){
            res++;
        }
        return;

    } 

    int start;

    if(pos.empty()){
        start = 0;       
    }else{
        start = pos[pos.size()-1] + 1;
    }

    for(int i=start; i<M; i++){
        auto next_pos = pos;
        next_pos.push_back(i);
        find_set(next_pos, spot, unspot);
    }
}

int main() {
    freopen("cownomics.in", "r", stdin);
    freopen("cownomics.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;

    vector<string> spot, unspot;
    for(int i=0; i<N; i++){
        string one;
        cin >> one;
        spot.push_back(one);
    }
    for(int i=0; i<N; i++){
        string one;
        cin >> one;
        unspot.push_back(one);
    }

    find_set({}, spot, unspot);
    cout << res << endl;

    return 0;
}
