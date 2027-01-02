class Solution {
public:
    int secondHighest(string s) {
        int ans = -1;
        set<int> num;
        for (int i = 0; i < s.length(); i++) {
            if (s[i] >= '0' && s[i] <= '9') {
                num.insert(s[i] - '0');
            }
        }
        if (num.size() < 2) {
            return -1;
        }
        ans = *next(num.rbegin());
        return ans;
    }
};