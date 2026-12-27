class Solution {
public:
    string trafficSignal(int timer) {
        if (timer == 0) {
            return "Green";
        }
        if (timer == 30) {
            return "Orange";
        }
        if (timer > 30 && timer <= 90) {
            return "Red";
        }
        return "Invalid";

        // Time complexity: O(1).
        // We perform at most three constant-time comparisons.

        // Space complexity: O(1).
        // We use no extra data structures and only return a fixed-length
        // string.
    }
};