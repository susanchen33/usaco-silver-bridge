#include <algorithm>
#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

vector<pair<string, string>> constrs;

bool valid(vector<string> lineups){
    for(int c=0; c<lineups.size(); c++){
        for(auto x : constrs){
            if(lineups[c]==x.first || lineups[c]==x.second){
                string adj_cow = x.first;
                if(lineups[c]==x.first){ adj_cow = x.second; }
                if(((c==0) && (lineups[c+1] != adj_cow)) || ((c==7) && (lineups[c-1] != adj_cow)) || ((c>0 && c<7 && (lineups[c-1] != adj_cow && lineups[c+1] != adj_cow)))){
                    return false;
                }
            }
        }
    }
    return true;
}

vector<vector<string>> results;
void find_lineups(vector<string> cows, vector<string> ans){
    if(ans.size()==8 && valid(ans)){
        results.push_back(ans);
        return;
    }

    for(int i=0; i<cows.size(); i++){
        string cow = cows[i];
        vector<string> next_cows = cows;
        next_cows.erase(next_cows.begin()+i);
        vector<string> next_ans = ans;
        next_ans.push_back(cow);
        find_lineups(next_cows, next_ans);
    }

}

int main() {
    freopen("lineup.in", "r", stdin);
    freopen("lineup.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    constrs.resize(n);
    for (int j=0; j<n; j++){
        string A, B;
        string rm_;
        cin >> A >> rm_ >> rm_ >> rm_ >> rm_ >> B;
        constrs[j] = {A, B};
    }

    vector<string> cows = {"Beatrice", "Belinda", "Bella", "Bessie", "Betsy", "Blue", "Buttercup", "Sue"};
    find_lineups(cows, {});
    for(auto x : results[0]){
        cout << x << endl;
    }

    return 0;
}
