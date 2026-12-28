// jai shree ram

class Solution {
public:
    int maxAbsoluteSum(vector<int>& nums) {

        int result = 0;
        int maxsum = 0;
        int minsum = 0;

        for (int i = 0; i < nums.size(); i++) {
            maxsum = max(nums[i], maxsum + nums[i]);
            minsum = min(nums[i], minsum + nums[i]);
            result = max(result, max(abs(maxsum), abs(minsum)));
        }

        return result;
    }
};