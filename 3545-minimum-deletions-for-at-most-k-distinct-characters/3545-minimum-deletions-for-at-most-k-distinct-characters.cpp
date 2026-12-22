class Solution {
public:
    int minDeletion(string s, int k) {
        // greedy appraoch
        // - Jis character ki frequency sabse kam hai, usko completely remove
        // karne mein sabse kam deletions lagenge.
        // - Sorting simply brings all the cheapest characters to delete towards
        // the beginning of the array.

        int freq[26] = {0};

        for (char ch = 0; ch < s.length(); ch++) {
            freq[s[ch] - 'a']++;
        }

        sort(freq, freq + 26);

        int ans = 0;

        for (int i = 0; i < 26 - k; i++) {
            ans = ans + freq[i];
        }

        return ans;
    }
};