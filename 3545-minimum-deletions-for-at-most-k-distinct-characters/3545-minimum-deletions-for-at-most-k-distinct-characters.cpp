class Solution {
public:
    int minDeletion(string s, int k) {

        // Pattern: Greedy + Frequency Counting + Sorting

        // Key Intuition:
        // Frequency of a character = Cost of removing that character
        // completely.

        // Greedy Approach:
        // Jis character ki frequency sabse kam hai, usko completely remove
        // karne mein sabse kam deletions lagenge. Isliye hum k sabse zyada
        // frequency wale characters ko rakhenge aur baaki sabko remove kar
        // denge.

        // Step 1: Saare lowercase English characters ki frequency
        // store karne ke liye 26 size ka array banaya.
        int freq[26] = {0};

        // Step 2: String traverse karke har character ki frequency count karo.
        // 'a' - 'a' = 0, 'b' - 'a' = 1, ..., 'z' - 'a' = 25
        for (int i = 0; i < s.length(); i++) {
            freq[s[i] - 'a']++;
        }

        // Step 3: Frequency array ko ascending order mein sort karo.
        // Isse kam frequency wale characters starting mein aa jayenge
        // aur zyada frequency wale characters end mein.
        sort(freq, freq + 26);

        // Step 4: Minimum deletions store karne ke liye.
        int ans = 0;

        // Step 5: Last k frequencies ko chhodkar baaki sabka sum karo.
        // Last k frequencies sabse badi hongi, jinhe hum retain karenge.
        // Jo characters string mein present nahi hain, unki frequency
        // 0 hogi, isliye unko add karne se answer par koi effect nahi hoga.
        for (int i = 0; i < 26 - k; i++) {
            ans = ans + freq[i];
        }

        // Step 6: Minimum required deletions return karo.
        return ans;

        // Time Complexity (TC):

//     Frequency counting  -> O(n)
//     Sorting             -> O(26 log 26)
//     Calculating answer  -> O(26 - k)

//     Total TC = O(n + 26 log 26 + 26 - k)
//              = O(n)

//     Kyunki 26 ek constant hai aur input size ke saath change nahi hota.


// Auxiliary Space Complexity (SC):

//     Frequency array     -> O(26)
//     Extra variables     -> O(1)

//     Total SC = O(26) + O(1)
//              = O(1)

//     Kyunki frequency array ka size hamesha 26 hi rahega,
//     chahe input string ki length kitni bhi ho.
    }
};

