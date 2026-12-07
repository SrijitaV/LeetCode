
class Solution {
public:
    int minimumBuckets(string hamsters) {

        // Intuition:

        // Traverse the string from left to right.
        // Whenever we encounter a hamster ('H'), check whether it
        // already has a food bucket (' . ') beside it.
        //
        // If there is an empty position to its right, prefer placing
        // a bucket there because it may also feed the next hamster.
        //
        // If placing a bucket on the right is not possible, check
        // whether there is an empty position on the left.
        //
        // If neither side has an empty position, it is impossible
        // to feed the hamster, so return -1.

        int n = hamsters.size();
        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] == 'H') {

                if (i + 1 < n && hamsters[i + 1] == '.') {
                    ans++;

                    // Place the bucket on the right.
                    // Skip the next two positions because:
                    // 1. The bucket at i+1 may feed the hamster at i+2.
                    // 2. No further hamster in these positions needs
                    //    to be considered separately.
                    i = i + 2;

                } else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                    // A bucket is already available on the left.
                    // No need to place another bucket.
                    ans++;

                } else {
                    // No empty position is available on either side.
                    return -1;
                }
            }
        }

        return ans;

        // Complexity Analysis:
        // Let n be the length of the input string hamsters.
        //
        // Time Complexity: O(n)
        // We traverse the string once, performing O(1) work
        // at each visited position.
        //
        // Space Complexity: O(1)
        // We use only a constant amount of extra space.
    }
};
