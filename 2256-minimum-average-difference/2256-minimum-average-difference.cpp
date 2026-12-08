
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {

        int n = nums.size();

        // Step 1: Create prefix sum array
        vector<long long> prefix(n);

        // Storing the first element in prefix array
        prefix[0] = nums[0];

        // Calculating prefix sum for remaining elements
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + nums[i];
        }

        // Step 2: Calculate total sum of the array
        // Last element of prefix array contains the total sum
        long long totalSum = prefix[n - 1];

        // Step 3: Find the minimum average difference
        long long minDiff = LLONG_MAX;
        int ans = 0;

        for (int i = 0; i < n; i++) {

            // Calculating sum of left and right subarrays
            long long leftSum = prefix[i];
            long long rightSum = totalSum - prefix[i];

            // Calculating average of left subarray
            long long leftAvg = leftSum / (i + 1);

            // Calculating average of right subarray
            // If no elements are present on the right side, average is 0
            long long rightAvg = 0;

            if (i != n - 1) {
                rightAvg = rightSum / (n - i - 1);
            }

            // Calculating absolute difference between both averages
            long long diff = abs(leftAvg - rightAvg);

            // Updating minimum difference and storing its index
            // Using < instead of <= ensures we get the smallest index in case
            // of a tie
            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        // Returning the index with minimum average difference
        return ans;

        // Time Complexity:
        // - Creating prefix sum array: O(n)
        // - Calculating total sum: O(1)
        // - Calculating average differences: O(n)
        // - Overall Time Complexity: O(n)

        // Space Complexity:
        // - Prefix sum array: O(n)
        // - Other variables: O(1)
        // - Overall Auxiliary Space Complexity: O(n)
    }
};

/*

*/
