
class Solution {
public:
    int longestSubarray(vector<int>& nums) {

        // simple appraoch idea

        // I use a greedy approach with two pointers. First, I identify the
        // maximal non-decreasing subarrays in the given array.

        // For every subarray, I consider two possibilities. First, I try to
        // extend its length by one using the allowed replacement. Second, I
        // check whether I can merge the previous and current non-decreasing
        // subarrays by replacing one element at their boundary.

        // I maintain the previous subarray's length and update the maximum
        // answer accordingly.

        // Since every element is traversed only once and I use constant extra
        // variables, the time complexity is O(n) and space complexity is O(1).

        int n = nums.size();

        // Previous non-decreasing subarray ki length store karenge
        int prev_subarray_len = 0;

        // Current subarray ka starting index
        int i = 0;

        // Minimum answer 1 hoga kyunki array mein at least 1 element hai
        int result = 1;

        while (i < n) {

            // Current non-decreasing subarray ka ending index
            int j = i;

            // Jab tak next element current element se bada ya equal hai,
            // tab tak current subarray ko extend karte rahenge
            while (j + 1 < n && nums[j] <= nums[j + 1]) {
                j++;
            }

            // Current non-decreasing subarray ki length
            int len = j - i + 1;

            // CASE 1: Ek element replace karke length ko +1 kar sakte hain
            // Example: [1,2,3] -> [1,2,3,3]
            // Lekin answer array ki total length se bada nahi ho sakta
            result = max(result, min(len + 1, n));

            // CASE 2: Previous aur current subarray ko merge karne ki
            // possibility check karenge
            if (i >= 2) {

                // Check kar rahe hain ki previous subarray ke
                // second-last element aur current subarray ke
                // first element ke beech connection possible hai ya nahi
                bool change_left = (nums[i - 2] <= nums[i]);

                // Check kar rahe hain ki previous subarray ke
                // last element aur current subarray ke
                // second element ke beech connection possible hai ya nahi
                bool change_curr = (i + 1 < n) && (nums[i - 1] <= nums[i + 1]);

                // Agar in dono mein se koi bhi condition true hai,
                // toh ek element replace karke dono subarrays merge
                // kar sakte hain
                if (change_left || change_curr) {
                    result = max(result, prev_subarray_len + len);
                }
            }

            // Current subarray ki length ko next iteration ke liye
            // previous subarray ki length bana denge
            prev_subarray_len = len;

            // Current subarray ke baad se next subarray start karenge
            i = j + 1;
        }

        return result;

        // Time Complexity - O(n) ~ Har element maximum ek baar traverse hota
        // hai.
        // Space Complexity - O(1) ~ Sirf kuch variables use kiye hain.
    }
};
