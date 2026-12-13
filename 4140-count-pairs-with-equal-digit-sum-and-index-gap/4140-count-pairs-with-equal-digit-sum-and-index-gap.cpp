
class Solution {

    //   STEP-BY-STEP EXECUTION:
    //   1. Initialize a frequency map `mp` to track how many times each digit
    //   sum
    //      has appeared among the *eligible* `i` indices.
    //   2. Iterate `j` from `d` to `n - 1`. (We start at `d` because the
    //   smallest
    //      valid `j` that can have an `i` with `j - i >= d` is `j = d`, where
    //      `i = 0`).
    //   3. For the current `j`, the index `i = j - d` just became eligible.
    //      Calculate its digit sum and add it to our frequency map `mp`.
    //   4. Now, look at the current element `nums[j]`. How many eligible `i`'s
    //   in our
    //      map have the exact same digit sum as `nums[j]`?
    //      This count is exactly `mp[digitSum(nums[j])]`. Add this to `ans`.
    //   5. Repeat until the end of the array.

public:
    // Function to calculate the sum of digits of a number
    int digitSum(int n) {

        int sum = 0;

        // Extract the last digit using % 10 and add it to sum
        // Remove the last digit using / 10
        // Repeat until the number becomes 0

        while (n > 0) {
            sum = sum + n % 10;
            n = n / 10;
        }

        return sum;
    }

    long long countPairs(vector<int>& nums, int d) {

        int n = nums.size();

        // Store the frequency of each digit sum
        // Key   = digit sum
        // Value = number of previously eligible indices
        //        having that digit sum

        unordered_map<int, long long> mp;

        // Stores the total number of valid pairs
        // long long is used because the number of pairs can be large

        long long ans = 0;

        // j represents the second index of the pair (i, j)
        // We start from d because j - i must be >= d
        // The smallest possible first index is 0

        for (int j = d; j < n; j++) {

            // Find the newly eligible first index
            // Since j - i >= d, we get i <= j - d
            // As j increases, one new index becomes eligible

            int i = j - d;

            // Calculate the digit sum of the newly eligible index
            int sum = digitSum(nums[i]);

            // Add its digit sum to the frequency map
            // This means this index can now form valid pairs
            // with the current index and future eligible indices

            mp[sum]++;

            // Calculate the digit sum of the current element
            // This is the second element of the pair

            int currSum = digitSum(nums[j]);

            // Find how many previously eligible indices
            // have the same digit sum as the current element
            //
            // All these indices satisfy:
            // 1. i < j
            // 2. j - i >= d
            // 3. digitSum(nums[i]) == digitSum(nums[j])
            //
            // Therefore, all of them form valid pairs

            ans = ans + mp[currSum];
        }

        // Return the total number of valid pairs
        return ans;

        // Time Complexity: O(N * log10(M))
        //   - N is the number of elements in `nums` (specifically, the loop
        //   runs N - d times).
        //   - M is the maximum value in `nums`.
        //   - log10(M) represents the number of digits in M, which is the time
        //   taken by the `digitSum` function.
        //   - Since the maximum number of digits for a 32-bit integer is 10,
        //   this is effectively O(N) in practice.
        //
        // Space Complexity: O(1)
        //   - The `unordered_map` stores the frequency of digit sums.
        //   - The maximum possible digit sum for a 32-bit signed integer (max
        //   ~2 * 10^9) is 9 * 10 = 90.
        //   - Therefore, the map will store at most ~90 key-value pairs
        //   regardless of the input size N,
        //     making the auxiliary space complexity constant, O(1).
    }
};
