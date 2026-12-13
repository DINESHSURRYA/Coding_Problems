#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

const int INF = 1e9;

// Sparse Table for Range Minimum and Maximum Queries in O(1)
struct SparseTable {
    int n;
    vector<vector<int>> st_min, st_max;
    vector<int> log_table;

    SparseTable(const vector<int>& a) {
        n = a.size();
        log_table.assign(n + 1, 0);
        for (int i = 2; i <= n; i++)
            log_table[i] = log_table[i / 2] + 1;

        int K = log_table[n];
        st_min.assign(K + 1, vector<int>(n));
        st_max.assign(K + 1, vector<int>(n));

        for (int i = 0; i < n; i++) {
            st_min[0][i] = a[i];
            st_max[0][i] = a[i];
        }

        for (int j = 1; j <= K; j++) {
            for (int i = 0; i + (1 << j) <= n; i++) {
                st_min[j][i] = min(st_min[j - 1][i], st_min[j - 1][i + (1 << (j - 1))]);
                st_max[j][i] = max(st_max[j - 1][i], st_max[j - 1][i + (1 << (j - 1))]);
            }
        }
    }

    int query_min(int L, int R) {
        int j = log_table[R - L + 1];
        return min(st_min[j][L], st_min[j][R - (1 << j) + 1]);
    }

    int query_max(int L, int R) {
        int j = log_table[R - L + 1];
        return max(st_max[j][L], st_max[j][R - (1 << j) + 1]);
    }
};

// Segment Tree for RMQ on DP values
struct SegmentTree {
    int n;
    vector<int> tree;

    SegmentTree(int n) : n(n) {
        tree.assign(4 * n, INF);
    }

    void update(int node, int start, int end, int idx, int val) {
        if (start == end) {
            tree[node] = val;
            return;
        }
        int mid = (start + end) / 2;
        if (start <= idx && idx <= mid)
            update(2 * node, start, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, end, idx, val);
        tree[node] = min(tree[2 * node], tree[2 * node + 1]);
    }

    int query(int node, int start, int end, int l, int r) {
        if (r < start || end < l)
            return INF;
        if (l <= start && end <= r)
            return tree[node];
        int mid = (start + end) / 2;
        return min(query(2 * node, start, mid, l, r), query(2 * node + 1, mid + 1, end, l, r));
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, s, l;
    if (!(cin >> n >> s >> l)) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    SparseTable st(a);
    vector<int> dp(n + 1, INF);
    dp[0] = 0;

    SegmentTree seg(n + 1);
    seg.update(1, 0, n, 0, 0);

    // To find the leftmost valid starting point for each end position
    // We can use a sliding window / two pointers
    int left_valid = 0;

    for (int i = 1; i <= n; ++i) {
        // Adjust left_valid so that max - min <= s in range [left_valid, i-1]
        while (left_valid < i) {
            int mn = st.query_min(left_valid, i - 1);
            int mx = st.query_max(left_valid, i - 1);
            if (mx - mn <= s) {
                break;
            }
            left_valid++;
        }

        // We need segment length >= l, so the maximum valid j is i - l
        int max_j = i - l;
        if (max_j >= left_valid) {
            int min_dp = seg.query(1, 0, n, left_valid, max_j);
            if (min_dp != INF) {
                dp[i] = min_dp + 1;
            }
        }

        seg.update(1, 0, n, i, dp[i]);
    }

    if (dp[n] >= INF) {
        cout << -1 << "\n";
    } else {
        cout << dp[n] << "\n";
    }

    return 0;
}