
class Solution {
public:
    vector<int> simulateArray(vector<int>& nums, int k) {

        // INTUITION:

        // We need to simulate the given operations exactly k times.

        // The important thing is that all updates must happen simultaneously,
        // meaning while calculating the updated value of an index, we must
        // always compare its neighbours using the original array of the current
        // step.

        // 1. Run an outer loop for k steps.
        // 2. For every step, create a copy of the current nums array called
        // updated.
        // 3. Traverse every index and independently check the two conditions:
        //    - If the current element is greater than its left neighbour,
        //    increment it.
        //    - If the current element is less than or equal to its right
        //    neighbour, decrement it.
        // 4. Once all indices are processed, assign updated back to nums.
        // 5. Repeat until all k steps are completed and return nums.

        // Why do we need a separate updated array?

        // Because if we directly modify nums[i], then when processing the next
        // index, we might compare against an already modified neighbour. This
        // would violate the simultaneous update condition.

        // Run the simulation for exactly k steps
        for (int step = 0; step < k; step++) {

            // Create a copy of nums because all updates
            // in the current step must happen simultaneously
            vector<int> updated = nums;

            // Traverse each index and check its neighbours
            for (int i = 0; i < nums.size(); i++) {

                // If left neighbour exists and current element
                // is greater than the left neighbour, increment it
                if (i > 0 && nums[i] > nums[i - 1]) {
                    updated[i]++;
                }

                // If right neighbour exists and current element
                // is less than or equal to the right neighbour,
                // decrement it
                if (i < nums.size() - 1 && nums[i] <= nums[i + 1]) {
                    updated[i]--;
                }
            }

            // After completing one step, update nums
            // so that the next step uses the latest values
            nums = updated;
        }

        // Return the array after exactly k steps
        return nums;

        // COMPLEXITY ANALYSIS:

        // Let:
        // n = size of the array
        // k = number of simulation steps

        // Time Complexity: O(k * n)

        // - Outer loop runs k times.
        // - Inner loop traverses all n elements.
        // - Each element takes constant time, O(1), to check and update.

        // Therefore, total time complexity = O(k * n).

        // Space Complexity: O(n)

        // - We create an additional updated array of size n in every step.
        // - No other data structure proportional to input size is used.

        // Therefore, auxiliary space complexity = O(n).
    }
};
