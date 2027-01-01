class Solution {
  public:
    int minDecreasingSub(vector<int>& A) {
        // tails[i] stores the last (smallest) element of the i-th strictly decreasing subsequence.
        // Because of our greedy placement, tails is always kept in non-decreasing order.
        vector<int> tails;

        for (int x : A) {
            // Find the first subsequence whose tail is strictly greater than x.
            // Replacing the smallest possible tail > x leaves larger tails available for future elements.
            auto it = upper_bound(tails.begin(), tails.end(), x);

            if (it == tails.end()) {
                // No existing subsequence can accept x, so start a new one.
                tails.push_back(x);
            } else {
                // Extend this subsequence with x.
                *it = x;
            }
        }

        return static_cast<int>(tails.size());
    }
};