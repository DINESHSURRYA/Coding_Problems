class Solution {
  public:
    vector<int> bitonicArray(int n, int l, int r) {
        long long range = static_cast<long long>(r) - l + 1;
        // Maximum possible length of a strictly increasing then strictly decreasing sequence
        // within [l, r] is 2 * range - 1 (l, l+1, ..., r, r-1, ..., l).
        if (n < 3 || range < 2 || n > 2 * range - 1) {
            return {-1};
        }

        // To maximize the sequence lexicographically:
        // 1. Place the peak r as early as possible (minimum valid index >= 1).
        // 2. The decreasing suffix starting at r has length at most `range` (r, r-1, ..., l).
        //    So the peak must be at index `incLen` where:
        //      - incLen >= 1 (at least 1 element before the peak)
        //      - n - incLen <= range (the remaining elements including the peak fit in [l, r])
        long long incLen = max(1LL, static_cast<long long>(n) - range);

        // The strictly increasing prefix ends at r, so its values are:
        // (r - incLen), (r - incLen + 1), ..., (r - 1), r
        vector<int> result;
        result.reserve(n);

        for (long long val = r - incLen; val <= r; ++val) {
            result.push_back(static_cast<int>(val));
        }

        // The strictly decreasing suffix starts right after the peak r:
        // (r - 1), (r - 2), ..., until result has length n
        long long val = r - 1;
        while (static_cast<int>(result.size()) < n) {
            result.push_back(static_cast<int>(val));
            --val;
        }

        return result;
    }
};