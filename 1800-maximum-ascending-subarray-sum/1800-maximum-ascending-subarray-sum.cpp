// Modified Kadane's Algorithm

class Solution {
public:
    int maxAscendingSum(vector<int>& nums) {
        int sum = nums[0];
        int result = nums[0];
        for (int i = 1; i < nums.size(); i++) {

            // sum = max(nums[i], nums[i] + sum);
            // sum = (nums[i] > nums[i - 1]) ? sum + nums[i] : nums[i];
            if (nums[i] > nums[i - 1]) {
                sum = sum + nums[i];
            } else {
                sum = nums[i];
            }

            result = max(result, sum);
        }
        return result;
    }
};
