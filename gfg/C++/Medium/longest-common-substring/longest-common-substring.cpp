class Solution {
  public:
    int longCommSubstr(string& s1, string& s2) {
        int n = static_cast<int>(s1.size());
        int m = static_cast<int>(s2.size());

        if (n == 0 || m == 0) {
            return 0;
        }

        // Keep s2 as the shorter string to minimize auxiliary space
        if (n < m) {
            return longCommSubstr(s2, s1);
        }

        vector<int> dp(m + 1, 0);
        int maxLen = 0;

        for (int i = 1; i <= n; ++i) {
            // Iterate backward so dp[j - 1] still holds the value from row (i - 1)
            for (int j = m; j >= 1; --j) {
                if (s1[i - 1] == s2[j - 1]) {
                    dp[j] = dp[j - 1] + 1;
                    maxLen = max(maxLen, dp[j]);
                } else {
                    // Substrings must be contiguous, so reset on mismatch
                    dp[j] = 0;
                }
            }
        }

        return maxLen;
    }
};