class Solution {
public:
    long long extremumRatioSum(vector<int>& nums) {
        // Approach — Counting Consecutive Equal Elements
        // - Since mn <= mx, the integer division mn / mx can only result in 0
        // or 1. 
        // - A subarray contributes 1 only when all its elements are equal.
        // - Initialize count = 1 and ans = 1.
        // - Traverse the array starting from index 1.
        // - If the current element equals the previous element, increment
        // count. Otherwise, reset count to 1.
        // - Add count to ans at every iteration, as it represents the number of
        // valid subarrays ending at the current index.
        // - Return ans.
        
        int n = nums.size();
        long long ans = 1;
        int count = 1;

        for (int i = 1; i < n; i++) {
            if (nums[i] == nums[i - 1]) {
                count++;
            } else {
                count = 1;
            }
            ans = ans + count;
        }
        return ans;

        // Time Complexity — O(n)
        // The array is traversed only once, and each iteration performs
        // constant-time operations.
        // Space Complexity — O(1)
        // Only a fixed number of variables are used, irrespective of the input
        // size.
    }
};