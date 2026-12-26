class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {

        // Intuition
        // - Sort the vector to bring identical elements together.
        // - Every pair of identical bulbs cancels out.
        // - Remove consecutive identical pairs.
        // - Return the remaining elements.

        sort(bulbs.begin(), bulbs.end());
        for (int i = 0; i + 1 < bulbs.size();) {
            if (bulbs[i] == bulbs[i + 1]) {

                // bulbs.erase(bulbs.begin() + i);
                // bulbs.erase(bulbs.begin() + i);

                // ek saath hatane k liye
                bulbs.erase(bulbs.begin() + i, bulbs.begin() + i + 2);
            } else {
                i++;
            }
        }
        return bulbs;

        /*
Time Complexity:
----------------
Sorting                          : O(n log n)
Comparisons                      : O(n)
Single pair deletion             : O(n)
Maximum number of pair deletions : O(n)
Repeated deletions               : O(n²)

TC = O(n log n) + O(n²)

Overall TC = O(n²)


Space Complexity:
-----------------
No additional vector used for processing.
Typical std::sort recursion stack takes O(log n).

Auxiliary SC = O(log n)

Including returned output = O(n)
*/
    }
};