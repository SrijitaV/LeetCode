class Solution {
public:
    bool canMakeSubsequence(string s, string t) {

        // Approach: Greedy
        // We will use two arrays:
        // - left[i]: Earliest position in t where we can match all characters
        // before index i in s.
        // - right[i]: Latest position in t where we can match all characters
        // after index i in s. Then, for every index i, we check whether there
        // is at least one available position between the left and right matches
        // where we can place our replaced character.

        // If: left[i] < right[i]
        // then we have space for the replacement

        int n = s.size();
        int m = t.size();

        // If s is longer than t, it is impossible to make s a subsequence of t
        if (n > m)
            return false;

        // left[i] stores the position in t where we can match s[i-1]
        // by matching all characters before it from left to right.
        // We store the EARLIEST possible matching position.

        // right[i] stores the position in t where we can match s[i]
        // by matching all characters after it from right to left.
        // We store the LATEST possible matching position.

        vector<int> left(n + 1, -1);
        vector<int> right(n + 1, m);

        // STEP 1: Match characters of s from LEFT to RIGHT
        // We try to match every character of s in t in the same order.
        // We always take the earliest possible matching position.

        int j = 0; // Pointer for string t

        for (int i = 0; i < n; i++) {

            // Keep moving in t until we find the current character of s
            while (j < m && t[j] != s[i]) {
                j++;
            }

            // If we reach the end of t, no more characters can be matched
            if (j == m)
                break;

            // Store the position where s[i] was matched in t
            left[i + 1] = j;

            // Move ahead to find the next character of s
            j++;
        }

        // STEP 2: Match characters of s from RIGHT to LEFT
        // Now we try matching characters from the end of s.
        // We always take the latest possible matching position.

        j = m - 1; // Start from the last character of t

        for (int i = n - 1; i >= 0; i--) {

            // Keep moving backwards in t until we find s[i]
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            // If we reach before the beginning of t, matching is impossible
            if (j < 0)
                break;

            // Store the latest possible position where s[i] was matched
            right[i] = j;

            // Move backwards to find the previous character of s
            j--;
        }

        // STEP 3: Try replacing each character of s
        // If we replace s[i], all characters before i must match.
        // Similarly, all characters after i must match.
        // The replacement character must fit between those two matches.

        for (int i = 0; i < n; i++) {

            // Check whether the prefix before i was matched successfully
            bool prefix = (i == 0 || left[i] != -1);

            // Check whether the suffix after i was matched successfully
            bool suffix = (i == n - 1 || right[i + 1] != m);

            // Find the earliest matched prefix and latest matched suffix
            int l = (i == 0) ? -1 : left[i];
            int r = (i == n - 1) ? m : right[i + 1];

            // At least one position must be available for replacement
            if (prefix && suffix && l + 1 < r) {
                return true;
            }
        }

        return false;
    }
};