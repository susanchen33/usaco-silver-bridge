#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> first(m, -1);
    first[0] = 0;
    int remainder = 0, answer = 0;
    for (int i = 1; i <= n; ++i) {
        long long value;
        std::cin >> value;
        remainder = static_cast<int>((remainder + value) % m);
        if (first[remainder] == -1) {
            first[remainder] = i;
        } else {
            answer = std::max(answer, i - first[remainder]);
        }
    }
    std::cout << answer << '\n';
}
