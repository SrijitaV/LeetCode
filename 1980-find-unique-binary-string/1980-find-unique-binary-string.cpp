class Solution {
public:
    string findDifferentBinaryString(vector<string>& nums) {

        // Initialize an empty string to store the answer
        string ans = "";

        // Traverse the diagonal elements of the given binary strings
        for (int i = 0; i < nums.size(); i++) {

            // Flip the ith character of the ith string
            // This ensures that the answer differs from nums[i]
            // at least at the ith position
            if (nums[i][i] == '0') {
                ans += '1';
            } else {
                ans += '0';
            }
        }

        // Return the binary string that differs from every given string
        return ans;

        // Time Complexity: O(n)
        // The loop runs n times, accessing and flipping one diagonal
        // character in each iteration.
        // Appending a character using += takes amortised O(1) time.
        // Therefore, total time complexity is O(n).

        // Space Complexity: O(n)
        // The answer string stores n characters.

        // Auxiliary Space Complexity: O(1)
        // No additional data structure is used apart from the output string.
    }
};

/*
Approach 1 — Frequency Array (My Initial Approach)
1. Find the length n of the first binary string in nums.
2. Calculate the total possible binary combinations, i.e., 2ⁿ.
3. Create a frequency array of size 2ⁿ and initialise all elements to 0.
4. Traverse nums and convert each binary string into its decimal equivalent.
5. Increment the frequency at the corresponding decimal index.
6. Traverse the frequency array and find the first index having frequency 0.
7. Convert that index into a binary string of length n, adding leading zeros if
required.
8. Return the resulting binary string.
Time Complexity: O(2ⁿ)
    Time Complexity: O(2ⁿ + n²) ≈ O(2ⁿ)
    Reason: Initialising the frequency array takes O(2ⁿ)
    and converting n binary strings takes O(n²).
Space Complexity: O(2ⁿ)

// Approach 1
// Key Observation: There are 2ⁿ possible binary strings of length n.

*/

/*
Approach 2 — Optimised Frequency Array (Pigeonhole Principle)
1. Find the length n of the first binary string in nums.
2. Since there are only n strings, at least one number in the range [0, n] is
guaranteed to be missing.
3. Create a frequency array of size n + 1 and initialise all elements to 0.
4. Traverse nums and convert each binary string into its decimal equivalent.
5. If the decimal value is less than or equal to n, increment its corresponding
frequency. Ignore values greater than n.
6. Traverse the frequency array and find the first index having frequency 0.
7. Convert that index into a binary string of length n, adding leading zeros if
required.
8. Return the resulting binary string.
Time Complexity: O(n²)
    Reason: Converting each binary string of length n
    into its decimal equivalent takes O(n) time.
Space Complexity: O(n)

// Approach 2
// Key Observation: Among n + 1 possible values and n given
// numbers, at least one value must be missing.
*/

/*
Approach 3 — Cantor’s Diagonalization (Flipping Idea)
1. Initialise an empty string ans to store the answer.
2. Consider the given binary strings as an n × n matrix.
3. Traverse the diagonal elements using nums[i][i].
4. If the diagonal character is '0', append '1' to ans.
5. Otherwise, append '0' to ans.
6. This ensures that the answer differs from every ith string at its ith position.
7. Return the resulting binary string.
Time Complexity: O(n)
Space Complexity: O(n)
Auxiliary Space Complexity: O(1), excluding the output string.

// Approach 3
// Key Observation: Two strings need to differ at only one
// position to be considered different.
*/
