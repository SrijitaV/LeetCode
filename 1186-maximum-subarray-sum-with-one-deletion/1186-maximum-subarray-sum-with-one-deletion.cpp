class Solution {
public:
    int maximumSum(vector<int>& arr) {

        int no_delete = arr[0];
        int one_delete = 0;
        int ans = arr[0];

        for (int i = 1; i < arr.size(); i++) {
            one_delete = max(no_delete, one_delete + arr[i]);

            no_delete = max(arr[i], no_delete + arr[i]);

            ans = max(ans, max(no_delete, one_delete));
        }

        return ans;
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