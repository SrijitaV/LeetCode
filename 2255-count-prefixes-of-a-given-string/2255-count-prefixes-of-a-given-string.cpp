class Solution {
public:
    int countPrefixes(vector<string>& words, string s) {

        // approach - using compare

        int ans = 0;

        for (int i = 0; i < words.size(); i++) {

            // compare(starting_index, length, string_to_compare)

            // Current word ki jitni length hai, utne characters
            // s ke starting se directly compare karo.
            // Agar dono equal hain toh compare() 0 return karega.
            // Koi temporary substring create nahi hogi.

            if (s.compare(0, words[i].size(), words[i]) == 0) {
                ans++;
            }
        }

        return ans;

        // Time Complexity: O(N × M)
        // Auxiliary Space Complexity: O(1)

        // N = Number of words
        // M = Maximum word length

        //  ----------------------------------------------------------

        //     // approach - using substr
        //     // Iterate through every word in the vector. For each word,
        //     extract a
        //     // substring from the beginning of s having the same length as
        //     the
        //     // current word, or as many characters as are available. If the
        //     // extracted substring and the current word are equal, increment
        //     the
        //     // answer. Finally, return the total count.

        //     int ans = 0;
        //     for (int i = 0; i < words.size(); i++) {

        //         // Agar s string ke starting se utne characters nikalun jitni
        //         mere current word ki length hai, aur woh nikale hue
        //         characters mere current word ke barabar hain, toh iska matlab
        //         current word s ka prefix hai. Isliye ans++ kar do. if
        //         (s.substr(0, words[i].size()) == words[i]) {
        //             // substr() kya kar raha hai?
        //             // s.substr(0, words[i].size())
        //             // - 0 → starting index
        //             // - words[i].size() → kitne characters extract karne
        //             hain
        //             // substr() available characters tak hi extract karta
        //             hai.

        //             ans++;
        //         }
        //     }
        //     return ans;

        //     // Time Complexity: O(N × M)
        //     // Space Complexity: O(M)
        //     // Where N = number of words and M = maximum word length.
    }
};