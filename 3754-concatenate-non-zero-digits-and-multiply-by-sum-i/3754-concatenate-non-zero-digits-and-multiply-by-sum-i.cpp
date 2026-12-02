class Solution {
public:
    long long sumAndMultiply(int n) {

        // Intuition:
        // - Convert the given integer n into a string using to_string() so that
        // we can traverse each digit individually.
        // - Iterate through the string and check whether the current character
        // is a non-zero digit.
        // - If the digit is non-zero:
        //     - Append it to ans by multiplying ans by 10 and adding the
        //     current digit.
        //     - Add the current digit to sum.
        // - After traversing all the digits, multiply ans by sum and return the
        // result.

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

        // Time Complexity: O(log n)
        // - Converting an integer into a string takes O(log n).
        // - Traversing the string also takes O(log n), where log n represents
        // the number of digits in n.

        // Space Complexity: O(log n)
        // - We store the integer as a string, which requires O(log n)
        // additional space.
    }
};