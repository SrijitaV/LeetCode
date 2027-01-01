// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {

        // Initialize the search range from version 1 to n
        int left = 1;
        int right = n;

        // Continue searching until both pointers meet
        while (left < right) {

            // Calculate the middle version while avoiding integer overflow
            int mid = left + (right - left) / 2;

            // Check whether the middle version is bad
            if (isBadVersion(mid)) {

                // The current version might be the first bad version
                // Therefore, keep mid in the search range
                // and search for an earlier bad version
                right = mid;

            } else {

                // The current version and all previous versions are good
                // Therefore, search only in the right half
                left = mid + 1;
            }
        }

        // Both pointers now point to the first bad version
        return left;

        // Time Complexity: O(log n)
        // The search space is reduced to approximately half
        // in every iteration.
        // Each iteration makes one call to isBadVersion().
        // Therefore, the total number of API calls is O(log n).

        // Space Complexity: O(1)
        // Only three integer variables are used: left, right and mid.
        // No additional data structure or recursion stack is required.

        // Auxiliary Space Complexity: O(1)
    }
};