#include <algorithm>
#include <array>
#include <cstdio>
#include <map>
#include <memory>
#include <utility>
#include <vector>

namespace detonation {

using std::max;
using std::min;
const int limit = 1000000001;

// At a boundary vertex the outside branch contributes x. The profile is the
// minimum peak over choices of the last bomb, including x itself in the peak.
// It is continuous, piecewise linear, with slopes zero and one.
struct Line {
    int y, slope;
};
class Profile {
    using Map = std::map<long long, Line>;
    using Iter = Map::iterator;
    Map knots;
    long long offset = 0;

    int at(Iter it, long long key) {
        return int(it->second.y + (key - it->first) * it->second.slope);
    }
    Iter segment(long long key) { return std::prev(knots.upper_bound(key)); }

    // Remove a redundant breakpoint if both adjacent segments are the same line.
    void simplify(Iter it) {
        if (it == knots.begin() || it == knots.end()) return;
        auto prev = std::prev(it);
        if (prev->second.slope == it->second.slope && at(prev, it->first) == it->second.y)
            knots.erase(it);
    }

    void replace(long long left, long long right, Line line) {
        if (left >= right) return;
        auto end = knots.lower_bound(right);
        if (right < limit - offset && (end == knots.end() || end->first != right)) {
            auto prev = std::prev(end);
            end = knots.emplace_hint(end, right, Line{at(prev, right), prev->second.slope});
        }
        auto first = knots.lower_bound(left);
        knots.erase(first, end);
        simplify(knots.emplace_hint(end, left, line));
        simplify(end);
    }

public:
    Profile() { knots.emplace(0, Line{0, 1}); }
    size_t size() const { return knots.size(); }
    int value(int x) {
        long long key = x - offset;
        return at(segment(key), key);
    }

    // Compose with x -> min(cap, max(x+k, k+s)). The map's offset
    // makes shifting every breakpoint a constant-time operation.
    void compose(long long k, int s, int cap) {
        if (k + s >= cap) {
            int v = value(cap);
            knots.clear();
            offset = 0;
            knots.emplace(0, Line{v, 0});
            return;
        }
        int low = int(k + s);
        int vl = value(low), vr = value(cap);
        long long first = low - offset, last = cap - offset;
        auto it = segment(first);
        int slope = it->second.slope;
        knots.erase(knots.begin(), knots.upper_bound(first));
        knots.emplace_hint(knots.begin(), first, Line{vl, slope});
        knots.erase(knots.lower_bound(last), knots.end());
        simplify(knots.emplace_hint(knots.end(), last, Line{vr, 0}));
        offset -= k;
        if (s) {
            knots.emplace_hint(knots.begin(), -offset, Line{vl, 0});
            simplify(std::next(knots.begin()));
        }
    }

    // Take min or max with a line on [l,r). Monotonicity and the unit
    // Lipschitz bound mean the replaced part is a single prefix or suffix.
    void envelope(int l, int r, int y, int slope, bool takeMin) {
        long long L = l-offset, R = r-offset;
        auto left = segment(L);
        auto right = segment(R-1);
        auto difference = [&](Iter it, long long x) -> int {
            int d = at(it, x) - int(y + (x-L)*slope);
            return takeMin ? d : -d; // positive where the line wins
        };
        int dl = difference(left, L), dr = difference(right, R);
        if (dl <= 0 && dr <= 0) return;
        long long a = L, b = R;
        if (dl < 0) {
            // The new line wins the suffix. Every scanned knot disappears.
            for (auto it = right;; --it) {
                long long x = max(L, it->first);
                int d = difference(it, x);
                if (d <= 0) { a = x - d; break; }
            }
        } else if (dr < 0) {
            for (auto it = left;; ++it) {
                auto next = std::next(it);
                long long x = next == knots.end() ? R : min(R, next->first);
                int d = difference(it, x);
                if (d <= 0) { b = x + d; break; }
            }
        }
        replace(a, b, Line{int(y + (a-L)*slope), slope});
    }
    void accountForOutside(int sidePeak) {
        envelope(0, limit, sidePeak, 0, false);
        envelope(0, limit, 0, 1, false);
    }
    void minimizeWith(const Profile& other) {
        for (auto it = other.knots.begin(); it != other.knots.end(); ++it) {
            auto next = std::next(it);
            int l = int(it->first + other.offset);
            int r = next == other.knots.end() ? limit : int(next->first + other.offset);
            envelope(l, r, it->second.y, it->second.slope, true);
        }
    }
};

struct SideResult {
    std::vector<int> optimum, parent;
};

template <size_t N>
void record(std::array<std::pair<int,int>, N>& top, int val, int id) {
    std::pair<int,int> item(val, id);
    for (auto& slot : top)
        if (slot < item) std::swap(slot, item);
}

// A fixed root for detonation means children explode before their parent.
// For a free root, it is either u itself or in one child subtree.
SideResult compute(const std::vector<std::vector<int>>& adj,
                   const std::vector<int>& base, const std::vector<int>& cap, int root) {
    int n = int(adj.size());
    std::vector<int> parent(n, -1), order{root}, power(n), peak(n), optimum(n);
    for (size_t i = 0; i < order.size(); ++i) {
        int u = order[i];
        for (int v : adj[u]) if (v != parent[u]) {
            parent[v] = u;
            order.push_back(v);
        }
    }
    std::vector<std::unique_ptr<Profile>> profiles(n);
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        int u = *it;
        std::array<std::pair<int,int>, 3> powers;
        std::array<std::pair<int,int>, 2> peaks;
        powers.fill({0,-1});
        peaks.fill({0,-1});
        for (int v : adj[u]) if (v != parent[u]) {
            record(powers, power[v], v);
            record(peaks, peak[v], v);
        }
        auto best = std::make_unique<Profile>();
        long long k = (long long)base[u] + powers[0].first;
        power[u] = int(std::min<long long>(cap[u], k + powers[1].first));
        peak[u] = max(power[u], peaks[0].first);
        best->compose(k, powers[1].first, cap[u]);
        best->accountForOutside(peaks[0].first);

        for (int v : adj[u]) if (v != parent[u]) {
            auto option = std::move(profiles[v]);
            // Excluding any other child cannot lower u's power or the
            // largest peak in its remaining children, so rooting at u wins.
            if (v != powers[0].second && v != powers[1].second && v != peaks[0].second)
                continue;
            int hi = powers[powers[0].second == v ? 1 : 0].first;
            int lo = powers[powers[0].second == v || powers[1].second == v ? 2 : 1].first;
            option->compose((long long)base[u]+hi, lo, cap[u]);
            option->accountForOutside(peaks[peaks[0].second == v ? 1 : 0].first);
            if (best->size() < option->size()) best.swap(option);
            best->minimizeWith(*option);
        }
        optimum[u] = best->value(0);
        profiles[u] = std::move(best);
    }
    return {std::move(optimum), std::move(parent)};
}

// The tougher of two sibling branches lies entirely on the opposite side
// of every edge in the easier branch. Only a single descending path needs
// a second pass to find the smaller optimum on its two sides.
std::vector<int> edgeWeights(const std::vector<std::vector<int>>& adj,
                             const std::vector<int>& base, const std::vector<int>& cap,
                             const std::vector<std::pair<int,int>>& edges) {
    auto first = compute(adj, base, cap, 0);
    int leaf = 0;
    for (;;) {
        int next = -1;
        for (int v : adj[leaf]) if (v != first.parent[leaf])
            if (next == -1 || first.optimum[v] > first.optimum[next]) next = v;
        if (next == -1) break;
        leaf = next;
    }
    auto second = compute(adj, base, cap, leaf);
    std::vector<int> weights;
    weights.reserve(edges.size());
    for (auto e : edges) {
        int u=e.first, v=e.second;
        int x = first.optimum[first.parent[u] == v ? u : v];
        int y = second.optimum[second.parent[u] == v ? u : v];
        weights.push_back(min(x,y));
    }
    return weights;
}

} // namespace detonation
struct WeightedEdge { int u, v, weight; };

namespace bomb_walk {

struct Diameter { int a = -1, b = -1; };

class GrowingTree {
    int n, base = 1;
    std::vector<int> entry, end, depth, lg;
    std::vector<std::vector<int>> ancestors, rmq;
    std::vector<Diameter> segments;
    std::vector<int> max_depth;

    int lca(int u, int v) const {
        if (u == v) return u;
        int x = entry[u], y = entry[v];
        if (x > y) std::swap(x, y);
        int k = lg[y - x];
        int a = rmq[k][x + 1], b = rmq[k][y - (1 << k) + 1];
        return depth[a] < depth[b] ? a : b;
    }
    int dist(int u, int v) const {
        return depth[u] + depth[v] - 2 * depth[lca(u, v)];
    }
    int lift(int u, int steps) const {
        while (steps) {
            int bit = __builtin_ctz(static_cast<unsigned>(steps));
            u = ancestors[bit][u];
            steps &= steps - 1;
        }
        return u;
    }
    void extend(Diameter& d, int v) const {
        if (d.a < 0) { d.a = d.b = v; return; }
        int ab = dist(d.a, d.b), av = dist(d.a, v), bv = dist(d.b, v);
        if (av > ab && av >= bv) d.b = v;
        else if (bv > ab) d.a = v;
    }
    bool reaches(int node, int origin, int h) const {
        const auto& d = segments[node];
        return d.a >= 0 && (dist(origin, d.a) >= h || dist(origin, d.b) >= h);
    }
    bool outside_reaches(int excluded, int origin, int h) const {
        int left = base + entry[excluded], right = base + end[excluded];
        // Test the prefix and suffix complementary to this subtree.
        for (int p = left; p > 1; p >>= 1)
            if ((p & 1) && reaches(p - 1, origin, h)) return true;
        for (int a = right, b = 2 * base; a < b; a >>= 1, b >>= 1) {
            if (a & 1) { if (reaches(a, origin, h)) return true; ++a; }
            if (b & 1) { --b; if (reaches(b, origin, h)) return true; }
        }
        return false;
    }
    bool subtree_reaches(int u, int h) const {
        int threshold = depth[u] + h;
        for (int a = entry[u] + base, b = end[u] + base; a < b; a >>= 1, b >>= 1) {
            if ((a & 1) && max_depth[a++] >= threshold) return true;
            if ((b & 1) && max_depth[--b] >= threshold) return true;
        }
        return false;
    }

public:
    GrowingTree(const std::vector<std::vector<int>>& graph, int root)
        : n(static_cast<int>(graph.size())), entry(n), end(n), depth(n), lg(n + 1) {
        for (int i = 2; i <= n; ++i) lg[i] = lg[i / 2] + 1;
        ancestors.assign(lg[n] + 1, std::vector<int>(n));
        rmq = ancestors;
        std::vector<int> stack{root}, order;
        ancestors[0][root] = root;
        while (!stack.empty()) {
            int u = stack.back(); stack.pop_back();
            entry[u] = static_cast<int>(order.size());
            order.push_back(u);
            rmq[0][entry[u]] = ancestors[0][u];
            for (int v : graph[u]) if (v != ancestors[0][u]) {
                ancestors[0][v] = u;
                depth[v] = depth[u] + 1;
                stack.push_back(v);
            }
        }
        for (int i = n - 1; i >= 0; --i) {
            int u = order[i];
            end[u] = std::max(end[u], i + 1);
            int p = ancestors[0][u];
            end[p] = std::max(end[p], end[u]);
        }
        for (int k = 1; k <= lg[n]; ++k) {
            for (int u = 0; u < n; ++u)
                ancestors[k][u] = ancestors[k - 1][ancestors[k - 1][u]];
            for (int i = 0; i + (1 << k) <= n; ++i) {
                int a = rmq[k-1][i], b = rmq[k-1][i + (1 << (k-1))];
                rmq[k][i] = depth[a] < depth[b] ? a : b;
            }
        }
        while (base < n) base *= 2;
        segments.resize(2 * base);
        max_depth.assign(2 * base, -1);
        activate(root);
    }
    int vertex_depth(int u) const { return depth[u]; }
    void activate(int v) {
        for (int p = base + entry[v]; p; p >>= 1) {
            extend(segments[p], v);
            max_depth[p] = std::max(max_depth[p], depth[v]);
        }
    }
    int added_layer(int v) const {
        const Diameter& d = segments[1];
        int da = dist(v, d.a), db = dist(v, d.b);
        int far = da >= db ? d.a : d.b, length = std::max(da, db);
        int meet = lca(v, far), up = depth[v] - depth[meet];
        // After h pruning rounds the extra edge, if present, ends at
        // the vertex h steps from v on a longest path out of v. The edge
        // toward far was already present at that round precisely when the
        // same side had an old active vertex at distance at least h.
        // Search for the last round still changed by the new leaf.
        int lo = 0, hi = (length - 1) / 2;
        while (lo < hi) {
            int h = (lo + hi + 1) / 2;
            bool already_survived;
            if (h < up) {
                int u = lift(v, h);
                already_survived = subtree_reaches(u, h);
            } else {
                int next = lift(far, length - h - 1);
                int u = ancestors[0][next];
                already_survived = outside_reaches(next, u, h);
            }
            if (already_survived) hi = h - 1;
            else lo = h;
        }
        return lo + 1;
    }
};

} // namespace bomb_walk

// At peak bound x, each side with optimum > x must intersect the robot's
// visited subtree. An edge is compulsory exactly when both its sides
// require a visit. These edges form a connected subtree; if there are
// none, a single starting vertex suffices.
// Let c[h] be the edge count removed in round h of simultaneous leaf
// pruning. With r teleports the shortest walk costs
// 2 * edges - sum_h min(c[h], r + 2): up to r+2 leaves can be endpoints
// of the one-way branches, and the rest of the edges must be retraced.
std::vector<int> walk_answers(int n, const std::vector<WeightedEdge>& edges,
                              const std::vector<std::pair<int,int>>& queries) {
    std::vector<int> answer(queries.size());
    if (n == 1) return answer;
    std::vector<std::vector<int>> graph(n);
    int root = std::max_element(edges.begin(), edges.end(),
        [](const WeightedEdge& a, const WeightedEdge& b) { return a.weight < b.weight; })->u;
    for (auto e : edges) {
        graph[e.u].push_back(e.v);
        graph[e.v].push_back(e.u);
    }
    bomb_walk::GrowingTree tree(graph, root);
    std::vector<WeightedEdge> sorted = edges;
    for (auto& e : sorted)
        if (tree.vertex_depth(e.u) > tree.vertex_depth(e.v)) std::swap(e.u, e.v);
    std::sort(sorted.begin(), sorted.end(), [&](const WeightedEdge& a, const WeightedEdge& b) {
        if (a.weight != b.weight) return a.weight > b.weight;
        return tree.vertex_depth(a.v) < tree.vertex_depth(b.v);
    });
    std::vector<int> counts(n + 1), edge_head(n + 1, -1), edge_next(n);
    for (int i = 0; i < n - 1; ++i) {
        int v = sorted[i].v;
        int layer = tree.added_layer(v);
        int rank = ++counts[layer];
        edge_next[i] = edge_head[rank]; edge_head[rank] = i;
        tree.activate(v);
    }
    std::vector<int> query_head(n + 1, -1), query_next(queries.size());
    for (int i = 0; i < static_cast<int>(queries.size()); ++i) {
        int k = std::min(n, queries[i].second + 2);
        query_next[i] = query_head[k]; query_head[k] = i;
    }
    // At k allowable leaves, the ith new edge adds one walk if its
    // layer rank <= k, and two walks otherwise.
    std::vector<int> bit(n);
    for (int j = 1; j < n; ++j) bit[j] = 2 * (j & -j);
    int step = 1;
    while (step * 2 < n) step *= 2;
    for (int k = 1; k <= n; ++k) {
        for (int i = edge_head[k]; i >= 0; i = edge_next[i])
            for (int j = i + 1; j < n; j += j & -j) --bit[j];
        for (int i = query_head[k]; i >= 0; i = query_next[i]) {
            int budget = queries[i].first, pos = 0;
            for (int d = step; d; d >>= 1) {
                int j = pos + d;
                if (j < n && bit[j] <= budget) { budget -= bit[j]; pos = j; }
            }
            if (pos < n - 1) answer[i] = sorted[pos].weight;
        }
    }
    return answer;
}

// At the largest test there are several million nonnegative integers.
class FastInput {
    static constexpr size_t capacity = 1 << 16;
    char buffer[capacity];
    size_t pos = 0, end = 0;
    int get() {
        if (pos == end) {
            end = std::fread(buffer, 1, capacity, stdin);
            pos = 0;
            if (end == 0) return EOF;
        }
        return buffer[pos++];
    }
public:
    int next() {
        int c = get();
        while (c != EOF && c <= ' ') c = get();
        int number = 0;
        while (c >= '0' && c <= '9') {
            number = 10 * number + c - '0';
            c = get();
        }
        return number;
    }
};

class FastOutput {
    static constexpr size_t capacity = 1 << 16;
    char buffer[capacity];
    size_t size = 0;
    void flush() {
        std::fwrite(buffer, 1, size, stdout);
        size = 0;
    }
public:
    void write(int value, char delimiter) {
        if (size + 12 > capacity) flush();
        size_t first = size;
        do {
            buffer[size++] = char('0' + value % 10);
            value /= 10;
        } while (value);
        std::reverse(buffer + first, buffer + size);
        buffer[size++] = delimiter;
    }
    ~FastOutput() { flush(); }
};

int main() {
    FastInput input;
    FastOutput output;
    input.next(); // test identifier
    int cases = input.next();
    while (cases--) {
        int n = input.next(), q = input.next();
        std::vector<int> base(n), cap(n);
        for (int i = 0; i < n; ++i) {
            base[i] = input.next();
            cap[i] = input.next();
        }
        std::vector<std::pair<int,int>> edges;
        std::vector<std::vector<int>> adj(n);
        for (int i = 1; i < n; ++i) {
            int u = input.next()-1, v = input.next()-1;
            adj[u].push_back(v);
            adj[v].push_back(u);
            edges.emplace_back(u, v);
        }
        auto weights = detonation::edgeWeights(adj, base, cap, edges);
        std::vector<WeightedEdge> weighted;
        weighted.reserve(n-1);
        for (int i = 0; i < n-1; ++i)
            weighted.push_back({edges[i].first, edges[i].second, weights[i]});
        std::vector<std::pair<int,int>> queries(q);
        for (auto& query : queries) {
            query.first = input.next();
            query.second = input.next();
        }
        auto answers = walk_answers(n, weighted, queries);
        for (int i = 0; i < q; ++i) output.write(answers[i], i+1 == q ? '\n' : ' ');
    }
}
