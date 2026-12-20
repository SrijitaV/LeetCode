class Solution {
public:
    int calculateScore(string word, string chars, vector<int>& limits) {
        int ch = 0;  // ye chars string k uppar ka pointer handle karega
        int ans = 0; // ye result hai program ka
        for (int i = 0; i < word.size(); i++) {
            for (int ch = 0; ch < chars.size(); ch++) {
                if (word[i] == chars[ch] && limits[ch] > 0) {
                    ans++;
                    limits[ch]--;
                    break;
                }
            }
        }
        return ans;
    }
};