class Solution {
  public:
    int minSubsets(vector<int>& arr) {
        unordered_map<int, int> freq;
        int maxFreq = 0;

        for (int num : arr) {
            maxFreq = max(maxFreq, ++freq[num]);
        }

        return maxFreq;
    }
};