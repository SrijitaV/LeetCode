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
Space Complexity: O(2ⁿ)
*/