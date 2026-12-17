class Solution {
public:
    int longestArithmetic(vector<int>& nums) {

        // --------------------------- my logic ---------------------------

        // First, construct a difference array by calculating the difference
        // between consecutive elements of the original array. Then, maintain
        // two arrays, left and right, to store the running lengths of
        // consecutive equal differences while traversing from left to right and
        // right to left, respectively. Calculate the maximum length of an
        // arithmetic subarray without replacement and consider extending it by
        // one element wherever possible. Next, iterate through every internal
        // element as a potential replacement candidate. Check whether the sum
        // of its neighbouring elements is even to ensure an integer replacement
        // is possible. Calculate the new common difference and check whether it
        // matches the existing differences on the left and right sides.
        // Depending on the compatibility, extend one side or merge both
        // arithmetic subarrays. Update maxLength throughout the traversal and
        // return the maximum possible length, ensuring it never exceeds the
        // original array size.

        int n = nums.size();

        // Step 1: Consecutive elements ka difference store karenge
        vector<int> diff(n - 1);

        for (int i = 0; i < n - 1; i++) {
            diff[i] = nums[i + 1] - nums[i];
        }

        // Step 2: Left side se same difference kitni baar continue ho raha hai
        vector<int> left(n - 1, 1);

        for (int i = 1; i < n - 1; i++) {
            if (diff[i] == diff[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Step 3: Right side se same difference kitni baar continue ho raha hai
        vector<int> right(n - 1, 1);

        for (int i = n - 3; i >= 0; i--) {
            if (diff[i] == diff[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        // Step 4: Bina kisi replacement ke maximum length find karenge
        int maxLength = 2;

        for (int i = 0; i < n - 1; i++) {
            maxLength = max(maxLength, left[i] + 1);
        }

        // Ek replacement use karke length ko 1 se increase kar sakte hain
        maxLength = min(n, maxLength + 1);

        // Step 5: Har middle element ko replace karke check karenge
        for (int i = 1; i < n - 1; i++) {

            // Neighbours ka sum even hona chahiye taaki replacement integer
            // aaye
            if ((nums[i - 1] + nums[i + 1]) % 2 != 0) {
                continue;
            }

            // Dono neighbours ke according naya common difference calculate
            // karenge
            int d = (nums[i + 1] - nums[i - 1]) / 2;

            // Middle element aur uske dono neighbours ko include karenge
            int currentLength = 3;

            // Agar left side ka difference same hai toh uski length bhi add
            // karenge
            if (i >= 2 && diff[i - 2] == d) {
                currentLength += left[i - 2];
            }

            // Agar right side ka difference same hai toh uski length bhi add
            // karenge
            if (i + 1 < n - 1 && diff[i + 1] == d) {
                currentLength += right[i + 1];
            }

            // Ab tak ki maximum length update karenge
            maxLength = max(maxLength, currentLength);
        }

        return maxLength;

        // -----------------------------------------------------------------------

        // other's logic

        // int n = nums.size();
        // int result = 3; //4 <= nums.length <= 10^5

        // int len = 2;
        // //Explore +1 cases in existing Aritthmeit subarrays
        // for (int i = 2; i < n; i++) {
        //     if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2])
        //         len++;
        //     else
        //         len = 2;
        //     result = max(result, min(n, len + 1));
        // }

        // //Explore merge cases
        // for (int i = 1; i + 1 < n; i++) {
        //     int gap = nums[i + 1] - nums[i - 1];
        //     if (gap % 2 != 0)
        //         continue;

        //     int d = gap / 2;
        //     if (nums[i] - nums[i - 1] == d)
        //         continue;

        //     int left = 1;
        //     for (int j = i - 1; j >= 1 && nums[j] - nums[j - 1] == d; j--)
        //         left++;

        //     int right = 1;
        //     for (int j = i + 1; j + 1 < n && nums[j + 1] - nums[j] == d; j++)
        //         right++;

        //     result = max(result, left + 1 + right);
        // }

        // return result;
    }
};

/*

APPROACH: Difference Array + Running Length

-------------------------------------------------------------
STEP 1: Construct a Difference Array
-------------------------------------------------------------

- Calculate the difference between consecutive elements.
- For an array of size n, the difference array has size n-1.

Formula:

    diff[i] = nums[i+1] - nums[i];

Example:

    nums = [1, 3, 5, 7, 20, 11, 14, 17]
    diff = [2, 2, 2, 13, -9, 3, 3]


-------------------------------------------------------------
STEP 2: Identify Arithmetic Subarrays
-------------------------------------------------------------

- Consecutive equal differences represent an arithmetic
  subarray.

- Maintain a vector storing the running count of consecutive
  equal differences.

Example:

    diff   = [2, 2, 2, 13, -9, 3, 3]
    length = [1, 2, 3,  1,  1, 1, 2]

- If the current difference equals the previous difference,
  increment the running length.

- Otherwise, reset the running length to 1.

Formula:

    if (diff[i] == diff[i-1])
        length[i] = length[i-1] + 1;
    else
        length[i] = 1;

IMPORTANT OBSERVATION:

    Arithmetic Subarray Length = Number of Consecutive Equal Differences + 1


-------------------------------------------------------------
STEP 3: Maintain Maximum Length
-------------------------------------------------------------

- Maintain an integer variable maxLength.

- Update it whenever a longer arithmetic subarray is found.

- Initially calculate the maximum length without considering
  any replacement.

Formula:

    maxLength = max(maxLength, length[i] + 1);

Example:

    diff   = [2, 2, 2, 13, -9, 3, 3]
    length = [1, 2, 3,  1,  1, 1, 2]

    maxLength = 3 + 1 = 4


-------------------------------------------------------------
STEP 4: Understand the Effect of Replacement
-------------------------------------------------------------

Changing one internal element nums[i] affects only two
differences:

    diff[i-1]
    diff[i]

Because:

    diff[i-1] = nums[i] - nums[i-1];
    diff[i]   = nums[i+1] - nums[i];

Example:

    Before Replacement:

    nums = [5, 10, 1]
    diff = [5, -9]

    After Replacement:

    nums = [5, 3, 1]
    diff = [-2, -2]

IMPORTANT OBSERVATION:

    Before:  5 + (-9)  = -4
    After:  -2 + (-2)  = -4

The sum of the two affected differences remains unchanged.

Mathematically:

    (b - a) + (c - b) = c - a

The middle element cancels out.


-------------------------------------------------------------
STEP 5: Calculate the Replacement Value
-------------------------------------------------------------

Using the Arithmetic Progression property:

    b - a = c - b

    2b = a + c

    b = (a + c) / 2

Therefore:

    newValue = (nums[i-1] + nums[i+1]) / 2;

Condition:

    if ((nums[i-1] + nums[i+1]) % 2 == 0)

- If the neighbours' sum is EVEN, an integer replacement
  connecting both neighbours is possible.

- If the neighbours' sum is ODD, an integer replacement
  connecting both neighbours is impossible.

- The replacement value itself can be odd or even.

Example 1:

    nums = [7, 20, 11]

    newValue = (7 + 11) / 2
             = 18 / 2
             = 9

    Replacement Possible.

Example 2:

    nums = [7, 20, 12]

    newValue = (7 + 12) / 2
             = 19 / 2
             = 9.5

    Replacement connecting both neighbours is impossible.


-------------------------------------------------------------
STEP 6: Calculate the New Common Difference
-------------------------------------------------------------

Formula:

    d = (nums[i+1] - nums[i-1]) / 2;

Alternatively, using the difference array:

    d = (diff[i-1] + diff[i]) / 2;

Calculate d only after checking integer feasibility.

Example:

    nums = [7, 20, 11]

    d = (11 - 7) / 2
      = 4 / 2
      = 2

After Replacement:

    nums = [7, 9, 11]
    diff = [2, 2]

Now check whether the new common difference matches
the existing arithmetic sequences on either side.

    Left Side  -> diff[i-2] == d
    Right Side -> diff[i+1] == d

Check array boundaries before accessing these indices.


-------------------------------------------------------------
STEP 7: Handle Different Replacement Cases
-------------------------------------------------------------

NOTE:

    leftLength and rightLength in this section represent
    the number of ELEMENTS in the arithmetic subarrays.


CASE 1: Both Sides Match
------------------------

    Before:

    nums = [1, 3, 5, 7, 20, 11, 13, 15]
    diff = [2, 2, 2, 13, -9, 2, 2]

    newValue = (7 + 11) / 2 = 9

    d = (11 - 7) / 2 = 2

    Left Difference  = 2
    Right Difference = 2

    After:

    nums = [1, 3, 5, 7, 9, 11, 13, 15]
    diff = [2, 2, 2, 2, 2, 2, 2]

- Merge both arithmetic subarrays.

Formula:

    result = leftLength + 1 + rightLength;

    result = 4 + 1 + 3
           = 8


CASE 2: Only One Side Matches
-----------------------------

    Before:

    nums = [1, 3, 5, 7, 20, 11, 14, 17]
    diff = [2, 2, 2, 13, -9, 3, 3]

    newValue = (7 + 11) / 2 = 9

    d = 2

    Left Difference  = 2
    Right Difference = 3

    After:

    nums = [1, 3, 5, 7, 9, 11, 14, 17]
    diff = [2, 2, 2, 2, 2, 3, 3]

- Extend the matching sequence by TWO elements.

- Include:
    1. The replaced element.
    2. The opposite immediate neighbour.

Formula:

    If Left Side Matches:

        result = leftLength + 2;

    If Right Side Matches:

        result = rightLength + 2;

    result = 4 + 2
           = 6


CASE 3: Neighbours' Sum is Odd
------------------------------

    Before:

    nums = [1, 3, 5, 7, 20, 12, 14, 16]
    diff = [2, 2, 2, 13, -8, 2, 2]

    newValue = (7 + 12) / 2
             = 9.5

- Merging both sides is impossible.

- Extend either arithmetic subarray independently
  by one element.

    Option 1: Extend Left Side

    nums = [1, 3, 5, 7, 9, 12, 14, 16]

    Length = 4 + 1 = 5

    Option 2: Extend Right Side

    nums = [1, 3, 5, 7, 10, 12, 14, 16]

    Length = 3 + 1 = 4

Formula:

    result = max(leftLength, rightLength) + 1;

    result = max(4, 3) + 1
           = 5


CASE 4: Neither Side Matches the New Difference
-----------------------------------------------

    Before:

    nums = [1, 3, 5, 7, 20, 13, 15, 17]
    diff = [2, 2, 2, 13, -7, 2, 2]

    newValue = (7 + 13) / 2
             = 10

    d = (13 - 7) / 2
      = 3

    Left Difference  = 2
    Right Difference = 2

    After:

    nums = [1, 3, 5, 7, 10, 13, 15, 17]
    diff = [2, 2, 2, 3, 3, 2, 2]

- Integer replacement is possible.

- However, the new common difference does not match
  either existing sequence.

- Both arithmetic subarrays cannot be merged.

- Consider:
    1. Extending the left side independently.
    2. Extending the right side independently.
    3. Forming the middle three-element sequence.

Formula:

    result = max({leftLength + 1,
                  rightLength + 1,
                  3});

    result = max({5, 4, 3})
           = 5


-------------------------------------------------------------
STEP 8: Handle Boundary Conditions
-------------------------------------------------------------

1. Replacing the first element:

    Only diff[0] is affected.

2. Replacing the last element:

    Only diff[n-2] is affected.

3. An existing arithmetic subarray can be extended
   by one if an adjacent element is available.

4. If the entire array is already arithmetic:

    return n;

5. Maximum length can never exceed n.

    maxLength = min(maxLength, n);

6. Zero common difference is also valid.

    nums = [5, 5, 5, 5]

7. Negative common differences are also valid.

    nums = [9, 7, 5, 3, 1]

8. Since replacement is optional, always consider
   the original maximum arithmetic subarray length.


-------------------------------------------------------------
STEP 9: Efficiently Store Running Lengths
-------------------------------------------------------------

To avoid repeatedly traversing both sides while checking
replacements, maintain running counts in both directions.

    nums  = [1, 3, 5, 7, 20, 11, 14, 17]

    diff  = [2, 2, 2, 13, -9, 3, 3]

    left  = [1, 2, 3,  1,  1, 1, 2]

    right = [3, 2, 1,  1,  1, 2, 1]


A. Left-to-Right Traversal
--------------------------

    left[i] = Number of consecutive equal differences
              ending at index i.

    if (diff[i] == diff[i-1])
        left[i] = left[i-1] + 1;
    else
        left[i] = 1;


B. Right-to-Left Traversal
--------------------------

    right[i] = Number of consecutive equal differences
               starting at index i.

    if (diff[i] == diff[i+1])
        right[i] = right[i+1] + 1;
    else
        right[i] = 1;


C. Using Both Arrays During Replacement
---------------------------------------

    Suppose we are replacing nums[i].

    Affected differences:

        diff[i-1]
        diff[i]

    Unaffected neighbouring differences:

        Left  -> diff[i-2]
        Right -> diff[i+1]

    Start with the middle three elements:

        currentLength = 3;

    If the left difference matches:

        currentLength += left[i-2];

    If the right difference matches:

        currentLength += right[i+1];

    Check boundaries before accessing either side.

    Update:

        maxLength = max(maxLength, currentLength);


IMPORTANT:

- Maintain only ONE difference array.

- Maintain TWO running length arrays because we need
  the consecutive counts from both directions.

- Both arrays allow O(1) retrieval of the surrounding
  arithmetic sequence lengths.

- Independently consider extending existing sequences
  by one, even when a middle replacement is possible.


-------------------------------------------------------------
STEP 10: Final Algorithm
-------------------------------------------------------------

1. Construct the difference array.

2. Calculate left-to-right running lengths.

3. Calculate right-to-left running lengths.

4. Calculate maximum length without replacement.

5. Consider extending each existing arithmetic
   sequence by one element.

6. Iterate through every possible internal
   replacement index.

7. Check integer replacement feasibility.

8. Calculate the new common difference.

9. Check left and right compatibility.

10. Update maxLength and return the final answer.


-------------------------------------------------------------
TIME AND SPACE COMPLEXITY
-------------------------------------------------------------

    Constructing Difference Array   : O(n)

    Constructing Left Array         : O(n)

    Constructing Right Array        : O(n)

    Checking All Replacements       : O(n)

    Overall Time Complexity         : O(n)

    Auxiliary Space Complexity      : O(n)


-------------------------------------------------------------
CORE INTUITION
-------------------------------------------------------------

Convert the problem of finding the longest arithmetic
subarray into finding the longest consecutive sequence
of equal differences.

A single replacement in the original array can modify
at most two adjacent differences.

Use this property to either:

    1. Extend an existing arithmetic sequence.

    2. Connect two arithmetic sequences.

    3. Form a new arithmetic sequence.

Keep track of the maximum possible length throughout.

=============================================================
*/