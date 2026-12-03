class Solution {
public:
    vector<int> sortArrayByParity(vector<int>& nums) {

        // Approach: Two Pointers
        // - left searches for odd elements from the beginning.
        // - right searches for even elements from the end.
        // - Whenever we find an odd element on the left and an even element on
        // the right, we swap them.
        // - Continue until both pointers meet.

        // Key idea: Even numbers are moved to the left side and odd numbers to
        // the right side without using extra space.

        int n = nums.size();
        int left = 0, right = n - 1;

        // Traverse the array using two pointers
        while (left < right) {

            // If the left element is already even, move left forward
            if (nums[left] % 2 == 0) {
                left++;
            }

            // If the right element is odd, move right backward
            else if (nums[right] % 2 != 0) {
                right--;
            }

            // If left is odd and right is even, swap them
            else {
                swap(nums[left], nums[right]);
            }
        }

        // Return the modified array
        return nums;

        // Time Complexity: O(n)
        // - We use two pointers to traverse the array.
        // - Each pointer moves towards the other pointer.
        // - Every element is processed at most once.

        // Space Complexity: O(1)
        // - Sorting is done in-place.
        // - No extra data structure is used.
    }
};
