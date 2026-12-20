#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> x(n), y(n), radius(n);
    for (int i = 0; i < n; ++i) std::cin >> x[i] >> y[i] >> radius[i];
    std::vector<std::vector<int>> edges(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            long long dx = x[i] - x[j], dy = y[i] - y[j];
            if (dx * dx + dy * dy <= radius[i] * radius[i]) {
                edges[i].push_back(j);
            }
        }
    }
    int answer = 0;
    for (int source = 0; source < n; ++source) {
        std::vector<bool> seen(n, false);
        std::vector<int> stack{source};
        seen[source] = true;
        int count = 0;
        while (!stack.empty()) {
            int node = stack.back();
            stack.pop_back();
            ++count;
            for (int next : edges[node]) {
                if (!seen[next]) {
                    seen[next] = true;
                    stack.push_back(next);
                }
            }
        }
        answer = std::max(answer, count);
    }
    std::cout << answer << '\n';
}
