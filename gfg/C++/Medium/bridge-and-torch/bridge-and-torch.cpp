class Solution {
  public:
    int minTime(vector<int>& times) {
        int n = static_cast<int>(times.size());
        sort(times.begin(), times.end());

        int totalTime = 0;

        // While there are 4 or more people left on the starting side,
        // greedily move the two slowest people (times[n-2] and times[n-1]) across
        // using the cheaper of the two optimal strategies:
        //
        // Strategy 1 (fastest ferries each slow person individually):
        //   (t[0] + t[n-1]) crosses -> t[n-1], t[0] returns -> t[0]
        //   (t[0] + t[n-2]) crosses -> t[n-2], t[0] returns -> t[0]
        //   Total cost: 2 * t[0] + t[n-2] + t[n-1]
        //
        // Strategy 2 (two slowest cross together):
        //   (t[0] + t[1]) crosses -> t[1], t[0] returns -> t[0]
        //   (t[n-2] + t[n-1]) crosses -> t[n-1], t[1] returns -> t[1]
        //   Total cost: t[0] + 2 * t[1] + t[n-1]
        while (n >= 4) {
            int strategy1 = 2 * times[0] + times[n - 2] + times[n - 1];
            int strategy2 = times[0] + 2 * times[1] + times[n - 1];
            totalTime += min(strategy1, strategy2);
            n -= 2;
        }

        // Base cases for the remaining 1, 2, or 3 people
        if (n == 3) {
            totalTime += times[0] + times[1] + times[2];
        } else if (n == 2) {
            totalTime += times[1];
        } else if (n == 1) {
            totalTime += times[0];
        }

        return totalTime;
    }
};