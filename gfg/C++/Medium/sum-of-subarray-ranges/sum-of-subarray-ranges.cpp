class Solution {
  public:
    int subarrayRanges(vector<int>& arr) {
        int n = static_cast<int>(arr.size());

        // Helper: computes sum of max (isMax = true) or sum of min (isMax = false)
        // across all non-empty subarrays in O(n) using a monotonic stack.
        auto sumSubarrayExtreme = [&](bool isMax) -> long long {
            long long total = 0;
            stack<int> st;

            for (int i = 0; i <= n; ++i) {
                while (!st.empty() &&
                       (i == n ||
                        (isMax ? arr[st.top()] <= arr[i]
                               : arr[st.top()] >= arr[i]))) {
                    int mid = st.top();
                    st.pop();

                    int leftBoundary = st.empty() ? -1 : st.top();
                    long long leftCount = mid - leftBoundary;
                    long long rightCount = i - mid;

                    total += static_cast<long long>(arr[mid]) * leftCount * rightCount;
                }
                st.push(i);
            }

            return total;
        };

        return static_cast<int>(sumSubarrayExtreme(true) - sumSubarrayExtreme(false));
    }
};