#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<bool> gift_assigned; // n+1 for gifts id from 1 to n
vector<vector<int>> cows_preference; // n+1 for cow id's preference
vector<vector<int>> ranks; // n+1 for cow id's
int n;

// assign a gift to ith cow
vector<int> res;
void assign(int i, vector<int>& assignments){
    
    if (i==n+1){
        for (int cow = 1; cow <= n; ++cow){
            int gift = assignments[cow];
            if (ranks[cow][gift] < ranks[cow][res[cow]]){
                res[cow] = gift;
            }
        }
        return;
    }

    vector<int> preference = cows_preference[i];
    int idx = ranks[i][i];
    vector<int> preferred(preference.begin()+1, preference.begin() + idx + 1);

    for (auto g : preferred){
        if (!gift_assigned[g]){
            gift_assigned[g] = true;
            assignments[i] = g;
            assign(i+1, assignments);
            gift_assigned[g] = false;
            assignments[i] = 0;
        }
    }

}

int main(){
    
    cin >> n;
    cows_preference.assign(n+1, vector<int>(n+1));
    ranks.assign(n+1, vector<int>(n+1));
    vector<int> assignments(n+1, 0);
    gift_assigned.resize(n+1, false);
    res.resize(n+1);
    for (int cow=1; cow<=n; cow++){
        res[cow] = cow;
    }
    
    for (int i=1; i<=n; ++i){
        for (int j=1; j<=n; ++j){
            cin >> cows_preference[i][j];
            ranks[i][cows_preference[i][j]] = j;
        }
    }

    assign(1, assignments);
    for(int i=1; i<=n; ++i){
        cout << res[i] << endl;
    }
    
    return 0;

    
}