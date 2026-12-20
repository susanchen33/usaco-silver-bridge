#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    int n, buses, capacity;
    std::cin >> n >> buses >> capacity;
    std::vector<long long> times(n);
    for (auto& t : times) std::cin >> t;
    std::sort(times.begin(), times.end());

    auto feasible = [&](long long bound) {
        int used = 1, start = 0;
        for (int i = 1; i < n; ++i) {
            if (i - start >= capacity || times[i] - times[start] > bound) {
                ++used;
                start = i;
            }
        }
        return used <= buses;
    };

    long long low = 0, high = times.back() - times.front();
    while (low < high) {
        long long mid = low + (high - low) / 2;
        if (feasible(mid)) high = mid;
        else low = mid + 1;
    }
    std::cout << low << '\n';
}
