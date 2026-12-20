#include <algorithm>
#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main() {
    const string fileBase = ""; // Set to "div7" for div7.in/div7.out; leave empty for stdin/stdout.
    if (!fileBase.empty()) {
        if (freopen((fileBase + ".in").c_str(), "r", stdin) == nullptr) {
            perror("Cannot open input file");
            return 1;
        }
        if (freopen((fileBase + ".out").c_str(), "w", stdout) == nullptr) {
            perror("Cannot open output file");
            return 1;
        }
    }

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    return 0;
}
