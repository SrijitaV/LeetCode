class Solution {
public:
    long long sumAndMultiply(int n) {
        long long ans = 0;
        int sum = 0;
        string nums = to_string(n); // int to string
        for (int i = 0; i < nums.length(); i++) {
            if (nums[i] != '0') {
                ans = ans * 10 + nums[i] - '0';
                sum = sum + nums[i] - '0';
            }
        }
        ans = ans * sum;

        return ans;
    }
};