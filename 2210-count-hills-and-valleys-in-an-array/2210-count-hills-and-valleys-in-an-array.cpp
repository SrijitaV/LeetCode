class Solution {
public:
    int countHillValley(vector<int>& nums) {

        // Store the total number of hills and valleys.
        int ans = 0;

        // Store the previous distinct value for comparison.
        // Initially, the first element acts as the left neighbour.
        int prev = nums[0];

        // Traverse from the second element to the second-last element.
        // The first and last elements cannot form a hill or valley
        // because they do not have neighbours on both sides.
        for (int i = 1; i < nums.size() - 1; i++) {

            // If the current element is equal to the next element,
            // skip this iteration without updating prev.
            // This allows us to treat consecutive equal elements
            // as a single group and evaluate only its last element.
            if (nums[i] == nums[i + 1]) {
                continue;
            }

            // A hill is formed when the current element is greater
            // than both its closest non-equal neighbours.
            //
            // A valley is formed when the current element is smaller
            // than both its closest non-equal neighbours.
            if ((nums[i] > prev && nums[i] > nums[i + 1]) ||
                (nums[i] < prev && nums[i] < nums[i + 1])) {

                // Increment the count if a hill or valley is found.
                ans++;
            }

            // Update prev for the next distinct group.
            // This must be done even if the current element
            // is neither a hill nor a valley.
            prev = nums[i];
        }

        // Return the total number of hills and valleys.
        return ans;

        // Time Complexity: O(n)
        // The array is traversed only once.
        // Each iteration performs a constant number of operations.
        // Therefore, the overall time complexity is O(n).

        // Space Complexity: O(1)
        // Only a constant number of integer variables are used.
        // No additional data structure is required.
        // The original array remains unchanged.
    }
};

/*
Approach 1: Direct Neighbour Comparison (Initial Approach)

1. Initialise a variable ans = 0 to count hills and valleys.

2. Traverse the array from index 1 to n - 2, excluding
   the first and last elements.

3. For every element, check the following conditions:

   Hill:
   nums[i] > nums[i - 1] && nums[i] > nums[i + 1]

   Valley:
   nums[i] < nums[i - 1] && nums[i] < nums[i + 1]

4. Increment ans whenever either condition is satisfied.

5. Return ans.

Problem with this approach:

- It fails when consecutive equal elements are present.
- The question requires comparison with the closest
  non-equal neighbours on both sides.

Example:
nums = [2, 4, 1, 1, 6, 5]

Expected Answer = 3
Obtained Answer = 2

The consecutive 1s form a valley, but neither of them
satisfies the strict comparison with immediate neighbours.

*/

/*

Approach 2: Removing Consecutive Duplicates (Better Approach)

1. Create an additional vector to store elements after
   removing consecutive duplicates.

2. Insert the first element into the new vector.

3. Traverse the original array and insert an element
   only when it differs from the previously inserted element.

4. This converts:

   [2, 4, 1, 1, 6, 5]
   into
   [2, 4, 1, 6, 5]

5. Apply the original hill and valley comparison logic
   on the new vector.

6. Return the total count.

Time Complexity: O(n)
Space Complexity: O(n)

Scope for Optimisation:

Instead of physically removing consecutive duplicates
using an additional vector, we can logically skip them
while traversing the original array.

*/

/*

Approach 3: Skipping Duplicates and Maintaining the
            Previous Distinct Element (Optimal Approach)

1. Initialise ans = 0 to store the total count.

2. Initialise prev = nums[0] to maintain the previous
   distinct value for comparison.

3. Traverse the array from index 1 to n - 2.

4. If nums[i] == nums[i + 1], skip the current iteration
   using continue without updating prev.

5. This ensures that consecutive equal elements are
   evaluated only once, at the end of their group.

6. Compare the current element with prev and nums[i + 1].

7. Check for a hill:

   nums[i] > prev && nums[i] > nums[i + 1]

8. Check for a valley:

   nums[i] < prev && nums[i] < nums[i + 1]

9. If either condition is satisfied, increment ans.

10. Update prev = nums[i] after performing the comparison,
    regardless of whether a hill or valley was found.

11. Repeat until the traversal is complete.

12. Return ans.

Time Complexity: O(n)
Space Complexity: O(1)

Key Observation:

Consecutive equal elements can be treated as a single
element without actually removing them from the array.

By skipping duplicates and maintaining the previous
distinct value, we can eliminate the need for an
additional vector.
*/