class Solution {
public:
    int bestClosingTime(string customers) {

        // --------- Approach 2: Optimized solution — O(1) space ---------

        // We can solve this problem without creating prefix or suffix arrays.

        // Initially, assume that the shop closes at hour 0. Therefore, the
        // initial penalty is the total number of Y characters.

        // Now, whenever we extend the closing time by one hour:
        // - If we encounter Y, decrease the penalty by 1.
        // -If we encounter N, increase the penalty by 1.

        int n = customers.size();

        int penalty = 0;

        for (int ch = 0; ch < n; ch++) {
            if (customers[ch] == 'Y') {
                penalty++;
            }
        }

        int minPenalty = penalty;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (customers[i] == 'Y') {
                penalty--;
            } else {
                penalty++;
            }

            if (penalty < minPenalty) {
                minPenalty = penalty;
                ans = i + 1;
            }
        }

        return ans; 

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