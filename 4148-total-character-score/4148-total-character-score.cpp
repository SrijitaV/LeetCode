class Solution {
public:
    int calculateScore(string word, string chars, vector<int>& limits) {

        int ans = 0; // Total score store karega

        // Outer loop word ke har character ko traverse karega
        for (int i = 0; i < word.size(); i++) {

            // Inner loop word ke current character ko chars mein search karega
            // Har naye i ke liye ch dobara 0 se start hoga
            for (int ch = 0; ch < chars.size(); ch++) {

                // Check karenge ki dono characters same hain
                // aur us character ki limit abhi baaki hai
                if (word[i] == chars[ch] && limits[ch] > 0) {

                    ans++; // Valid match mil gaya toh score 1 se badha do

                    limits[ch]--; // Us character ki remaining limit 1 se ghata
                                  // do

                    // chars mein saare characters unique hain
                    // Isliye match milne ke baad aage search karne ki zarurat
                    // nahi hai break sirf inner loop se bahar nikalega Outer
                    // loop word ke next character par chala jayega
                    break;
                }
            }
        }

        return ans; // Final calculated score return kar do

        // Time Complexity: O(n * m) = O(n * 26) = O(n)
        // n = word.size()
        // m = chars.size() (maximum 26 unique lowercase characters)

        // Space Complexity: O(1)
        // Koi extra data structure use nahi kiya hai
        // Existing limits vector ko hi modify kar rahe hain
    }
};

/*

Approach 2 — Character Hashing using an Array

class Solution {
public:
    int calculateScore(string word, string chars, vector<int>& limits) {

        int hash[26] = {0};
        int ans = 0;

        // Har character ki limit uske corresponding index par store karenge
        for (int i = 0; i < chars.size(); i++) {
            hash[chars[i] - 'a'] = limits[i];
        }

        // Word ke har character ko traverse karenge
        for (int i = 0; i < word.size(); i++) {

            // Agar current character ki limit baaki hai
            if (hash[word[i] - 'a'] > 0) {

                ans++; // Score badha do

                hash[word[i] - 'a']--; // Remaining limit ghata do
            }
        }

        return ans;
    }
};

// Time Complexity: O(m + n)
// Space Complexity: O(26) = O(1)

*/