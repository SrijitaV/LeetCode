class Solution {
public:
    int maxSubarraySumCircular(vector<int>& nums) {

        int total = 0;
        for (int i = 0; i < nums.size(); i++) {
            total += nums[i];
        }

        int currMax = nums[0];
        int maxSum = nums[0];
        for (int i = 1; i < nums.size(); i++) {
            currMax = max(nums[i], nums[i] + currMax);
            maxSum = max(maxSum, currMax);
        }

        if (maxSum < 0) {
            return maxSum;
        }

        int currMin = nums[0];
        int minSum = nums[0];
        for (int i = 1; i < nums.size(); i++) {
            currMin = min(nums[i], nums[i] + currMin);
            minSum = min(minSum, currMin);
        }

        int result = 0;
        result = max(maxSum, total - minSum);
        return result;
    }
};