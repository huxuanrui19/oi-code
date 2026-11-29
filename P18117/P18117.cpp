#include <iostream>
#include <vector>

using namespace std;

constexpr int MOD = 1000000007;
constexpr int HALF = (MOD + 1) / 2;

int add(int a, int b) {
    int s = a + b;
    return s >= MOD ? s - MOD : s;
}

int sub(int a, int b) {
    return a < b ? a + MOD - b : a - b;
}

int mul(int a, int b) {
    return static_cast<long long>(a) * b % MOD;
}

int modpow(int base, int exponent) {
    int result = 1;
    while (exponent) {
        if (exponent & 1) result = mul(result, base);
        base = mul(base, base);
        exponent >>= 1;
    }
    return result;
}

// One coefficient of the product of two polynomials.
int convolution(const vector<int>& a, const vector<int>& b, int degree) {
    unsigned long long sum = 0;
    for (int i = 0; i <= degree; ++i) {
        sum += static_cast<unsigned long long>(a[i]) * b[degree - i];
        if ((i & 15) == 15) sum %= MOD;
    }
    return sum % MOD;
}

int solve(const vector<int>& initial, int p) {
    int n = static_cast<int>(initial.size()) - 1;
    int inverse = modpow(p, MOD - 2);
    vector<int> power(n + 2, 1), inversePower(n + 2, 1);
    vector<int> endpointSum(n + 2), positionSum(n + 1);
    for (int i = 1; i <= n + 1; ++i) {
        power[i] = mul(power[i - 1], p);
        inversePower[i] = mul(inversePower[i - 1], inverse);
        endpointSum[i] = add(endpointSum[i - 1], add(power[i - 1], inversePower[i - 1]));
        if (i <= n) positionSum[i] = add(positionSum[i - 1], power[i]);
    }

    // Normalize a string's weight to p^(sum(b[i]-i)) so it is translation invariant.
    // A cut is a gap crossed by no span from i to b[i]. Such cuts uniquely
    // split a fully painted string into indecomposable blocks.
    vector<int> full(n + 1), block(n + 1), endpointPrefix(n + 1);
    vector<int> shiftedFull(n + 1), markedBlock(n + 1), markedPrefix(n + 1);
    full[0] = shiftedFull[0] = 1;
    endpointPrefix[0] = endpointSum[1];
    for (int len = 1; len <= n; ++len) {
        if (len == 1) {
            block[len] = 1;
        } else {
            // The first painted position of an indecomposable block must be an
            // endpoint. Count left and right choices, then subtract their overlap.
            int endpoints = sub(mul(endpointSum[len], full[len - 1]),
                                convolution(endpointPrefix, block, len - 1));
            int middle = len - 2;
            int allPairs = mul(full[middle], mul(positionSum[middle], positionSum[middle]));
            int sameBlock = convolution(markedPrefix, full, middle);
            // Distinct middle blocks can be hit in only one of the two orders.
            int both = mul(mul(add(allPairs, sameBlock), HALF), inversePower[len - 1]);
            block[len] = sub(endpoints, both);
        }
        full[len] = convolution(block, full, len);
        endpointPrefix[len] = mul(full[len], endpointSum[len + 1]);
        shiftedFull[len] = mul(full[len], mul(power[len], power[len]));
        markedBlock[len] = mul(block[len], mul(positionSum[len], positionSum[len]));
        markedPrefix[len] = convolution(shiftedFull, markedBlock, len);
    }

    // Use the unique maximal set of painted positions. If u,v,w are three
    // consecutive untouched positions, v is forced untouched precisely when
    // initial[v] <= u or initial[v] >= w. Sentinels are at 0 and n+1.
    vector<int> all(n + 2), leftBlocked(n + 2);
    all[0] = leftBlocked[0] = 1;
    for (int w = 1; w <= n + 1; ++w) {
        int value = w <= n ? initial[w] : 0;
        int total = 0, blocked = 0;
        for (int v = 0; v < w; ++v) {
            int ways = initial[v] >= w ? all[v] : leftBlocked[v];
            int part = mul(ways, full[w - v - 1]);
            total = add(total, part);
            if (v >= value) blocked = add(blocked, part);
        }
        int weight = w == n + 1 ? 1 : mul(power[value], inversePower[w]);
        all[w] = mul(total, weight);
        leftBlocked[w] = mul(blocked, weight);
    }
    return mul(all[n + 1], modpow(p, n * (n + 1) / 2));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int id, tests;
    if (!(cin >> id >> tests)) return 0;
    while (tests--) {
        int n, p;
        cin >> n >> p;
        vector<int> initial(n + 1);
        for (int i = 1; i <= n; ++i) cin >> initial[i];
        cout << solve(initial, p) << '\n';
    }
}
