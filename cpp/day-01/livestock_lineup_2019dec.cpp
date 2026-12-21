#include <algorithm>
#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

vector<pair<string, string>> constrs;

bool valid(const vector<string>& lineup) {
    for (const auto& constraint : constrs) {
        auto a = find(lineup.begin(), lineup.end(), constraint.first);
        auto b = find(lineup.begin(), lineup.end(), constraint.second);

        auto gap = a - b;
        if (gap != 1 && gap != -1) {
            return false;
        }
    }
    return true;
}

vector<string> results;
void find_lineups(vector<string> cows, vector<string> ans){
    if(!results.empty()) { return; }

    if(ans.size()==8 && valid(ans)){
        results = ans;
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
    // freopen("lineup.in", "r", stdin);
    // freopen("lineup.out", "w", stdout);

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
    for(auto x : results){
        cout << x << endl;
    }

    return 0;
}
