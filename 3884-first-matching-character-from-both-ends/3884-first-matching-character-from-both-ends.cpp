
class Solution {
public:
    int firstMatchingIndex(string s) {

        // Intuition
        // We need to find the smallest index i where: s[i] = s[n-i-1]
        // The idea is to compare characters from opposite ends of the string.
        // - Start with i = 0.
        // - Compare s[i] with s[n-i-1].
        // - If both characters match, return i immediately.
        // - Otherwise, increment i and check the next pair.
        // - If no matching pair exists, return -1.
        // Since we check indices in increasing order,
        // the first match is automatically the smallest index.

        int i = 0;
        int n = s.length();

        // If there is only one character, it matches with itself.
        if (n == 1) {
            return 0;
        }

        // Check characters from both ends, moving towards the middle.
        while (i != n - 1) {

            // Compare the character at index i with its corresponding
            // character from the other end.
            if (s[i] == s[n - i - 1]) {
                return i; // Return the first (smallest) matching index.
            } else {
                i++; // Move to the next index.
            }
        }

        // No matching pair was found.
        return -1;

        // Time Complexity: O(n)
        // - In the worst case, we might check every index.
        // - Each comparison takes O(1) time.
        // - Therefore, the time complexity is O(n).

        // Space Complexity: O(1)
        // - We only use two integer variables, i and n.
        // - No additional data structure is used.

        // -------------------------------------------------------------------------------

        // --------------------- actual two pointer idea ---------------------

        // int left = 0;
        // int right = s.length() - 1;

        // while (left <= right) {
        //     if (s[left] == s[right]) {
        //         return left;
        //     }

        //     left++;
        //     right--;
        // }

        // return -1;
    }
};
