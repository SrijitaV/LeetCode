class Solution {
private:
    bool consecutive(char a, char b) {
        return abs(a - b) == 1 || abs(a - b) == 25;
    }

public:
    string resultingString(string s) {

        // ------------------------- Approach: Two Pointers -------------------------
 
        // Think of the input string itself as the stack.

        // j: Maintains the position where the next remaining character should
        // be written.
        int j = 0;

        // i: Reads characters from the original string (from left to right)
        for (int i = 0; i < s.size(); i++) {

            // Whenever you find a consecutive pair:
            // - Decrease j to remove the previous character.
            // - Skip writing the current character as well.
            // s[j-1]: Represents the last character in our resulting string
            // if (j > 0 && (abs(s[j-1] - s[i]) == 1 ||
            //   abs(s[j-1] - s[i]) == 25))
            if (j > 0 && consecutive(s[j - 1], s[i])) {
                j--;
            } else {
                // Otherwise:
                // - Write the current character at s[j].
                // - Increment j.
                s[j] = s[i];
                j++;
            }
        }

        return s.substr(0, j);

        // Time: O(n)

        // Auxiliary space: O(1), excluding the returned string.

        // --------------------------------------------------------------------------

        // ---------------------------- Approach: Stack ----------------------------

        // Intuition

        // This is a classic adjacent-pair elimination problem. We can use a
        // stack to simulate the removal process and obtain the final result in
        // linear time.

        // Two adjacent characters can be removed when they are consecutive in
        // the alphabet.For two lowercase English letters c_1 and c_2, let
        // ord(c) denote the ASCII value of c. Since lowercase letters have
        // consecutive ASCII values, the absolute difference between their
        // positions in the alphabet is d = ∣ord(c_1) − ord(c_2)∣.

        // Since the alphabet is circular, these characters can be removed
        // together if and only if d = 1 or d = 25

        // More specifically :
        //  - d = 1 : ordinary consecutive letters, such as ab, ba, and xy.
        //  - d = 25 : consecutive letters across the wraparound, namely az
        //  and za.

        // Why can we use a stack ?

        //  - We traverse the string from left to right, using a stack to
        //  maintain the result of performing all removals on the prefix
        //  processed so far.

        //  - Suppose the current character is c :
        //      - If the stack is non - empty and its top character forms a
        //      removable pair with c, pop the top character to remove the
        //      pair.
        //      - Otherwise, push c onto the stack.

        // The key is that the stack already contains no removable adjacent
        // pairs. When c arrives, the only possible new removable pair
        // consists of the stack's top character and c; because no valid
        // pair exists to its left, it is guaranteed to be the leftmost
        // removable pair in the remaining string.

        // - If this pair can be removed, popping the top character removes
        // both characters, and the remaining stack still contains no
        // removable adjacent pairs, so no further checks within the stack
        // are needed.
        // - Otherwise, pushing c onto the stack does not create any
        // removable adjacent pairs either.

        // Thus, the stack never contains any removable adjacent pairs,
        // and we do not need to rescan the string after each removal.

        // string temp = "";

        // for (int i = 0; i < s.length(); i++) {
        //     if (temp.empty()) {
        //         temp.push_back(s[i]);
        //     } else {
        //         char a = temp.back();
        //         char b = s[i];

        //         if (abs(a - b) == 1 || abs(a - b) == 25) {
        //             temp.pop_back();
        //         } else {
        //             temp.push_back(b);
        //         }
        //     }
        // }

        // return temp;

        // Complexity Analysis
        // Let n be the length of the input string s.

        // Time complexity: O(n).
        // Each character is pushed onto and popped from the stack at most once.

        // Space complexity: O(n).
        // In the worst case, all characters remain in the stack.
    }
};