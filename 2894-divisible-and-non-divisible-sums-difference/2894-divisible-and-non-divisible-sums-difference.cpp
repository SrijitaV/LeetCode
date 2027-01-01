// --------------- optimized code -------------------------

class Solution {
public:
    int differenceOfSums(int n, int m) {

        // Calculate the sum of the first n natural numbers
        int total = n * (n + 1) / 2;

        // Find the count of numbers divisible by m
        int k = n / m;

        // Calculate the sum of all multiples of m
        int num2 = m * k * (k + 1) / 2;

        // Subtract twice the sum of divisible numbers
        // to obtain the required difference
        return total - 2 * num2;

        // Time Complexity: O(1)
        // Only a fixed number of arithmetic operations
        // are performed irrespective of the value of n.

        // Space Complexity: O(1)
        // Only a fixed number of integer variables
        // are used irrespective of the input size.
    }
};

// --------------------- my code -----------------------------

// class Solution {
// public:
//     int differenceOfSums(int n, int m) {

//         // Initialize two variables to store the sums
//         int num1 = 0, num2 = 0;

//         // Traverse all integers from 1 to n (inclusive)
//         for (int i = 1; i <= n; i++) {

//             // Check if the current number is not divisible by m
//             if (i % m != 0) {

//                 // Add non-divisible numbers to num1
//                 num1 += i;

//             } else {

//                 // Add divisible numbers to num2
//                 num2 += i;
//             }
//         }

//         // Return the difference between the two sums
//         return num1 - num2;

//         // Time Complexity: O(n)
//         // The loop runs n times.
//         // Each iteration performs constant-time operations
//         // such as modulo, comparison and addition.
//         // Therefore, total time complexity is O(n).

//         // Space Complexity: O(1)
//         // Only a fixed number of integer variables are used.
//         // No additional data structure is required.
//         // Memory usage remains constant irrespective of n.
//     }
// };