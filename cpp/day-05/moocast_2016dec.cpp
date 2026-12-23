#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<vector<int>> adj;

struct Cow {
    long long x;
    long long y;
    long long p;
};

// locate # of cows that can be newly reached from cow i
int locate_reached(int i, vector<bool>& visited){
    if (visited[i]){ return 0; }

    visited[i] = true;
    int count = 1;
    for (auto& neighbor : adj[i]){
        count += locate_reached(neighbor, visited);
    }
    return count;
}

int main() {
    freopen("moocast.in", "r", stdin);
    freopen("moocast.out", "w", stdout);

    int n;
    cin >> n;

    vector<Cow> cows(n);
    for(auto& c : cows){
        cin >> c.x >> c.y >> c.p;
    }

    adj.resize(n);

    // construct adj list
    for (int i=0; i<n-1; ++i){
        for (int j=i+1; j<n; ++j){
            long long dist2 = (cows[i].x - cows[j].x)*(cows[i].x - cows[j].x) + (cows[i].y - cows[j].y)*(cows[i].y - cows[j].y);
            if (cows[i].p * cows[i].p >= dist2){
                adj[i].push_back(j);
            }
            if (cows[j].p * cows[j].p >= dist2){
                adj[j].push_back(i);
            }

        }
    }

    int best = 0;
    for (int i=0; i<n; ++i){;
        vector<bool> visited(n, false);
        int curr = locate_reached(i, visited);
        best = max(best, curr);
    }

    cout << best << endl;


}
