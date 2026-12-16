class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        int prev_subarray_len = 0;
        int i = 0;

        int result = 1;

        while (i < n) {
            int j = i;

            while (j + 1 < n && nums[j] <= nums[j + 1]) {
                j++;
            }

            int len = j - i + 1;

            // case 1 - increase by +1
            result = max(result, min(len + 1, n));

            // case 2 - explore merging
            if (i >= 2) {
                bool change_left = (nums[i - 2] <= nums[i]);

                bool change_curr = (i + 1 < n) && (nums[i - 1] <= nums[i + 1]);

                if (change_left || change_curr) {
                    result = max(result, prev_subarray_len + len);
                }
            }

            prev_subarray_len = len;
            i = j + 1;
        }
        return result;
    }
};