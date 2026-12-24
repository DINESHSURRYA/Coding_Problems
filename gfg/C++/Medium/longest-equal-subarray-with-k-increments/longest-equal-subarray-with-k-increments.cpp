class Solution {
  public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = static_cast<int>(arr.size());
        deque<int> maxDq; // Stores indices of elements in decreasing order of value
        long long windowSum = 0;
        int left = 0;
        int maxLen = 0;

        for (int right = 0; right < n; ++right) {
            windowSum += arr[right];

            // Maintain monotonic decreasing order in maxDq
            while (!maxDq.empty() && arr[maxDq.back()] <= arr[right]) {
                maxDq.pop_back();
            }
            maxDq.push_back(right);

            // Minimum increments needed to make all elements in [left, right] equal
            // is: windowLength * maxElement - windowSum
            while (left <= right) {
                long long windowLen = right - left + 1;
                long long maxVal = arr[maxDq.front()];
                long long opsNeeded = windowLen * maxVal - windowSum;

                if (opsNeeded <= k) {
                    break;
                }

                windowSum -= arr[left];
                if (maxDq.front() == left) {
                    maxDq.pop_front();
                }
                ++left;
            }

            maxLen = max(maxLen, right - left + 1);
        }

        return maxLen;
    }
};