class Solution {
public:
    int maxProduct(vector<int>& nums) {

        // Initialize all variables with the first element
        int result = nums[0];
        int min_product = nums[0];
        int max_product = nums[0];

        for (int i = 1; i < nums.size(); i++) {

            // Negative number reverses the order of min and max
            // Hence, swap them before multiplication
            if (nums[i] < 0) {
                swap(min_product, max_product);
            }

            // Start a new subarray or extend the previous minimum product
            min_product = min(nums[i], nums[i] * min_product);

            // Start a new subarray or extend the previous maximum product
            max_product = max(nums[i], nums[i] * max_product);

            // Update the overall maximum product found so far
            result = max(max(min_product, max_product), result);
            // result = max(max_product, result);
        }

        return result;
    }
};

/*
Approach: Modified Kadane's Algorithm

Intuition:
- Maintain both minimum and maximum products.
- A negative number can turn the minimum product into the maximum.
- Swap min_product and max_product whenever a negative number occurs.
- Zero automatically resets both products to zero.

Time Complexity: O(n)
- Single traversal of the array.

Space Complexity: O(1)
- Only a constant number of variables are used.
*/