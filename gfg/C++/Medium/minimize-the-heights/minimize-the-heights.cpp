class Solution {
  public:
    int getMinDiff(vector<int> &arr, int k) {
        int n = static_cast<int>(arr.size());
        if (n <= 1) {
            return 0;
        }

        // Sort tower heights so that an optimal modification splits the array
        // into a prefix increased by k and a suffix decreased by k.
        sort(arr.begin(), arr.end());

        // Baseline: shift all towers in the same direction (difference stays unchanged)
        int ans = arr[n - 1] - arr[0];

        int smallest = arr[0] + k;
        int largest = arr[n - 1] - k;

        for (int i = 0; i < n - 1; ++i) {
            // Skip split points that would make the decreased tower negative
            if (arr[i + 1] - k < 0) {
                continue;
            }

            int currentMin = min(smallest, arr[i + 1] - k);
            int currentMax = max(largest, arr[i] + k);

            ans = min(ans, currentMax - currentMin);
        }

        return ans;
    }
};