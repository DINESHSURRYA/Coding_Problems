class Solution {
  public:
    vector<int> decodeArray(vector<int>& presum) {
        int n = static_cast<int>(presum.size());
        vector<int> arr(n);

        arr[0] = presum[0];
        for (int i = 1; i < n; ++i) {
            arr[i] = presum[i] - presum[i - 1];
        }

        return arr;
    }
};