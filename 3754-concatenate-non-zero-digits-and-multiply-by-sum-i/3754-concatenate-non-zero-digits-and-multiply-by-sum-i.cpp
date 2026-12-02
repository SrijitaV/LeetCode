class Solution {
public:
    long long sumAndMultiply(int n) {
        long long ans = 0;
        int sum = 0;

        string nums = to_string(n); // Convert integer to string

        // Traverse each digit of the string
        for (int i = 0; i < nums.length(); i++) {

            // Check if the current digit is non-zero
            if (nums[i] != '0') {

                // Append the non-zero digit to ans
                ans = ans * 10 + nums[i] - '0';

                // Add the current digit to sum
                sum = sum + nums[i] - '0';
            }
        }

        // Multiply the concatenated number by the sum of its digits
        ans = ans * sum;

        return ans;
    }
};