#include <algorithm>
#include <iostream>

using i64 = long long;

i64 shortest_interval(i64 a, i64 b) {
    if (a > b) std::swap(a, b);
    const i64 delta = b - a;
    if (delta == 0) return a;

    i64 answer = a * b;
    auto consider = [&](i64 divisor) {
        const i64 k = (a + divisor - 1) / divisor;
        // The smallest shifted pair divisible by divisor starts at k * divisor.
        answer = std::min(answer, k * (k * divisor + delta));
    };
    for (i64 d = 1; d * d <= delta; ++d) {
        if (delta % d == 0) {
            consider(d);
            consider(delta / d);
        }
    }
    return answer;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int test_id, tests;
    if (!(std::cin >> test_id >> tests)) return 0;
    while (tests--) {
        i64 a, b;
        std::cin >> a >> b;
        std::cout << shortest_interval(a, b) << '\n';
    }
}
