class Solution {
public:
    int firstMatchingIndex(string s) {
        int i = 0;
        int n = s.length();
        if (n == 1) {
            return 0;
        }
        while (i != n - 1) {
            if (s[i] == s[n - i - 1]) {
                return i;
            } else {
                i++;
            }
        }
        return -1;
    }
};