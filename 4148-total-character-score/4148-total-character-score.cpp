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

                    limits[ch]--; // Us character ki remaining limit 1 se ghata do

                    // chars mein saare characters unique hain
                    // Isliye match milne ke baad aage search karne ki zarurat nahi hai
                    // break sirf inner loop se bahar nikalega
                    // Outer loop word ke next character par chala jayega
                    break;
                }
            }
        }

        return ans; // Final calculated score return kar do
    }
};