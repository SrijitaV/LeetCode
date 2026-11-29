class Solution {
public:
    int countValidStrings(int n, int k) {
        int ts = k;     // 26 counter
        int tf = n - k; // 25 counter

        const int MOD = 1e9 + 7; // modulo 

        long long temp = 1;

        while (ts != 0) {
            temp = (temp * 26) % MOD;
            ts--;
        }

        while (tf != 0) {
            temp = (temp * 25) % MOD;
            tf--;
        }

        int ans = (int)(temp % MOD);

        return ans;
    }
};