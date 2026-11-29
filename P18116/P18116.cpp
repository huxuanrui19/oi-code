#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;
using i64 = long long;

struct Dungeon {
    const int n;
    vector<int> attack, x, next_right, next_left;
    vector<i64> sum;

    explicit Dungeon(int count)
        : n(count), attack(n), x(n), next_right(n), next_left(n), sum(n + 1) {}

    void prepare() {
        for (int i = 0; i < n; ++i) sum[i + 1] = sum[i] + attack[i];

        vector<int> stack;
        stack.reserve(n);
        // The first strictly larger adjusted attack is the next potential blocker.
        for (int i = n - 1; i >= 0; --i) {
            i64 threshold = attack[i] - sum[i];
            while (!stack.empty() && attack[stack.back()] - sum[stack.back()] <= threshold)
                stack.pop_back();
            next_right[i] = stack.empty() ? n : stack.back();
            stack.push_back(i);
        }
        stack.clear();
        for (int i = 0; i < n; ++i) {
            i64 threshold = attack[i] + sum[i + 1];
            while (!stack.empty() && attack[stack.back()] + sum[stack.back() + 1] <= threshold)
                stack.pop_back();
            next_left[i] = stack.empty() ? -1 : stack.back();
            stack.push_back(i);
        }
    }

    i64 challenge(i64 power, i64 pos, i64 time) const {
        int right = lower_bound(x.begin(), x.end(), pos) - x.begin();
        int left = right - 1;
        bool forward = true, last_was_loss = false;
        while (true) {
            int first = forward ? right : left;
            if (first < 0 || first == n) return power;
            i64 distance = abs(pos - x[first]);
            if (distance > time) return power;
            time -= distance;
            pos = x[first];

            if (power < attack[first]) {
                if (last_was_loss) return power;
                last_was_loss = true;
                forward = !forward;
                continue;
            }
            last_was_loss = false;

            // Once first falls, each monster up to (excluding) the link also falls.
            int last = forward ? next_right[first] - 1 : next_left[first] + 1;
            distance = abs(pos - x[last]);
            if (distance > time) {
                if (forward) {
                    int end = upper_bound(x.begin() + first, x.begin() + last + 1,
                                          pos + time) - x.begin();
                    return power + sum[end] - sum[first];
                }
                int begin = lower_bound(x.begin() + last, x.begin() + first + 1,
                                        pos - time) - x.begin();
                return power + sum[first + 1] - sum[begin];
            }
            if (forward) {
                right = last + 1;
                power += sum[right] - sum[first];
            } else {
                left = last - 1;
                power += sum[first + 1] - sum[last];
            }
            time -= distance;
            pos = x[last];
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int group, cases;
    cin >> group >> cases;
    while (cases--) {
        int n, q;
        cin >> n >> q;
        Dungeon dungeon(n);
        for (int& a : dungeon.attack) cin >> a;
        for (int& coordinate : dungeon.x) cin >> coordinate;
        dungeon.prepare();
        for (int j = 0; j < q; ++j) {
            i64 power, pos, time;
            cin >> power >> pos >> time;
            cout << dungeon.challenge(power, pos, time) << (j + 1 == q ? '\n' : ' ');
        }
    }
}
