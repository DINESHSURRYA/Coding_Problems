class Solution {
  public:
    vector<int> rotation(int n) {
        vector<int> bit(n + 1, 0);

        auto add = [&](int idx, int delta) {
            for (; idx <= n; idx += idx & -idx) {
                bit[idx] += delta;
            }
        };

        // Returns the 1-based index of the k-th remaining empty slot (binary lifting on BIT)
        auto findKthEmpty = [&](int k) -> int {
            int pos = 0;
            int step = 1;
            while ((step << 1) <= n) {
                step <<= 1;
            }
            for (; step > 0; step >>= 1) {
                if (pos + step <= n && bit[pos + step] < k) {
                    k -= bit[pos + step];
                    pos += step;
                }
            }
            return pos + 1;
        };

        // Initially all n slots (1..n) are empty
        for (int i = 1; i <= n; ++i) {
            add(i, 1);
        }

        vector<int> result(n, 0);
        int currRank = 0; // 0-based count of empty slots strictly before our current cursor

        for (int k = 1; k <= n; ++k) {
            int remaining = n - k + 1;
            // Skip k empty slots circularly to land on the card removed at step k
            currRank = (currRank + k) % remaining;

            // Place card k at the (currRank + 1)-th empty slot
            int slot = findKthEmpty(currRank + 1);
            result[slot - 1] = k;

            // Mark this slot as filled so future skips jump over it in O(log n)
            add(slot, -1);

            // After removal, the cursor automatically sits at the next empty slot,
            // which already has rank = currRank (mod remaining - 1).
        }

        return result;
    }
};