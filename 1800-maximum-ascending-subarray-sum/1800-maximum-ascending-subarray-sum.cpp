// Modified Kadane's Algorithm

class Solution {
public:
    int maxAscendingSum(vector<int>& nums) {

        // Initialize the current sum with the first element.
        int sum = nums[0];

        // Store the maximum ascending subarray sum found so far.
        int result = nums[0];

        // Traverse the array starting from the second element.
        for (int i = 1; i < nums.size(); i++) {

            // sum = max(nums[i], nums[i] + sum);
            // sum = (nums[i] > nums[i - 1]) ? sum + nums[i] : nums[i];

            // Check if the ascending sequence continues.
            if (nums[i] > nums[i - 1]) {

                // Extend the current subarray by adding the current element.
                sum = sum + nums[i];

            } else {

                // The ascending sequence breaks.
                // Start a new subarray from the current element.
                sum = nums[i];
            }

            // Update the maximum sum found so far.
            result = max(result, sum);
        }

        // Return the maximum ascending subarray sum.
        return result;
    }
};

// Time Complexity: O(n)
// We traverse the array only once.

// Space Complexity: O(1)
// We use a constant number of extra variables.

// Optimization: Already optimal.
// Further asymptotic optimization is not possible.