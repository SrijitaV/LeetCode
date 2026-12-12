class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        // Approach - Greedy             

        // Intution :

        // We have to replace exactly one element with a value between -100000
        // and 100000.

        // The hint tells us that the maximum product is:

        // Largest absolute value * Second largest absolute value * 100000

        // Why?

        // - We can replace one element with either 100000 or -100000.
        // - We want the other two elements to contribute the maximum possible
        // positive product.
        // - For that, we pick the two elements having the largest absolute
        // values.
        // - If their signs are different, we can choose the replacement value's
        // sign to make the final product positive.

        // Therefore, we just need to find the two largest absolute values in
        // the array.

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

        // Complexity Analysis
        // Let n be the length of the array nums.

        // Time complexity: O(n).
        // We traverse the array only once to find the two largest absolute values.

        // Space complexity: O(1).
        // We use only two variables (l1 and l2), irrespective of the array size.
    }
};