class Solution {
public:
    double extremumRatioSum(vector<int>& nums) {

        // Array ka size nikal rahe hain
        int n = nums.size();

        // Saare subarrays ke ratios ka sum store karenge
        // Double liya hai kyunki answer decimal mein bhi ho sakta hai
        double ans = 0.0;

        // Outer loop subarray ka starting index fix karega
        for (int i = 0; i < n; i++) {

            // Initially pehle element ko hi maximum aur minimum maan lenge
            int mx = nums[i];
            int mn = nums[i];

            // Inner loop subarray ka ending index decide karega
            // j ko i se start karenge taaki single element subarray bhi include
            // ho
            for (int j = i; j < n; j++) {

                // Current subarray ka maximum element update karenge
                mx = max(mx, nums[j]);

                // Current subarray ka minimum element update karenge
                mn = min(mn, nums[j]);

                // Maximum ko minimum se divide karke answer mein add karenge
                // (double) type casting ki hai taaki decimal value lose na ho
                ans = ans + (double)mx / mn;
            }
        }

        // Saare subarrays ke extremum ratios ka total sum return karenge
        return ans;

        // Time Complexity: O(n^2)
        // Kyunki do nested loops ki help se saare possible subarrays traverse
        // kar rahe hain.

        // Space Complexity: O(1)
        // Kyunki hum sirf kuch extra variables use kar rahe hain,
        // koi extra array ya data structure use nahi kar rahe hain.
    }
};