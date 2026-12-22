class Solution {
  public:
    vector<int> pointCounts(int n, vector<vector<int>> &intervals) {
        vector<int> diff(n + 1, 0);

        for (const auto &interval : intervals) {
            int l = interval[0];
            int r = interval[1];
            int count = interval[2];

            diff[l] += count;
            diff[r + 1] -= count;
        }

        vector<int> result(n);
        int runningSum = 0;
        for (int i = 0; i < n; ++i) {
            runningSum += diff[i];
            result[i] = runningSum;
        }

        return result;
    }
};