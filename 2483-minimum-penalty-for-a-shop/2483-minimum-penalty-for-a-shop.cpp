class Solution {
public:
    int bestClosingTime(string customers) {

        // --------- Approach 2: Optimized solution — O(1) space ---------

        // Intuition:
        // We can solve this problem without creating any prefix
        // or suffix sum arrays by maintaining a running penalty.

        // According to the question, a penalty occurs when:
        // 1. The shop is OPEN and no customers arrive ('N').
        // 2. The shop is CLOSED and customers arrive ('Y').

        int n = customers.size();
        int penalty = 0;

        // Step 1: Calculate the initial penalty.

        // Initially, assume that we close the shop at hour 0.
        // This means that the shop remains closed for the entire day.

        // Therefore, every occurrence of 'Y' will contribute
        // a penalty of 1 because customers arrive when the shop
        // is closed.

        for (int i = 0; i < n; i++) {
            if (customers[i] == 'Y') {
                penalty++;
            }
        }

        // Initially, the minimum penalty is the penalty obtained
        // by closing the shop at hour 0.

        int minPenalty = penalty;
        int ans = 0;

        // Step 2: Explore every possible closing hour.

        // Instead of calculating the entire penalty again for
        // every closing hour, we simply update the previous penalty
        // by extending the shop's opening duration by one hour.

        for (int i = 0; i < n; i++) {

            // Case 1: If the current character is 'Y',
            // customers arrive during this hour.

            // Previously, the shop was closed during this hour,
            // which contributed a penalty of 1.

            // Now, since we are keeping the shop open during
            // this hour, that penalty is removed.

            if (customers[i] == 'Y') {
                penalty--;
            }

            // Case 2: If the current character is 'N',
            // no customers arrive during this hour.

            // Previously, the shop was closed during this hour,
            // so there was no penalty.

            // Now, since we are keeping the shop open even though
            // no customers arrive, we incur an additional penalty.

            else {
                penalty++;
            }

            // Step 3: Check whether the current closing hour
            // gives us a better (smaller) penalty.

            // We use strictly less than (<) instead of (<=)
            // because the question asks for the EARLIEST closing
            // hour in case multiple hours have the same penalty.

            if (penalty < minPenalty) {
                minPenalty = penalty;

                // Why i + 1 instead of i?
                // Because we have already kept the shop open
                // during the ith hour.
                // Therefore, the shop will close at hour i + 1.

                ans = i + 1;
            }
        }

        // Return the earliest closing hour at which
        // the shop incurs the minimum possible penalty.

        return ans;

        // ---------------- Complexity Analysis ----------------

        // Time Complexity: O(N)
        // First traversal: Count the total number of 'Y' -> O(N)
        // Second traversal: Update the running penalty -> O(N)
        // Overall: O(N) + O(N) = O(2N) = O(N)

        // Auxiliary Space Complexity: O(1)
        // We are only using a few integer variables.
        // No additional prefix or suffix arrays are required.

        // ---------------------------------------------------------------

        // // ------------- Approach 1: Prefix Sum + Suffix Sum -------------

        // int n = customers.size();

        // // We create two arrays:
        // // - prefix[i]: Number of N characters before index i.
        // // - suffix[i]: Number of Y characters from index i onwards.
        // // Both arrays will have a size of n + 1, because the shop can close
        // at
        // // any hour from 0 to n.
        // vector<int> prefix(n + 1, 0);
        // vector<int> suffix(n + 1, 0);

        // // Prefix count of N
        // // We increment the prefix sum whenever we encounter an N, because
        // // keeping the shop open when there are no customers incurs a
        // penalty. for (int i = 0; i < n; i++) {
        //     prefix[i + 1] = prefix[i];

        //     if (customers[i] == 'N') {
        //         prefix[i + 1]++;
        //     }
        // }

        // // Suffix count of Y
        // // We increment the suffix sum whenever we encounter a Y, because
        // // keeping the shop closed when customers arrive incurs a penalty.
        // for (int i = n - 1; i >= 0; i--) {
        //     suffix[i] = suffix[i + 1];

        //     if (customers[i] == 'Y') {
        //         suffix[i]++;
        //     }
        // }

        // // Calculate the minimum penalty
        // int minPenalty = INT_MAX;
        // int ans = 0;

        // // Find earliest hour with minimum penalty
        // for (int i = 0; i <= n; i++) {
        //     int penalty = prefix[i] + suffix[i];

        //     if (penalty < minPenalty) {
        //         minPenalty = penalty;
        //         ans = i;
        //     }
        // }

        // return ans;

        // // Time complexity	O(N)
        // // Space complexity	O(N)
    }
};