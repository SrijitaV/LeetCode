class Solution {
public:
    long long appealSum(string s) {

        long long n = s.size();

        long long total = n * (n + 1) / 2;

        long long ans = 0;

        for (char ch = 'a'; ch <= 'z'; ch++) {

            long long length = 0;

            long long without = 0;

            for (int i = 0; i < n; i++) {

                if (s[i] != ch) {
                    length++;
                }
                else {
                    without += length * (length + 1) / 2;

                    length = 0;
                }
            }

            // Handle the remaining segment
            without += length * (length + 1) / 2;

            // Complementary counting
            ans += total - without;
        }

        return ans;
    }
};