class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {

        // Approach:
        // Since the constraints are very low (1 <= nums.length <= 1000),
        // an O(n²) approach is acceptable and passes all the test cases.
        // We use two nested loops to generate all possible subarrays.
        // For every starting index i, we initialize both the minimum and
        // maximum values with nums[i]. Then, we extend the subarray using
        // the index j and update the minimum and maximum values at every
        // iteration. The range of each subarray is calculated by subtracting
        // its minimum value from its maximum value and added to the final
        // answer. This avoids traversing each subarray separately to find
        // its minimum and maximum values.

        int n = nums.size();

        // Store the sum of ranges of all subarrays
        long long ans = 0;

        // Fix the starting index of the subarray
        for (int i = 0; i < n; i++) {

            // Initialize minimum and maximum values
            int mini = nums[i];
            int maxi = nums[i];

            // Extend the subarray by moving the ending index
            for (int j = i; j < n; j++) {

                // Update the minimum element of the current subarray
                mini = min(mini, nums[j]);

                // Update the maximum element of the current subarray
                maxi = max(maxi, nums[j]);

                // Add the range of the current subarray to the answer
                ans += (maxi - mini);
            }
        }

        // Return the sum of all subarray ranges
        return ans;

        // Time Complexity: O(n²)
        // - Two nested loops are used to traverse all possible subarrays.

        // Space Complexity: O(1)
        // - Only a constant number of extra variables are used.
    }
};