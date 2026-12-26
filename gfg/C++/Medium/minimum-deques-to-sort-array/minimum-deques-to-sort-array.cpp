class Solution {
  public:
    int minDeques(vector<int>& arr) {
        int n = static_cast<int>(arr.size());
        if (n <= 1) {
            return n;
        }

        // Pair each element with its original index and sort by value.
        // In the final sorted array, elements that belong to the same deque
        // must form a contiguous block whose original indices first decrease
        // (inserted at the front) and then increase (inserted at the back).
        vector<pair<int, int>> sortedElems(n);
        for (int i = 0; i < n; ++i) {
            sortedElems[i] = {arr[i], i};
        }
        sort(sortedElems.begin(), sortedElems.end());

        int deques = 1;
        // state: 0 = decreasing indices (front insertions), 1 = increasing indices (back insertions)
        // We start each deque at its first (smallest) element.
        // If the next index goes down, we are still in the decreasing phase (0).
        // If the next index goes up, we transition to the increasing phase (1).
        // Once in the increasing phase, seeing a smaller index means we MUST start a new deque.
        bool goingUp = false;

        for (int i = 1; i < n; ++i) {
            int prevIdx = sortedElems[i - 1].second;
            int currIdx = sortedElems[i].second;

            if (!goingUp) {
                if (currIdx > prevIdx) {
                    goingUp = true; // Turned around from front-insertions to back-insertions
                }
            } else {
                if (currIdx < prevIdx) {
                    // Cannot continue the same V-shaped index sequence -> start a new deque
                    ++deques;
                    goingUp = false;
                }
            }
        }

        return deques;
    }
};