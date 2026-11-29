
class Solution {
public:
    int countValidStrings(int n, int k) {

        // -----------------------------------------------------------------------

        // ----- APPROACH: Mathematical / Combinatorics (Counting Principle) -----

        // INTUITION:

        //     A string is valid if s[i] != s[i+k] for every 0 <= i < n-k.

        //     1. First k positions:
        //         - There is no previous character k positions behind.
        //         - So, each position has all 26 possible lowercase letters.

        //     2. Remaining n-k positions:
        //         - Each position must have a character different from
        //             the character exactly k positions before it.
        //         - So, each position has 25 possible choices.

        // FORMULA:

        //     Total Valid Strings = 26^k * 25^(n-k)

        //     Since the answer can be very large, return:

        //     Answer = (26^k * 25^(n-k)) % (10^9 + 7)

        int ts = k; // 26 counter: first k positions have 26 choices each
        int tf =
            n - k; // 25 counter: remaining n-k positions have 25 choices each

        const int MOD = 1e9 + 7; // modulo to prevent integer overflow

        long long temp = 1; // stores the total number of valid strings

        // First k positions can contain any lowercase English letter
        // So, each position has 26 choices
        while (ts != 0) {
            temp = (temp * 26) % MOD; // multiply by 26 and apply modulo
            ts--;
        }

        // Remaining n-k positions must have a character
        // different from the character k positions before them
        // So, each position has 25 choices
        while (tf != 0) {
            temp = (temp * 25) % MOD; // multiply by 25 and apply modulo
            tf--;
        }

        // Store the final answer
        int ans = (int)(temp % MOD);

        return ans;

        // APPROACH:
        // - Initialize temp = 1.
        // - Multiply by 26, k times.
        // - Multiply by 25, (n-k) times.
        // - Apply modulo after every multiplication to avoid overflow.
        // - Return the final answer.

        // TIME COMPLEXITY:
        //     O(k) + O(n - k) = O(n)

        // SPACE COMPLEXITY:
        //     O(1)


    }
};
