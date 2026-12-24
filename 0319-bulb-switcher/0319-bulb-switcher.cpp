class Solution {
public:
    int bulbSwitch(int n) {
        return sqrt(n);
        // find the largest perfect square less than or equal to n
    }
};

/*

    // Brute Force — Simulation

    // Approach: Create an array of n bulbs initially set to OFF. Simulate every
    // round by toggling all bulbs whose positions are multiples of the current
    // round number. Finally, count the bulbs that remain ON.

    int bulbSwitch(int n) {
        vector<bool> bulbs(n + 1, false);

        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j += i) {
                bulbs[j] = !bulbs[j];
            }
        }

        int count = 0;

        for (int i = 1; i <= n; i++) {
            if (bulbs[i]) {
                count++;
            }
        }

        return count;
    }
};

- Time Complexity:O(n log n)
- Space Complexity:O(n)

*/

/*

// Better Approach — Finding the Largest Perfect Square (My First Accepted
Solution)

// Approach: Traverse backwards from n to 1 and check whether each number is a
perfect square. As soon as the first perfect square is encountered, return its
square root.

class Solution {
private:
    int find_num(int n) {
        for (int i = n; i >= 1; i--) {
            int root = sqrt(i);

            if (root * root == i) {
                return root;
            }
        }
        return n;
    }

public:
    int bulbSwitch(int n) {
        if (n == 0 || n == 1) {
            return n;
        }

        // Find the largest perfect square less than or equal to n
        int ans = find_num(n);

        return ans;
    }
};

- Time Complexity: O(√n) — Worst case
- Space Complexity: O(1)
*/