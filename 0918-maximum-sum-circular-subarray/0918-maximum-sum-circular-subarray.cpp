class Solution {
public:
    int maxSubarraySumCircular(vector<int>& nums) {

        // First element se saare variables initialise karenge
        int total = nums[0];

        int currMax = nums[0];
        int maxSum = nums[0];

        int currMin = nums[0];
        int minSum = nums[0];

        // Single traversal mein teeno calculations karenge
        for (int i = 1; i < nums.size(); i++) {

            // Step 1: Total sum calculate karenge
            total += nums[i];

            // Step 2: Maximum Kadane's Algorithm
            // Naya subarray start karein ya previous ko extend karein
            currMax = max(nums[i], nums[i] + currMax);

            // Overall maximum sum update karenge
            maxSum = max(maxSum, currMax);

            // Step 3: Minimum Kadane's Algorithm
            // Naya subarray start karein ya previous ko extend karein
            currMin = min(nums[i], nums[i] + currMin);

            // Overall minimum sum update karenge
            minSum = min(minSum, currMin);
        }

        // Agar saare elements negative hain toh
        // largest negative element return karenge
        // Kyunki empty subarray allowed nahi hai
        if (maxSum < 0) {
            return maxSum;
        }

        // Non-circular aur circular cases ko compare karenge
        return max(maxSum, total - minSum);

        // Time Complexity: O(n)
        // Sirf ek baar array traverse kar rahe hain

        // Auxiliary Space Complexity: O(1)
        // Sirf fixed number of variables use kiye hain
    }
};

/*

            int maxSubarraySumCircular(vector<int>& nums) {

                // Step 1: Poore array ka total sum calculate karenge
                // Iski zarurat circular subarray ka sum nikalne ke liye
   padegi int total = 0;

                for (int i = 0; i < nums.size(); i++) {
                    total += nums[i];
                }

                // Step 2: Maximum Kadane's Algorithm apply karenge
                // Non-circular maximum subarray sum nikalne ke liye

                // currMax: Current index par end hone wale
                // subarrays ka maximum sum
                int currMax = nums[0];

                // maxSum: Ab tak mila overall maximum subarray sum
                int maxSum = nums[0];

                // i = 1 se start karenge kyunki first element
                // ko already initialise kar chuke hain
                for (int i = 1; i < nums.size(); i++) {

                    // Har index par humare paas do choices hain:
                    // 1. Current element se naya subarray start karein
                    // 2. Previous subarray mein current element add karein
                    // Dono mein se maximum choose karenge
                    currMax = max(nums[i], nums[i] + currMax);

                    // Ab tak ka overall maximum sum update karenge
                    maxSum = max(maxSum, currMax);
                }

                // Step 3: All-negative array ka edge case handle karenge

                // Agar maxSum bhi negative hai, iska matlab
                // array ke saare elements negative hain

                // Aise case mein minimum subarray poora array hi hoga
                // Aur total - minSum = 0 aa jayega
                // Jo ek empty subarray ko represent karega
                // Lekin question mein empty subarray allowed nahi hai

                // Isliye directly maxSum return kar denge
                // Jo array ka largest (least negative) element hoga
                if (maxSum < 0) {
                    return maxSum;
                }

                // Step 4: Minimum Kadane's Algorithm apply karenge

                // Circular maximum sum nikalne ke liye hum
                // minimum sum wale contiguous subarray ko remove karenge

                // Intuition: Jitna minimum sum remove karenge,
                // utna hi maximum sum remaining elements ka milega

                // currMin: Current index par end hone wale
                // subarrays ka minimum sum
                int currMin = nums[0];

                // minSum: Ab tak mila overall minimum subarray sum
                int minSum = nums[0];

                for (int i = 1; i < nums.size(); i++) {

                    // Har index par phir se do choices hain:
                    // 1. Current element se naya subarray start karein
                    // 2. Previous subarray mein current element add karein
                    // Is baar dono mein se minimum choose karenge
                    currMin = min(nums[i], nums[i] + currMin);

                    // Ab tak ka overall minimum sum update karenge
                    minSum = min(minSum, currMin);
                }

                // Step 5: Dono possible cases ko compare karenge

                // Case 1: Non-circular maximum subarray sum = maxSum
                // Case 2: Circular subarray candidate = total - minSum

                // Dono mein se jo maximum hoga wahi final answer hoga
                int result = 0;
                result = max(maxSum, total - minSum);

                return result;

                // Time Complexity: O(n)
                // Total sum calculate karne mein O(n)
                // Maximum Kadane's Algorithm mein O(n)
                // Minimum Kadane's Algorithm mein O(n)
                // Teeno loops sequential hain, nested nahi hain
                // Therefore, O(n) + O(n) + O(n) = O(3n) = O(n)

                // Auxiliary Space Complexity: O(1)
                // Sirf fixed number of variables use kiye hain
                // Koi extra array ya data structure use nahi kiya hai
            }
*/