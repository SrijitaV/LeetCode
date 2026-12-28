class Solution {
public:
    int maximumSum(vector<int>& arr) {

        // Bina koi element delete kiye maximum subarray sum
        int no_delete = arr[0];

        // Ek element delete karne ke baad maximum subarray sum
        // Initially first element ko delete maan kar 0 rakha hai.
        // Final answer, arr[0] se initialize kiya hai
        // Kyunki empty subarray allowed nahi hai
        int one_delete = 0;

        // This ensures that all-negative arrays and single-element arrays are
        // handled correctly.
        int ans = arr[0];

        for (int i = 1; i < arr.size(); i++) {

            // CASE 1: Ek element delete karna hai
            // Option 1: Current element delete kardo,
            //           toh previous noDelete sum hi rahega
            // Option 2: Pehle hi koi element delete kar chuke hain,
            //           toh current element ko add kardo
            one_delete = max(no_delete, one_delete + arr[i]);

            // CASE 2: Koi element delete nahi karna (Normal Kadane)
            // Option 1: Current element se naya subarray start karo
            // Option 2: Previous subarray ko extend karo
            no_delete = max(arr[i], no_delete + arr[i]);

            // Deletion optional hai, isliye dono cases ka
            // maximum lekar final answer update karo
            ans = max(ans, max(no_delete, one_delete));

            // Why are we updating oneDelete before noDelete?

            // While calculating oneDelete, we need the previous iteration's
            // noDelete value.

            // If we update noDelete first, we might accidentally include the
            // current element even when we intend to delete it.

            // Alternatively, you can use a temporary variable to make i
        }

        return ans;

        // Time Complexity: O(n)
        // Space Complexity: O(1)
    }
};

/*
========================================================
1. RECALL NORMAL KADANE'S ALGORITHM
========================================================

At every index, we have two choices:

1. Start a new subarray from the current element.
2. Extend the previous subarray by including the current element.

    currSum = max(arr[i], currSum + arr[i]);
    maxSum = max(maxSum, currSum);

But here, we have an additional power.
We can delete at most one element.


========================================================
2. HOW TO MODIFY KADANE'S ALGORITHM?
========================================================

Instead of maintaining one variable currSum,
we will maintain two variables.

1. noDelete
   Maximum subarray sum ending at the current index
   without any deletion.

2. oneDelete
   Maximum sum up to the current index with exactly
   one deletion in the chosen subarray ending here.

3. ans
   Maximum valid sum found so far.

We are essentially running two versions of
Kadane's Algorithm simultaneously.


========================================================
3. BUILDING THE LOGIC
========================================================

--------------------------------------------------------
CASE 1: NO DELETION
--------------------------------------------------------

This is simply normal Kadane's Algorithm.

    noDelete = max(arr[i], noDelete + arr[i]);

Two possibilities:

1. Start fresh.
2. Continue the previous subarray.


--------------------------------------------------------
CASE 2: EXACTLY ONE DELETION
--------------------------------------------------------

Here again, we have two possibilities.


OPTION A: Delete the current element
-------------------------------------

Suppose:

    arr = [1, 2, -5, 4]
                  ↑

We are currently at -5.

If we delete -5, our sum remains the previous
noDelete value.

    Option A = noDelete;


OPTION B: We have already deleted an element previously
-------------------------------------------------------

Suppose:

    arr = [1, 2, -5, 4]
                     ↑

We have already deleted -5.
Now we simply add 4 to our previous oneDelete sum.

    Option B = oneDelete + arr[i];


Taking the maximum of both:

    oneDelete = max(noDelete, oneDelete + arr[i]);


--------------------------------------------------------
CASE 3: UPDATE THE FINAL ANSWER
--------------------------------------------------------

Since deletion is optional, we consider both possibilities.

    ans = max(ans, max(noDelete, oneDelete));

*/