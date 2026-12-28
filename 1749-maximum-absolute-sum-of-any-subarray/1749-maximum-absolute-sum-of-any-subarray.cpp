// jai shree ram

class Solution {
public:
    int maxAbsoluteSum(vector<int>& nums) {

        // Kadane's Approach

        // Why are we using Kadane's Algorithm?
        // - Since we are required to find the maximum absolute sum of a
        // contiguous subarray, we can use a modified version of Kadane's
        // Algorithm.
        // - At every index, we have two choices.
        // 1. Start a new subarray from the current element.
        // 2. Extend the previous subarray by including the current element.

        // Stores the maximum absolute subarray sum
        int result = 0;
// Why initialise result with 0?
// - Absolute values are always non-negative.
// - The problem allows an empty subarray whose sum is 0.
// - Hence, 0 is the smallest possible answer.

        // Stores the maximum subarray sum ending at the current index
        int maxSum = 0;

        // Stores the minimum subarray sum ending at the current index
        int minSum = 0;

        // Why are we maintaining two sums?
        // - An absolute value converts a negative number into its positive
        // magnitude.
        // - Therefore, the maximum absolute subarray sum can come from either
        // the maximum subarray sum or the minimum subarray sum.
        // - Hence, we maintain two variables.
        //  maxSum — To track the maximum subarray sum ending at the current
        //  index. minSum — To track the minimum subarray sum ending at the
        //  current index.
        // - We essentially run maximum and minimum Kadane's Algorithm
        // simultaneously.
        // - Incorrect approach —> Taking absolute value in between
        // - Correct approach —> Preserving the original sign
        // Therefore, we preserve the original signs of both running sums and
        // calculate their absolute values only while updating the result.

        for (int i = 0; i < nums.size(); i++) {

            // Either start a new subarray or extend the previous
            // subarray, whichever gives the maximum sum
            maxSum = max(nums[i], maxSum + nums[i]);

            // Either start a new subarray or extend the previous
            // subarray, whichever gives the minimum sum
            minSum = min(nums[i], minSum + nums[i]);

            // Compare the absolute values of both sums
            // and update the overall result
            result = max(result, max(abs(maxSum), abs(minSum)));
        }

        return result;

        // Time Complexity: O(n)
        // We traverse the array only once and perform
        // constant time operations at each index.

        // Space Complexity: O(1)
        // We use only three extra variables irrespective
        // of the size of the input array.
    }
};