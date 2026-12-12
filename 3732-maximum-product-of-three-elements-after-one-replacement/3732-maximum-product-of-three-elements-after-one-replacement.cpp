class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long l1 = 0;
        long long l2 = 0;

        for (int i = 0; i < nums.size(); i++) {
            long long temp = abs(nums[i]);

            if (temp > l1) {
                l2 = l1;
                l1 = temp;
            } else if (temp > l2) {
                l2 = temp;
            }
        }

        return l1 * l2 * 100000LL;
    }
};