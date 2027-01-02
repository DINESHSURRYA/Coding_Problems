class Solution {
  public:
    int countSubarrays(vector<int>& arr, int l, int r) {
        auto countAtMost = [&](int bound) -> long long {
            long long total = 0;
            long long run = 0;

            for (int x : arr) {
                if (x <= bound) {
                    ++run;
                    total += run;
                } else {
                    run = 0;
                }
            }
            return total;
        };

        return static_cast<int>(countAtMost(r) - countAtMost(l - 1));
    }
};