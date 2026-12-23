/*
===============================================================================
             LEETCODE 2262 — TOTAL APPEAL OF A STRING
===============================================================================

Difficulty       : Hard
Approach         : Contribution Technique + Last Occurrence Array
Concepts         : Strings, Hashing, Arrays, Combinatorics
Time Complexity  : O(N)
Space Complexity : O(26) = O(1)

Dynamic Programming Required : NO
Recursion Required           : NO

Problem-Solving Pattern:

    Individual Element Contribution
    Fundamental Principle of Counting
    Previous Occurrence Tracking

===============================================================================
1. PROBLEM UNDERSTANDING
===============================================================================

The appeal of a string is defined as the number of DISTINCT
characters present in that string.

Example:

    String = "abbca"

    Distinct characters = {a, b, c}

    Appeal = 3

Our task is to calculate the sum of the appeals of all possible
contiguous substrings of the given string.


Example:

    Input  : s = "abbca"
    Output : 28

    Length 1 : "a", "b", "b", "c", "a"

               Appeal = 1 + 1 + 1 + 1 + 1 = 5

    Length 2 : "ab", "bb", "bc", "ca"

               Appeal = 2 + 1 + 2 + 2 = 7

    Length 3 : "abb", "bbc", "bca"

               Appeal = 2 + 2 + 3 = 7

    Length 4 : "abbc", "bbca"

               Appeal = 3 + 3 = 6

    Length 5 : "abbca"

               Appeal = 3


    Total Appeal = 5 + 7 + 7 + 6 + 3

                 = 28


Constraints:

    1 <= s.length <= 10^5

    s consists of lowercase English letters.

===============================================================================
2. INITIAL BRUTE FORCE IDEA
===============================================================================

The most straightforward approach would be:

    1. Generate every possible substring.
    2. Find the number of distinct characters in each substring.
    3. Add their appeals to the final answer.


For a string of length N:

    Total number of substrings = N * (N + 1) / 2


For maximum constraints:

    N = 100000

    Total substrings = 100000 * 100001 / 2

                     = 5,000,050,000


Generating and examining every substring individually would
require excessive computation.

Even an improved approach using two nested loops and maintaining
a set of distinct characters takes O(N^2) time.

Therefore, we need to avoid explicitly generating all substrings.

===============================================================================
3. FORMULATION OF THE CONTRIBUTION TECHNIQUE
===============================================================================

Instead of calculating the appeal of every substring individually,
we calculate how much every character occurrence contributes
towards the final answer.


Consider:

    s = "abc"


All possible substrings:

    "a"
    "b"
    "c"
    "ab"
    "bc"
    "abc"


Let us calculate the individual contribution of each character.


CHARACTER 'a':

    Appears in:

        "a"
        "ab"
        "abc"

    Contribution = 3


CHARACTER 'b':

    Appears in:

        "b"
        "ab"
        "bc"
        "abc"

    Contribution = 4


CHARACTER 'c':

    Appears in:

        "c"
        "bc"
        "abc"

    Contribution = 3


Therefore:

    Total Appeal = 3 + 4 + 3

                 = 10


We can verify this using the original definition:

    "a"   => 1
    "b"   => 1
    "c"   => 1
    "ab"  => 2
    "bc"  => 2
    "abc" => 3

    Total = 1 + 1 + 1 + 2 + 2 + 3

          = 10


IMPORTANT OBSERVATION:

Every distinct character contributes exactly one unit of appeal
to each substring containing it.

Therefore, we can calculate the final answer by adding the
individual contributions of all characters.

===============================================================================
4. MATHEMATICAL FOUNDATION
===============================================================================

The mathematical concept used here is called:

    FUNDAMENTAL PRINCIPLE OF COUNTING

Also known as:

    Multiplication Principle


Suppose:

    We have 3 choices for selecting a shirt.
    We have 4 choices for selecting trousers.

Every shirt can be paired with every pair of trousers.

Therefore:

    Total combinations = 3 * 4
                       = 12


We apply the same principle to substrings.

Every substring is uniquely identified by:

    1. Its starting index.
    2. Its ending index.


If a character has:

    L valid starting positions.
    R valid ending positions.

And every valid starting position can be combined with every
valid ending position, then:

    Total possible substrings = L * R


Therefore:

    Contribution = Left Choices * Right Choices

===============================================================================
5. DERIVING THE FORMULA FOR DISTINCT CHARACTERS
===============================================================================

Consider a string containing distinct characters.

    s = "abcde"

    Index:    0    1    2    3    4
              a    b    c    d    e

    N = 5


Focus on character 'c'.

    Current index i = 2


To form a substring containing this occurrence of 'c':

    Starting index must be <= 2.
    Ending index must be >= 2.


---------------------------------------------------------------------------
CALCULATING LEFT CHOICES
---------------------------------------------------------------------------

Possible starting indices:

    0, 1, 2

Number of choices = 3


Using the inclusive range counting formula:

    Number of integers in [A, B] = B - A + 1


Therefore:

    Left Choices = i - 0 + 1

                 = i + 1

                 = 2 + 1

                 = 3


---------------------------------------------------------------------------
CALCULATING RIGHT CHOICES
---------------------------------------------------------------------------

Possible ending indices:

    2, 3, 4

Number of choices = 3


Using the inclusive range counting formula:

    Right Choices = (N - 1) - i + 1

                  = N - i

                  = 5 - 2

                  = 3


---------------------------------------------------------------------------
CALCULATING CONTRIBUTION
---------------------------------------------------------------------------

    Contribution = Left Choices * Right Choices

                 = (i + 1) * (N - i)

                 = 3 * 3

                 = 9


All possible substrings containing 'c':

    Start = 0:

        "abc"
        "abcd"
        "abcde"

    Start = 1:

        "bc"
        "bcd"
        "bcde"

    Start = 2:

        "c"
        "cd"
        "cde"


Total = 9


INITIAL FORMULA:

    Contribution = (i + 1) * (N - i)


This formula correctly counts every substring containing a
particular position.

However, repeated characters introduce a duplicate counting
problem when calculating total appeal.

===============================================================================
6. THE PROBLEM WITH REPEATED CHARACTERS
===============================================================================

Consider:

    s = "abbca"

    Index:    0    1    2    3    4
              a    b    b    c    a


Focus on the first occurrence of 'b'.

    i = 1

    Left Choices  = 1 + 1 = 2
    Right Choices = 5 - 1 = 4

    Contribution = 2 * 4
                 = 8


Substrings counted:

    "ab"
    "abb"
    "abbc"
    "abbca"

    "b"
    "bb"
    "bbc"
    "bbca"


Now consider the second occurrence of 'b'.

    i = 2

Using the original formula:

    Left Choices  = 2 + 1 = 3
    Right Choices = 5 - 2 = 3

    Contribution = 3 * 3
                 = 9


Substrings counted:

    "abb"       -> Already counted for the first b
    "abbc"      -> Already counted for the first b
    "abbca"     -> Already counted for the first b

    "bb"        -> Already counted for the first b
    "bbc"       -> Already counted for the first b
    "bbca"      -> Already counted for the first b

    "b"         -> New contribution
    "bc"        -> New contribution
    "bca"       -> New contribution


Out of these nine substrings:

    Duplicate contributions = 6

    Valid new contributions = 3


WHY IS THIS A PROBLEM?

Consider the substring:

    "abb"

Its distinct characters are:

    {a, b}

Its appeal is 2.

If we count both occurrences of 'b' separately, we would
incorrectly calculate its appeal as 3.


Therefore, we must introduce a mechanism that allows a character
to contribute exactly once per substring.

===============================================================================
7. THE FUNDAMENTAL RULE OF THIS APPROACH
===============================================================================

We establish the following counting rule:

    Every distinct character in a substring will contribute
    through its FIRST occurrence inside that substring.


Example:

    Substring = "abbca"

    Index:       0    1    2    3    4
                 a    b    b    c    a

    First a  -> Contributes 1
    First b  -> Contributes 1
    Second b -> Contributes 0
    First c  -> Contributes 1
    Second a -> Contributes 0

    Total Appeal = 3


Consider another substring of the same original string:

    Substring = "bca"

    Original indices:

                 2    3    4
                 b    c    a

    b at index 2 -> Contributes 1
    c at index 3 -> Contributes 1
    a at index 4 -> Contributes 1

    Total Appeal = 3


IMPORTANT:

An occurrence that contributes zero in one substring may
contribute one in another substring.

It depends on whether an earlier occurrence of the same
character is included inside that particular substring.

===============================================================================
8. INTRODUCTION TO THE LAST OCCURRENCE ARRAY
===============================================================================

We want to determine whether the current occurrence of a
character is its first occurrence inside a substring.

For this purpose, we need to know the nearest previous
occurrence of the same character.


We create:

    vector<int> last(26, -1);


Each array index corresponds to a lowercase English character.

    last[0]  -> Most recent occurrence of 'a'
    last[1]  -> Most recent occurrence of 'b'
    last[2]  -> Most recent occurrence of 'c'

    ...

    last[25] -> Most recent occurrence of 'z'


Character-to-index conversion:

    int ch = s[i] - 'a';


Examples:

    'a' - 'a' = 0
    'b' - 'a' = 1
    'c' - 'a' = 2
    'd' - 'a' = 3

    ...

    'z' - 'a' = 25


This allows us to access the previous occurrence of any
character in O(1) time.


---------------------------------------------------------------------------
FREQUENCY ARRAY VS LAST OCCURRENCE ARRAY
---------------------------------------------------------------------------

Frequency Array:

    Stores how many times a character has appeared.

    Update operation:

        freq[ch]++;


Last Occurrence Array:

    Stores the most recent index at which a character appeared.

    Update operation:

        last[ch] = i;


Example:

    s = "abbca"

    Character       Frequency       Last Occurrence
    ------------------------------------------------
        a               2                  4
        b               2                  2
        c               1                  3
        d               0                 -1


Although both arrays may have size 26, the information
stored inside them serves different purposes.

===============================================================================
9. WHY DO WE INITIALISE THE ARRAY WITH -1?
===============================================================================

Initially, no character has been encountered.

Therefore, we need a value representing the absence of a
previous occurrence.


Valid string indices begin at 0.

    0, 1, 2, 3, ..., N - 1


We use -1 because it lies immediately before the first valid
index of the string.


Apart from representing an unseen character, -1 also makes
our mathematical formula work without special conditions.


Suppose:

    s = "abcde"

    Current character = 'c'

    i = 2

    Previous occurrence = -1


Then:

    Left Choices = i - previous

                 = 2 - (-1)

                 = 3


Valid starting positions:

    0, 1, 2


This is exactly the original formula:

    Left Choices = i + 1


Therefore, initialising with -1 allows us to handle first
occurrences and repeated occurrences using the same formula.

===============================================================================
10. WHY IS ONLY THE MOST RECENT OCCURRENCE REQUIRED?
===============================================================================

This is the most important observation of the algorithm.


Consider:

    s = "abbcabfcbba"

    Index:   0   1   2   3   4   5   6   7   8   9   10
             a   b   b   c   a   b   f   c   b   b    a


Occurrences of 'b':

    First  occurrence = 1
    Second occurrence = 2
    Third  occurrence = 5
    Fourth occurrence = 8
    Fifth  occurrence = 9


Suppose we are currently processing:

    Current index = 8
    Character     = 'b'


Previous occurrences:

    1, 2, 5


Nearest previous occurrence:

    previous = 5


For the current 'b' to contribute to a substring, it must
be the first 'b' inside that substring.


Therefore, the substring must exclude:

    b at index 1
    b at index 2
    b at index 5


Since substrings are contiguous, any substring starting
after index 5 automatically excludes indices 1 and 2 as well.


Valid starting indices:

    6, 7, 8


Invalid starting indices:

    0, 1, 2, 3, 4, 5


Consider substrings ending at index 8:

    Start = 0    "abbcabfcb"    Contains previous b
    Start = 1    "bbcabfcb"     Contains previous b
    Start = 2    "bcabfcb"      Contains previous b
    Start = 3    "cabfcb"       Contains previous b
    Start = 4    "abfcb"        Contains previous b
    Start = 5    "bfcb"         Contains previous b

    Start = 6    "fcb"          Valid
    Start = 7    "cb"           Valid
    Start = 8    "b"            Valid


MATHEMATICAL JUSTIFICATION:

Let all previous occurrence indices be:

    p1 < p2 < p3 < ... < pk < i


For the current occurrence to be the first occurrence inside
a substring, its starting index L must satisfy:

    L > p1
    L > p2
    L > p3
    ...
    L > pk


Since pk is the largest previous index:

    L > pk

automatically satisfies every other condition.


Therefore:

    L > max(p1, p2, ..., pk)


And:

    max(p1, p2, ..., pk) = Last Occurrence


Hence, storing only the most recent occurrence is sufficient,
regardless of whether a character appears:

    2 times
    3 times
    5 times
    100 times
    100000 times


CORE OBSERVATION:

    Excluding the nearest previous occurrence automatically
    excludes every earlier occurrence of the same character.

===============================================================================
11. ARE WE LOSING INFORMATION WHEN WE OVERWRITE THE ARRAY?
===============================================================================

Suppose character 'b' appears at indices:

    1, 2, 5, 8, 9


Initially:

    last['b'] = -1


While processing index 1:

    Previous = -1

    Calculate its complete contribution.

    Update last['b'] = 1


While processing index 2:

    Previous = 1

    Calculate its complete contribution.

    Update last['b'] = 2


While processing index 5:

    Previous = 2

    Calculate its complete contribution.

    Update last['b'] = 5


We can safely overwrite older positions because:

    1. Their complete contributions have already been calculated.

    2. Their contributions have already been added to the answer.

    3. Future occurrences only require the nearest previous
       occurrence as their left boundary.


IMPORTANT:

When calculating the contribution of an occurrence, we already
consider every possible ending position extending to the end
of the string.

Therefore, even substrings that extend into future positions
are accounted for immediately.


Example:

    s = "abbca"

When processing the first 'a' at index 0, we count:

    "a"
    "ab"
    "abb"
    "abbc"
    "abbca"


The contribution of this occurrence has already accounted
for the complete string, including the future 'a' at index 4.

Its contribution remains safely stored in the answer.

===============================================================================
12. DERIVING THE FINAL CONTRIBUTION FORMULA
===============================================================================

Let:

    N        = Length of the string.
    i        = Current index.
    previous = Most recent previous occurrence of s[i].
    L        = Starting index of a substring.
    R        = Ending index of a substring.


For the current occurrence to contribute:

    1. The substring must contain index i.

    2. The substring must exclude the previous occurrence.

    3. The substring may extend anywhere towards the right.


Therefore:

    previous < L <= i <= R < N


---------------------------------------------------------------------------
STEP 1: CALCULATING LEFT CHOICES
---------------------------------------------------------------------------

Valid starting indices:

    previous + 1, previous + 2, ..., i


Using inclusive range counting:

    Count = Last Index - First Index + 1


Therefore:

    Left Choices = i - (previous + 1) + 1

                 = i - previous - 1 + 1

                 = i - previous


FINAL LEFT FORMULA:

    left = i - previous


---------------------------------------------------------------------------
STEP 2: CALCULATING RIGHT CHOICES
---------------------------------------------------------------------------

Valid ending indices:

    i, i + 1, i + 2, ..., N - 1


Using inclusive range counting:

    Right Choices = (N - 1) - i + 1

                  = N - i


FINAL RIGHT FORMULA:

    right = N - i


---------------------------------------------------------------------------
STEP 3: APPLYING THE MULTIPLICATION PRINCIPLE
---------------------------------------------------------------------------

Every valid starting position can be paired with every
valid ending position.

Therefore:

    Contribution = Left Choices * Right Choices


Substituting both formulas:

    +-------------------------------------------------------+
    |                                                       |
    |    Contribution = (i - previous) * (N - i)           |
    |                                                       |
    +-------------------------------------------------------+


Since previous is stored inside our last occurrence array:

    Contribution = (i - last[ch]) * (N - i)


FINAL ANSWER:

    Answer = SUM [ (i - last[ch]) * (N - i) ]

    For every index i from 0 to N - 1.

===============================================================================
13. WHY DON'T WE RESTRICT THE RIGHT SIDE?
===============================================================================

A natural question is:

    If we are excluding previous occurrences from the left,
    why aren't we excluding future occurrences from the right?


Consider:

    s = "ababa"

    Index:    0    1    2    3    4
              a    b    a    b    a


Focus on the second 'a' at index 2.

    Current index  = 2
    Previous index = 0
    Next index     = 4


Valid starting positions:

    1, 2

Valid ending positions:

    2, 3, 4


Substrings assigned to the current occurrence:

    "ba"
    "bab"
    "baba"

    "a"
    "ab"
    "aba"


Notice:

    "baba" and "aba" contain another 'a' at index 4.


This is perfectly valid because our counting rule assigns
the contribution to the FIRST occurrence inside the substring.

The 'a' at index 2 is still the first 'a' in these substrings.


When we process index 4 later:

    Previous = 2

    Valid starting positions = 3, 4


Therefore, index 4 will never count "baba" or "aba" again.


Restricting the right boundary would incorrectly remove
substrings containing multiple occurrences of the character.


IMPORTANT DISTINCTION:

    We want to count substrings containing a character
    AT LEAST ONCE.

    We are not trying to count substrings containing that
    character EXACTLY ONCE.

===============================================================================
14. COMPLETE DRY RUN — ORIGINAL EXAMPLE
===============================================================================

Input:

    s = "abbca"

    Index:    0    1    2    3    4
              a    b    b    c    a

    N = 5


Initially:

    answer = 0

    Character:    a    b    c    d    ...    z
    last:        -1   -1   -1   -1    ...   -1


---------------------------------------------------------------------------
ITERATION 1
---------------------------------------------------------------------------

    i = 0
    s[i] = 'a'

    ch = 'a' - 'a'
       = 0

    previous = last[0]
             = -1


    left = i - previous
         = 0 - (-1)
         = 1

    right = N - i
          = 5 - 0
          = 5

    contribution = 1 * 5
                 = 5


    Substrings counted:

        "a"
        "ab"
        "abb"
        "abbc"
        "abbca"


    answer = 0 + 5
           = 5


    Update:

        last[0] = 0


    Character:    a    b    c    d    ...    z
    last:         0   -1   -1   -1    ...   -1


---------------------------------------------------------------------------
ITERATION 2
---------------------------------------------------------------------------

    i = 1
    s[i] = 'b'

    ch = 'b' - 'a'
       = 1

    previous = last[1]
             = -1


    left = 1 - (-1)
         = 2

    right = 5 - 1
          = 4

    contribution = 2 * 4
                 = 8


    Substrings counted:

        "ab"
        "abb"
        "abbc"
        "abbca"

        "b"
        "bb"
        "bbc"
        "bbca"


    answer = 5 + 8
           = 13


    Update:

        last[1] = 1


    Character:    a    b    c    d    ...    z
    last:         0    1   -1   -1    ...   -1


---------------------------------------------------------------------------
ITERATION 3
---------------------------------------------------------------------------

    i = 2
    s[i] = 'b'

    ch = 'b' - 'a'
       = 1

    previous = last[1]
             = 1


    left = 2 - 1
         = 1

    right = 5 - 2
          = 3

    contribution = 1 * 3
                 = 3


    Substrings counted:

        "b"
        "bc"
        "bca"


    answer = 13 + 3
           = 16


    Update:

        last[1] = 2


    Character:    a    b    c    d    ...    z
    last:         0    2   -1   -1    ...   -1


---------------------------------------------------------------------------
ITERATION 4
---------------------------------------------------------------------------

    i = 3
    s[i] = 'c'

    ch = 'c' - 'a'
       = 2

    previous = last[2]
             = -1


    left = 3 - (-1)
         = 4

    right = 5 - 3
          = 2

    contribution = 4 * 2
                 = 8


    Substrings counted:

        "abbc"
        "abbca"

        "bbc"
        "bbca"

        "bc"
        "bca"

        "c"
        "ca"


    answer = 16 + 8
           = 24


    Update:

        last[2] = 3


    Character:    a    b    c    d    ...    z
    last:         0    2    3   -1    ...   -1


---------------------------------------------------------------------------
ITERATION 5
---------------------------------------------------------------------------

    i = 4
    s[i] = 'a'

    ch = 'a' - 'a'
       = 0

    previous = last[0]
             = 0


    left = 4 - 0
         = 4

    right = 5 - 4
          = 1

    contribution = 4 * 1
                 = 4


    Substrings counted:

        "bbca"
        "bca"
        "ca"
        "a"


    Excluded substring:

        "abbca"

    Its 'a' contribution was already counted at index 0.


    answer = 24 + 4
           = 28


    Update:

        last[0] = 4


    Character:    a    b    c    d    ...    z
    last:         4    2    3   -1    ...   -1


---------------------------------------------------------------------------
FINAL DRY RUN TABLE
---------------------------------------------------------------------------

    i    s[i]    Previous    Left    Right    Contribution    Answer
    ----------------------------------------------------------------
    0      a        -1         1       5            5            5
    1      b        -1         2       4            8           13
    2      b         1         1       3            3           16
    3      c        -1         4       2            8           24
    4      a         0         4       1            4           28


    FINAL ANSWER = 28


CHARACTER-WISE CONTRIBUTION:

    a = 5 + 4 = 9
    b = 8 + 3 = 11
    c = 8


    Total = 9 + 11 + 8

          = 28

===============================================================================
15. COMPLETE DRY RUN — MULTIPLE REPETITIONS
===============================================================================

Input:

    s = "abbcabfcbba"

    N = 11

    Index:   0   1   2   3   4   5   6   7   8   9   10
             a   b   b   c   a   b   f   c   b   b    a


    i    s[i]    Previous    Left    Right    Contribution    Answer
    ----------------------------------------------------------------
    0      a        -1         1      11           11           11
    1      b        -1         2      10           20           31
    2      b         1         1       9            9           40
    3      c        -1         4       8           32           72
    4      a         0         4       7           28          100
    5      b         2         3       6           18          118
    6      f        -1         7       5           35          153
    7      c         3         4       4           16          169
    8      b         5         3       3            9          178
    9      b         8         1       2            2          180
   10      a         4         6       1            6          186


Character-wise contribution:

    a = 11 + 28 + 6
      = 45

    b = 20 + 9 + 18 + 9 + 2
      = 58

    c = 32 + 16
      = 48

    f = 35


    Total Appeal = 45 + 58 + 48 + 35

                 = 186


FINAL ANSWER = 186


Observe how the previous index of 'b' changes:

    Current Index       Previous Index
    -----------------------------------
          1                   -1
          2                    1
          5                    2
          8                    5
          9                    8


Only the latest occurrence is required at every step.

===============================================================================
16. ALGORITHM
===============================================================================

STEP 1:

    Calculate the length of the given string.

        n = s.size()


STEP 2:

    Create a last occurrence array of size 26.

        vector<int> last(26, -1);


STEP 3:

    Initialise the final answer.

        answer = 0


STEP 4:

    Traverse the string from left to right.


STEP 5:

    Convert the current character into its corresponding
    array index.

        ch = s[i] - 'a'


STEP 6:

    Retrieve the previous occurrence of the character.

        previous = last[ch]


STEP 7:

    Calculate the number of valid starting positions.

        left = i - previous


STEP 8:

    Calculate the number of valid ending positions.

        right = n - i


STEP 9:

    Calculate the contribution of the current occurrence.

        contribution = left * right


STEP 10:

    Add the contribution to the final answer.

        answer += contribution


STEP 11:

    Update the last occurrence of the current character.

        last[ch] = i


STEP 12:

    Repeat until all characters have been processed.


STEP 13:

    Return the final answer.

===============================================================================
17. COMPLETE C++ IMPLEMENTATION — LEETCODE READY
===============================================================================
*/

#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    long long appealSum(string s) {

        // -------------------------------------------------------------
        // STEP 1: Calculate the length of the string.
        // -------------------------------------------------------------

        int n = s.size();


        // -------------------------------------------------------------
        // STEP 2: Create the last occurrence array.
        // -------------------------------------------------------------
        //
        // Since the string contains only lowercase English letters,
        // an array of size 26 is sufficient.
        //
        // last[0]  stores the most recent index of 'a'.
        // last[1]  stores the most recent index of 'b'.
        // ...
        // last[25] stores the most recent index of 'z'.
        //
        // Initialise every position with -1 because initially
        // no character has been encountered.
        //
        // Using -1 also allows the contribution formula to
        // handle first occurrences automatically.

        vector<int> last(26, -1);


        // -------------------------------------------------------------
        // STEP 3: Initialise the final answer.
        // -------------------------------------------------------------
        //
        // The total appeal can exceed the range of a signed
        // 32-bit integer.
        //
        // Therefore, we use long long.

        long long answer = 0;


        // -------------------------------------------------------------
        // STEP 4: Traverse the string exactly once.
        // -------------------------------------------------------------

        for (int i = 0; i < n; i++) {


            // ---------------------------------------------------------
            // STEP 5: Convert the character into an array index.
            // ---------------------------------------------------------
            //
            // Example:
            //
            // 'a' - 'a' = 0
            // 'b' - 'a' = 1
            // 'c' - 'a' = 2
            //
            // This allows constant-time access to the previous
            // occurrence of the current character.

            int ch = s[i] - 'a';


            // ---------------------------------------------------------
            // STEP 6: Retrieve the previous occurrence.
            // ---------------------------------------------------------
            //
            // If this character has never appeared before,
            // previous will be -1.
            //
            // Otherwise, previous stores the nearest occurrence
            // of the same character towards the left.
            //
            // We only need the nearest previous occurrence because
            // excluding it automatically excludes every earlier
            // occurrence of the same character.

            int previous = last[ch];


            // ---------------------------------------------------------
            // STEP 7: Calculate valid starting positions.
            // ---------------------------------------------------------
            //
            // The current occurrence must be the FIRST occurrence
            // of this character inside the selected substring.
            //
            // Therefore, the substring must start strictly after
            // the previous occurrence.
            //
            // Valid starting indices:
            //
            //     previous + 1, previous + 2, ..., i
            //
            // Number of choices:
            //
            //     i - (previous + 1) + 1
            //
            //   = i - previous
            //
            // Example:
            //
            //     Current index  = 8
            //     Previous index = 5
            //
            //     Valid starts   = 6, 7, 8
            //
            //     Left choices   = 8 - 5 = 3

            long long left = i - previous;


            // ---------------------------------------------------------
            // STEP 8: Calculate valid ending positions.
            // ---------------------------------------------------------
            //
            // The substring must contain the current index.
            //
            // Therefore, it can end at the current index or
            // anywhere after it.
            //
            // Valid ending indices:
            //
            //     i, i + 1, ..., n - 1
            //
            // Number of choices:
            //
            //     (n - 1) - i + 1
            //
            //   = n - i
            //
            // Future occurrences of the same character are allowed
            // because the current occurrence remains the first
            // occurrence inside these substrings.

            long long right = n - i;


            // ---------------------------------------------------------
            // STEP 9: Calculate the individual contribution.
            // ---------------------------------------------------------
            //
            // Every valid starting position can be paired with
            // every valid ending position.
            //
            // Applying the Fundamental Principle of Counting:
            //
            //     Contribution = Left Choices * Right Choices
            //
            //                  = (i - previous) * (n - i)
            //
            // Each resulting substring receives exactly one unit
            // of appeal from this occurrence.
            //
            // Both operands are long long to prevent overflow
            // during multiplication.

            long long contribution = left * right;


            // ---------------------------------------------------------
            // STEP 10: Add the contribution to the final answer.
            // ---------------------------------------------------------
            //
            // This includes all valid substrings assigned to the
            // current occurrence, including those extending into
            // future positions of the string.

            answer += contribution;


            // ---------------------------------------------------------
            // STEP 11: Update the last occurrence.
            // ---------------------------------------------------------
            //
            // The current position becomes the nearest previous
            // occurrence for the next appearance of this character.
            //
            // The older position can safely be overwritten because
            // its contribution has already been calculated.
            //
            // IMPORTANT:
            //
            // This update must happen AFTER calculating the current
            // contribution using the old previous index.

            last[ch] = i;
        }


        // -------------------------------------------------------------
        // STEP 12: Return the accumulated total appeal.
        // -------------------------------------------------------------
        //
        // Every distinct character of every substring has now
        // been counted exactly once.

        return answer;
    }
};


/*
===============================================================================
18. PROOF OF CORRECTNESS
===============================================================================

To prove that our algorithm is correct, we must establish:

    1. Every contribution counted is valid.
    2. No contribution is counted twice.
    3. No valid contribution is missed.


---------------------------------------------------------------------------
PROOF 1: EVERY COUNTED CONTRIBUTION IS VALID
---------------------------------------------------------------------------

For a character at index i, let its previous occurrence be p.

Our algorithm selects starting and ending positions satisfying:

    p < L <= i <= R < N


Since L <= i <= R, the substring contains the current character.

Since L > p, the substring excludes the nearest previous
occurrence and every occurrence before it.

Therefore, the current character is its first occurrence inside
the substring.

Its contribution of one unit is valid.


---------------------------------------------------------------------------
PROOF 2: NO CONTRIBUTION IS COUNTED TWICE
---------------------------------------------------------------------------

Consider two occurrences of the same character at indices:

    i < j


For the occurrence at j to contribute, the substring must start
after its nearest previous occurrence.

That nearest previous occurrence is at index i or later.

Therefore, any substring assigned to j must exclude index i.

The same substring cannot be assigned to both occurrences.

Hence, duplicate contributions are impossible.


---------------------------------------------------------------------------
PROOF 3: NO VALID CONTRIBUTION IS MISSED
---------------------------------------------------------------------------

Consider any substring s[L...R].

Choose any distinct character appearing inside it.

Let i be the index of its first occurrence inside this substring.

By definition:

    L <= i <= R


Since i is the first occurrence inside the substring, the previous
occurrence must lie before L, or it must not exist.

Therefore:

    previous < L <= i <= R


These are exactly the conditions used by our contribution formula.

Hence, this character's contribution will be counted.


---------------------------------------------------------------------------
CONCLUSION
---------------------------------------------------------------------------

Every distinct character in every substring is counted exactly once.

Therefore, the algorithm correctly calculates the total appeal
of all substrings.

===============================================================================
19. TIME COMPLEXITY ANALYSIS
===============================================================================

Let N be the length of the string.


STEP 1:

    Calculate string length.

    Time = O(1)


STEP 2:

    Initialise the last occurrence array.

    Time = O(26)


STEP 3:

    Traverse the complete string once.

    Iterations = N


Operations inside each iteration:

    Character conversion       = O(1)
    Previous index retrieval   = O(1)
    Left choices calculation   = O(1)
    Right choices calculation  = O(1)
    Contribution calculation   = O(1)
    Answer update              = O(1)
    Last occurrence update     = O(1)


Total Time Complexity:

    O(26) + O(N)

    = O(N + 26)

    = O(N)


For maximum constraints:

    N = 100000

    Main loop iterations = 100000


The algorithm processes each position exactly once.


FINAL TIME COMPLEXITY:

    O(N)


This is asymptotically optimal because the algorithm must
examine the input characters to determine the correct answer.

===============================================================================
20. SPACE COMPLEXITY ANALYSIS
===============================================================================

Variables used:

    n             -> O(1)
    answer        -> O(1)
    i             -> O(1)
    ch            -> O(1)
    previous      -> O(1)
    left          -> O(1)
    right         -> O(1)
    contribution  -> O(1)


Additional data structure:

    vector<int> last(26, -1);

    Space = O(26)


Since the number of lowercase English letters is fixed,
the size of this array remains constant regardless of N.


Total Auxiliary Space Complexity:

    O(26) + O(1)

    = O(1)


Generalised alphabet of size K:

    Time Complexity  = O(N + K)
    Space Complexity = O(K)


For this problem:

    K = 26


FINAL AUXILIARY SPACE COMPLEXITY:

    O(1)


Note:

The standard LeetCode function receives the input string by value.

The auxiliary space analysis excludes input storage.

Passing an existing string by value can separately incur
an O(N) copy in C++.

===============================================================================
21. WHY DO WE USE LONG LONG?
===============================================================================

Constraints:

    N <= 100000


Maximum value of a signed 32-bit integer:

    INT_MAX = 2,147,483,647


Consider an occurrence near the middle of a string that
has no previous occurrence.

    N = 100000
    i = 49999

    previous = -1


    left = 49999 - (-1)
         = 50000

    right = 100000 - 49999
          = 50001


    contribution = 50000 * 50001

                 = 2,500,050,000


This exceeds INT_MAX.


Even a single contribution can overflow a signed 32-bit integer.

The total answer can be considerably larger.


An upper bound on the answer:

    Total substrings = N * (N + 1) / 2

                     = 5,000,050,000


    Maximum possible appeal per substring <= 26


    Upper bound = 26 * 5,000,050,000

                = 130,001,300,000


Therefore, use long long for the contribution and final answer.


INCORRECT:

    int left = i - previous;
    int right = n - i;

    long long contribution = left * right;


Multiplication occurs using int before assignment to long long,
which can cause signed integer overflow.


CORRECT:

    long long left = i - previous;
    long long right = n - i;

    long long contribution = left * right;


OR:

    long long contribution =
        1LL * (i - previous) * (n - i);

===============================================================================
22. EDGE CASES
===============================================================================

---------------------------------------------------------------------------
CASE 1: SINGLE CHARACTER
---------------------------------------------------------------------------

    Input = "a"

    N = 1

    i = 0
    previous = -1

    left = 1
    right = 1

    contribution = 1 * 1
                 = 1

    Output = 1


---------------------------------------------------------------------------
CASE 2: ALL CHARACTERS ARE IDENTICAL
---------------------------------------------------------------------------

    Input = "aaaa"

    N = 4


    i    Previous    Left    Right    Contribution
    -----------------------------------------------
    0       -1         1       4            4
    1        0         1       3            3
    2        1         1       2            2
    3        2         1       1            1


    Total = 4 + 3 + 2 + 1
          = 10


Every substring has an appeal of exactly one.

Therefore:

    Answer = N * (N + 1) / 2

           = 10


---------------------------------------------------------------------------
CASE 3: ALL CHARACTERS ARE DISTINCT
---------------------------------------------------------------------------

    Input = "abcd"

    N = 4


    i    Previous    Left    Right    Contribution
    -----------------------------------------------
    0       -1         1       4            4
    1       -1         2       3            6
    2       -1         3       2            6
    3       -1         4       1            4


    Total = 4 + 6 + 6 + 4
          = 20


---------------------------------------------------------------------------
CASE 4: ALTERNATING CHARACTERS
---------------------------------------------------------------------------

    Input = "abab"


    i    Character    Previous    Left    Right    Contribution
    -----------------------------------------------------------
    0        a           -1         1       4            4
    1        b           -1         2       3            6
    2        a            0         2       2            4
    3        b            1         2       1            2


    Total = 4 + 6 + 4 + 2
          = 16


---------------------------------------------------------------------------
CASE 5: CONSECUTIVE DUPLICATES
---------------------------------------------------------------------------

    Input = "aabb"


    i    Character    Previous    Left    Right    Contribution
    -----------------------------------------------------------
    0        a           -1         1       4            4
    1        a            0         1       3            3
    2        b           -1         3       2            6
    3        b            2         1       1            1


    Total = 4 + 3 + 6 + 1
          = 14

===============================================================================
23. COMMON MISTAKES TO AVOID
===============================================================================

MISTAKE 1:

    Initialising the last occurrence array with zero.

    Incorrect:

        vector<int> last(26, 0);


    Correct:

        vector<int> last(26, -1);


    Index zero is a valid position in a string.


MISTAKE 2:

    Updating the last occurrence before calculating the
    contribution.

    Incorrect:

        last[ch] = i;

        long long left = i - last[ch];


    This always gives:

        left = i - i = 0


    Correct:

        long long left = i - last[ch];

        long long right = n - i;

        answer += left * right;

        last[ch] = i;


MISTAKE 3:

    Using a frequency array update.

    Incorrect:

        last[ch]++;


    Correct:

        last[ch] = i;


    We need the position of the character.


MISTAKE 4:

    Using the original formula for every occurrence.

    Incorrect:

        left = i + 1;


    Correct:

        left = i - last[ch];


    The original formula causes duplicate counting when
    characters repeat.


MISTAKE 5:

    Using an incorrect right boundary.

    Incorrect:

        right = n - i - 1;


    Correct:

        right = n - i;


    The current index itself is a valid ending position.


MISTAKE 6:

    Restricting future occurrences unnecessarily.

    A substring can contain the same character multiple times.

    We simply assign its contribution to the first occurrence
    inside that substring.


MISTAKE 7:

    Storing every previous occurrence in a separate vector.

    Only the nearest previous occurrence is required.

    Storing the entire history introduces unnecessary memory
    and implementation complexity.


MISTAKE 8:

    Performing multiplication using int.

    Correct:

        answer += 1LL * (i - last[ch]) * (n - i);

===============================================================================
24. WHY THIS APPROACH DOES NOT REQUIRE DYNAMIC PROGRAMMING
===============================================================================

In this approach, we calculate the complete contribution of
each occurrence directly using a combinatorial formula.


    contribution = (i - previous) * (n - i)


We do not build a recurrence for the appeal of substrings
ending at each index.

We do not require:

    - A DP table.
    - Memoisation.
    - Tabulation.
    - Recursive subproblems.
    - The previous substring appeal.


The last occurrence array allows us to retrieve a positional
boundary efficiently.

The answer variable simply accumulates independently calculated
contributions.


Therefore, this is a direct combinatorial counting solution
using last occurrence tracking.

===============================================================================
25. CONNECTION WITH THE PROBABILITY APPROACH
===============================================================================

Both approaches calculate the same mathematical quantity.

    Number of substrings containing each character.


PROBABILITY APPROACH:

    Contribution(ch) = Total Substrings - Without(ch)


CONTRIBUTION APPROACH:

    Contribution(ch) = SUM [ (i - previous) * (N - i) ]

    For every occurrence i of character ch.


Consider:

    s = "abbca"


Character 'a':

    Probability approach:

        Contribution = 15 - 6
                     = 9

    Contribution technique:

        Contribution = 1 * 5 + 4 * 1
                     = 5 + 4
                     = 9


Character 'b':

    Probability approach:

        Contribution = 15 - 4
                     = 11

    Contribution technique:

        Contribution = 2 * 4 + 1 * 3
                     = 8 + 3
                     = 11


Character 'c':

    Probability approach:

        Contribution = 15 - 7
                     = 8

    Contribution technique:

        Contribution = 4 * 2
                     = 8


Both approaches:

    Total Appeal = 9 + 11 + 8
                 = 28


MATHEMATICAL RELATIONSHIP:

    T = Total number of substrings.

    Li = Lengths of character-free segments.

    pi = Previous occurrence of a character at index i.


    T - SUM [ Li * (Li + 1) / 2 ]

                    =

    SUM [ (i - pi) * (N - i) ]


Both expressions count exactly the same set of substrings.

One uses complementary counting.

The other uses direct counting through first occurrences.

===============================================================================
26. INTERVIEW EXPLANATION
===============================================================================

"I used the contribution technique to solve this problem.

Every distinct character contributes one unit of appeal to
each substring containing it.

To avoid duplicate counting, I assign the contribution of a
character to its first occurrence inside each substring.

For a character occurring at index i, I maintain its most recent
previous occurrence using an array of size 26.

The substring must start after the previous occurrence and
must include the current index.

Therefore, the number of valid starting positions is:

    i - previousOccurrence

The substring can end at the current index or anywhere after it.

Therefore, the number of valid ending positions is:

    n - i

Using the multiplication principle, the contribution becomes:

    (i - previousOccurrence) * (n - i)

I add this contribution to the answer and update the last
occurrence of the current character.

Only the most recent occurrence is required because excluding
it automatically excludes every earlier occurrence due to the
contiguous nature of substrings.

The algorithm traverses the string once and uses an array
of size 26.

Therefore, the time complexity is O(N), and the auxiliary
space complexity is O(1)."

===============================================================================
27. FINAL REVISION CHEAT SHEET
===============================================================================

    DATA STRUCTURE:

        vector<int> last(26, -1);


    CHARACTER MAPPING:

        ch = s[i] - 'a';


    PREVIOUS OCCURRENCE:

        previous = last[ch];


    VALID SUBSTRING CONDITION:

        previous < L <= i <= R < N


    VALID STARTING INDICES:

        [previous + 1, i]


    VALID ENDING INDICES:

        [i, N - 1]


    LEFT CHOICES:

        left = i - previous


    RIGHT CHOICES:

        right = N - i


    CONTRIBUTION:

        contribution = left * right


    FINAL FORMULA:

        contribution = (i - previous) * (N - i)


    ANSWER UPDATE:

        answer += contribution;


    LAST OCCURRENCE UPDATE:

        last[ch] = i;


    FINAL ANSWER:

        SUM [ (i - previous) * (N - i) ]


    ------------------------------------------------------------

    APPROACH           : Contribution Technique
    DATA STRUCTURE     : Last Occurrence Array
    MATHEMATICS        : Multiplication Principle
    TRAVERSALS         : One

    TIME COMPLEXITY    : O(N)
    SPACE COMPLEXITY   : O(26) = O(1)

    DYNAMIC PROGRAMMING : NO
    RECURSION           : NO
    FREQUENCY ARRAY     : NO
    LAST OCCURRENCE     : YES
    HASHING BY INDEX    : YES

===============================================================================
28. PATTERN RECOGNITION FOR FUTURE DSA PROBLEMS
===============================================================================

Whenever you encounter a problem involving:

    - Sum of properties across all substrings.
    - Sum of properties across all subarrays.
    - Counting distinct elements.
    - Repeated characters.
    - Individual element contributions.
    - Previous or next occurrences.

Consider asking yourself:

    1. Can I calculate the contribution of each element directly?

    2. How many starting positions are valid?

    3. How many ending positions are valid?

    4. Can I multiply these choices to calculate the contribution?

    5. Am I counting any contribution more than once?

    6. Can I introduce a previous or next occurrence boundary?

    7. Does the nearest occurrence provide sufficient information?

    8. Can I avoid explicitly generating every substring?


THE MOST IMPORTANT PRINCIPLES TO REMEMBER:

    1. Every substring is uniquely identified by a start
       and an end index.

    2. Every distinct character contributes exactly once
       to the appeal of a substring containing it.

    3. Assigning contributions to the first occurrence inside
       each substring prevents duplicate counting.

    4. Excluding the nearest previous occurrence automatically
       excludes every older occurrence.

    5. Once an occurrence's complete contribution has been
       calculated, its older positional history can be discarded
       when a newer occurrence is encountered.

===============================================================================
                              END OF NOTES
===============================================================================
*/






// /*
// ===============================================================================
//              LEETCODE 2262 — TOTAL APPEAL OF A STRING
// ===============================================================================

// Difficulty       : Hard
// Approach         : Probability + Complementary Counting
// Concepts         : Strings, Combinatorics, Probability, Mathematics
// Time Complexity  : O(26 * N) ≈ O(N)
// Space Complexity : O(1)
// Dynamic Programming Required : NO

// ===============================================================================
// 1. PROBLEM UNDERSTANDING
// ===============================================================================

// The appeal of a string is defined as the number of DISTINCT characters
// present in that string.

// Example:

//     String = "abbca"

//     Distinct characters = {a, b, c}

//     Appeal = 3

// Our task is to calculate the sum of the appeals of ALL possible
// contiguous substrings of the given string.

// Example:

//     Input  : s = "abbca"
//     Output : 28

//     Length 1 : "a", "b", "b", "c", "a"  => 1+1+1+1+1 = 5
//     Length 2 : "ab", "bb", "bc", "ca"    => 2+1+2+2   = 7
//     Length 3 : "abb", "bbc", "bca"       => 2+2+3     = 7
//     Length 4 : "abbc", "bbca"            => 3+3       = 6
//     Length 5 : "abbca"                   => 3         = 3

//     Total Appeal = 5 + 7 + 7 + 6 + 3
//                  = 28


// Constraints:

//     1 <= s.length <= 10^5

//     s consists of lowercase English letters only.

// ===============================================================================
// 2. INITIAL IDEA AND INTUITION
// ===============================================================================

// Since the string contains only lowercase English letters, there can
// be at most 26 distinct characters.

// Our initial idea is to create a frequency array of size 26 and determine
// the probability of each character appearing in a randomly selected
// substring.

// If we know the probability of a character appearing in a substring,
// we can calculate the total number of substrings containing that
// character.

//     Contribution of a character
//         = Probability of its presence * Total number of substrings

// For example:

//     Suppose there are 100 substrings.

//     Probability of character 'a' appearing = 0.60

//     Therefore:

//         Contribution of 'a' = 0.60 * 100
//                             = 60

//     This means 60 substrings contain character 'a'.

// Similarly, we calculate the contribution of every character and
// add them together.

//     Total Appeal = Contribution of 'a'
//                  + Contribution of 'b'
//                  + Contribution of 'c'
//                  + ...
//                  + Contribution of 'z'


// WHY DOES THIS WORK?

// Every distinct character contributes exactly 1 to the appeal of
// a substring in which it appears.

// Example:

//     Substring = "abbca"

//     Contribution of 'a' = 1
//     Contribution of 'b' = 1
//     Contribution of 'c' = 1

//     Appeal = 1 + 1 + 1 = 3

// Even though 'a' and 'b' appear multiple times, each contributes
// only once to the appeal of this substring.

// Therefore, if we calculate how many substrings contain each
// individual character, their sum gives us the total appeal.

// ===============================================================================
// 3. LIMITATION OF USING ONLY A FREQUENCY ARRAY
// ===============================================================================

// Consider the following two strings:

//     String 1 = "aabb"
//     String 2 = "abab"

// Both strings have the same frequency distribution.

//     Character       String 1       String 2
//     ----------------------------------------
//         a               2              2
//         b               2              2

// Both strings have:

//     Length = 4
//     Total substrings = 10
//     Frequency of 'a' = 2
//     Frequency of 'b' = 2

// However:

//     Total appeal of "aabb" = 14
//     Total appeal of "abab" = 16

// Despite having identical frequencies, their answers are different.


// WHY?

// Because the probability of a character appearing in a substring
// depends on:

//     1. Frequency of the character.
//     2. Positions of its occurrences.
//     3. Gaps between consecutive occurrences.
//     4. Distribution of the character throughout the string.

// A traditional frequency array stores only the number of occurrences.
// It loses information about their positions.


// IMPORTANT OBSERVATION:

//     P(randomly selected character is 'a')
//         = Frequency of 'a' / Length of string

// However:

//     P(randomly selected substring contains 'a')
//         may be completely different.

// These are two different probability experiments.

// Therefore, we need to modify our initial probability idea to account
// for the arrangement of characters.

// This is where COMPLEMENTARY PROBABILITY comes into the picture.

// ===============================================================================
// 4. MATHEMATICAL CONCEPT — COMPLEMENTARY PROBABILITY
// ===============================================================================

// From basic probability theory:

//     P(A) + P(A') = 1

// Therefore:

//     P(A) = 1 - P(A')

// Where:

//     P(A)  = Probability of an event occurring.
//     P(A') = Probability of that event not occurring.


// APPLYING THIS TO OUR PROBLEM:

// Let A be the event that a randomly selected substring contains
// a particular character 'ch'.

// We assume that every possible substring, identified by its
// starting and ending indices, is equally likely to be selected.

// Then:

//     P(A)  = Probability that a substring contains 'ch'.

//     P(A') = Probability that a substring does not contain 'ch'.

// Therefore:

//     P(contains ch) = 1 - P(does not contain ch)


// We also know that:

//                      Number of favourable outcomes
//     Probability = -----------------------------------
//                       Total number of outcomes


// Let:

//     T = Total number of substrings.

//     W = Number of substrings WITHOUT character 'ch'.

//     C = Number of substrings CONTAINING character 'ch'.


// Then:

//     P(does not contain ch) = W / T


// Using complementary probability:

//     P(contains ch) = 1 - W / T

//                    = (T - W) / T


// Now, calculate the contribution of the character.

//     Contribution = P(contains ch) * T

//                  = ((T - W) / T) * T

//                  = T - W


// FINAL FORMULA:

//     +---------------------------------------------------------+
//     |                                                         |
//     |  Contribution(ch) = Total Substrings - Substrings       |
//     |                                         Without ch      |
//     |                                                         |
//     +---------------------------------------------------------+


// Hence:

//     Total Appeal = SUM of Contribution(ch)

//     For every character ch from 'a' to 'z'.


// IMPORTANT:

// Although our approach is derived using probability, we do not
// need to calculate decimal probabilities in our actual code.

// The denominator cancels out mathematically.

// This allows us to perform all calculations using integers and
// avoid floating-point precision errors.

// ===============================================================================
// 5. CALCULATING THE TOTAL NUMBER OF SUBSTRINGS
// ===============================================================================

// For a string of length N:

//     Number of substrings of length 1 = N
//     Number of substrings of length 2 = N - 1
//     Number of substrings of length 3 = N - 2

//     ...

//     Number of substrings of length N = 1


// Therefore:

//     Total = N + (N - 1) + (N - 2) + ... + 1

// Using the sum of the first N natural numbers:

//                 N * (N + 1)
//     Total = -------------------
//                        2


// Example:

//     s = "abbca"

//     N = 5

//     Total = 5 * (5 + 1) / 2
//           = 5 * 6 / 2
//           = 15


// Therefore, there are 15 possible substrings.

// NOTE:

// Two substrings with identical contents but different positions
// are counted separately.

// Example:

//     s = "bb"

//     Substrings:

//         "b"  -> Index [0, 0]
//         "b"  -> Index [1, 1]
//         "bb" -> Index [0, 1]

//     Total = 3

// ===============================================================================
// 6. CALCULATING SUBSTRINGS WITHOUT A PARTICULAR CHARACTER
// ===============================================================================

// This is the most important implementation concept.

// Suppose:

//     s = "abbca"

// We want to calculate the number of substrings that do not
// contain character 'b'.

// Mark every occurrence of 'b' as a boundary.

//     Index:      0    1    2    3    4

//     Original:   a    b    b    c    a

//     Boundary:   a    X    X    c    a


// We are left with two continuous segments:

//     Segment 1 = "a"
//     Segment 2 = "ca"


// Every substring formed entirely inside these segments is
// guaranteed to contain no 'b'.

// Segment 1:

//     Length = 1

//     Possible substrings:

//         "a"

//     Count = 1 * (1 + 1) / 2
//           = 1


// Segment 2:

//     Length = 2

//     Possible substrings:

//         "c"
//         "a"
//         "ca"

//     Count = 2 * (2 + 1) / 2
//           = 3


// Total substrings without 'b':

//     Without = 1 + 3
//             = 4


// WHY DO WE CALCULATE THE SEGMENTS SEPARATELY?

// Because joining two separate segments would cross an occurrence
// of the character we are trying to exclude.

// For example:

//     a X X c a

// We cannot combine the first 'a' with 'c' to form "ac".

// Those characters are not contiguous in the original string.

// Any substring connecting them would contain 'b'.


// GENERAL FORMULA:

// Suppose the lengths of all continuous segments that do not
// contain character 'ch' are:

//     L1, L2, L3, ..., Lk

// Then:

//                  L1 * (L1 + 1)     L2 * (L2 + 1)
//     Without = ----------------- + ----------------- + ...
//                         2                   2

// Or mathematically:

//     Without(ch) = SUM [ Li * (Li + 1) / 2 ]


// Therefore:

//     Contribution(ch) = N * (N + 1) / 2

//                        - SUM [ Li * (Li + 1) / 2 ]

// ===============================================================================
// 7. COMPLETE DRY RUN
// ===============================================================================

// Input:

//     s = "abbca"

//     N = 5

//     Total substrings = 5 * 6 / 2
//                      = 15


// -------------------------------------------------------------------------------
// CASE 1: CHARACTER 'a'
// -------------------------------------------------------------------------------

//     Original:    a    b    b    c    a

//     Boundary:    X    b    b    c    X

// Continuous segments without 'a':

//     "bbc"

//     Length = 3

// Substrings without 'a':

//     "b"
//     "b"
//     "c"
//     "bb"
//     "bc"
//     "bbc"

//     Without = 3 * 4 / 2
//             = 6

// Probability:

//     P(without a) = 6 / 15

//     P(contains a) = 1 - 6 / 15
//                   = 9 / 15
//                   = 0.60

// Contribution:

//     Contribution(a) = 0.60 * 15
//                     = 9

//     OR

//     Contribution(a) = 15 - 6
//                     = 9

//     Running Answer = 9


// -------------------------------------------------------------------------------
// CASE 2: CHARACTER 'b'
// -------------------------------------------------------------------------------

//     Original:    a    b    b    c    a

//     Boundary:    a    X    X    c    a

// Continuous segments without 'b':

//     "a"  -> Length 1
//     "ca" -> Length 2

// Substrings without 'b':

//     "a"
//     "c"
//     "a"
//     "ca"

//     Without = (1 * 2 / 2) + (2 * 3 / 2)
//             = 1 + 3
//             = 4

// Probability:

//     P(without b) = 4 / 15

//     P(contains b) = 1 - 4 / 15
//                   = 11 / 15

// Contribution:

//     Contribution(b) = (11 / 15) * 15
//                     = 11

//     OR

//     Contribution(b) = 15 - 4
//                     = 11

//     Running Answer = 9 + 11
//                    = 20


// -------------------------------------------------------------------------------
// CASE 3: CHARACTER 'c'
// -------------------------------------------------------------------------------

//     Original:    a    b    b    c    a

//     Boundary:    a    b    b    X    a

// Continuous segments without 'c':

//     "abb" -> Length 3
//     "a"   -> Length 1

//     Without = (3 * 4 / 2) + (1 * 2 / 2)
//             = 6 + 1
//             = 7

// Probability:

//     P(without c) = 7 / 15

//     P(contains c) = 1 - 7 / 15
//                   = 8 / 15

// Contribution:

//     Contribution(c) = 15 - 7
//                     = 8

//     Running Answer = 20 + 8
//                    = 28


// -------------------------------------------------------------------------------
// CASE 4: CHARACTERS 'd' TO 'z'
// -------------------------------------------------------------------------------

// These characters do not exist in our string.

// For example, consider character 'd'.

//     Original:    a    b    b    c    a

//     Boundary:    a    b    b    c    a

// The entire string is a continuous segment without 'd'.

//     Length = 5

//     Without = 5 * 6 / 2
//             = 15

//     P(contains d) = 1 - 15 / 15
//                   = 0

//     Contribution(d) = 15 - 15
//                     = 0

// Similarly, all remaining absent characters contribute 0.


// -------------------------------------------------------------------------------
// FINAL DRY RUN TABLE
// -------------------------------------------------------------------------------

//     Character    Total    Without    Probability    Contribution
//     ------------------------------------------------------------
//         a          15         6          9/15             9
//         b          15         4         11/15            11
//         c          15         7          8/15             8
//         d          15        15          0/15             0
//         .           .         .            .              .
//         .           .         .            .              .
//         z          15        15          0/15             0

//     Total Appeal = 9 + 11 + 8
//                  = 28

//     FINAL ANSWER = 28

// ===============================================================================
// 8. ALGORITHM
// ===============================================================================

// STEP 1:
//     Calculate the length of the string.

// STEP 2:
//     Calculate the total number of possible substrings.

//         total = N * (N + 1) / 2

// STEP 3:
//     Initialise the final answer to zero.

// STEP 4:
//     Iterate through every lowercase English character from 'a' to 'z'.

// STEP 5:
//     For each character, initialise:

//         length  = 0
//         without = 0

//     Where:

//         length  = Length of the current continuous segment that
//                   does not contain the target character.

//         without = Total number of substrings that do not contain
//                   the target character.

// STEP 6:
//     Traverse the complete string.

//     If the current character is different from the target character:

//         Increase the current segment length.

//         length++

//     Otherwise:

//         We have reached the end of a valid segment.

//         Calculate the number of substrings inside that segment.

//         without += length * (length + 1) / 2

//         Reset the segment length.

//         length = 0

// STEP 7:
//     After completing the traversal, process the remaining segment.

//         without += length * (length + 1) / 2

// STEP 8:
//     Apply the complementary probability formula.

//         contribution = total - without

// STEP 9:
//     Add the contribution to the final answer.

//         answer += contribution

// STEP 10:
//     Repeat the process for all 26 characters.

// STEP 11:
//     Return the final answer.

// ===============================================================================
// 9. COMPLETE C++ IMPLEMENTATION — LEETCODE READY
// ===============================================================================
// */

// class Solution {
// public:
//     long long appealSum(string s) {

//         // Store the length of the given string.
//         // Using long long prevents overflow during multiplication.
//         long long n = s.size();


//         // -------------------------------------------------------------
//         // STEP 1: Calculate the total number of possible substrings.
//         // -------------------------------------------------------------
//         //
//         // Formula:
//         //
//         //     Total = n * (n + 1) / 2
//         //
//         // This represents the total number of outcomes in our
//         // probability experiment.

//         long long total = n * (n + 1) / 2;


//         // Stores the sum of contributions of all distinct characters.
//         long long answer = 0;


//         // -------------------------------------------------------------
//         // STEP 2: Consider every possible lowercase English character.
//         // -------------------------------------------------------------
//         //
//         // Since the problem guarantees lowercase English letters,
//         // we only need to consider 26 possible characters.

//         for (char ch = 'a'; ch <= 'z'; ch++) {


//             // Stores the length of the current continuous segment
//             // that does not contain the target character 'ch'.
//             long long length = 0;


//             // Stores the total number of substrings that do not
//             // contain the target character 'ch'.
//             //
//             // This represents the number of outcomes belonging
//             // to the complementary event.
//             long long without = 0;


//             // ---------------------------------------------------------
//             // STEP 3: Traverse the string for the current character.
//             // ---------------------------------------------------------

//             for (int i = 0; i < n; i++) {


//                 // CASE 1:
//                 // The current character is different from our target.
//                 //
//                 // Therefore, it can be included in the current
//                 // continuous segment without 'ch'.

//                 if (s[i] != ch) {

//                     length++;
//                 }


//                 // CASE 2:
//                 // We encountered the target character itself.
//                 //
//                 // This character acts as a boundary and terminates
//                 // the current segment.

//                 else {

//                     // A continuous segment of length L contains:
//                     //
//                     //     L * (L + 1) / 2
//                     //
//                     // possible substrings.
//                     //
//                     // Since this entire segment excludes 'ch',
//                     // every substring formed within it also
//                     // excludes 'ch'.

//                     without += length * (length + 1) / 2;


//                     // Reset the length because the next valid
//                     // segment must begin after this boundary.

//                     length = 0;
//                 }
//             }


//             // ---------------------------------------------------------
//             // STEP 4: Process the final remaining segment.
//             // ---------------------------------------------------------
//             //
//             // The string may end without encountering another
//             // occurrence of the target character.
//             //
//             // Example:
//             //
//             //     s  = "abbca"
//             //     ch = 'b'
//             //
//             //     a X X c a
//             //
//             // The last segment "ca" must also be counted.
//             //
//             // Without this step, all substrings belonging to the
//             // trailing segment would be missed.
//             //
//             // If length is zero, this operation simply adds zero.

//             without += length * (length + 1) / 2;


//             // ---------------------------------------------------------
//             // STEP 5: Apply complementary probability.
//             // ---------------------------------------------------------
//             //
//             // P(contains ch) = 1 - P(without ch)
//             //
//             //                = 1 - (without / total)
//             //
//             // Contribution   = P(contains ch) * total
//             //
//             //                = (1 - without / total) * total
//             //
//             //                = total - without
//             //
//             // We directly use the simplified integer formula.

//             long long contribution = total - without;


//             // ---------------------------------------------------------
//             // STEP 6: Add the contribution of the current character.
//             // ---------------------------------------------------------
//             //
//             // Each substring containing 'ch' receives exactly
//             // one unit of appeal from this character.

//             answer += contribution;
//         }


//         // All 26 characters have been processed.
//         // Their combined contributions represent the total appeal
//         // of every possible substring.

//         return answer;
//     }
// };


// /*
// ===============================================================================
// 10. INTERNAL CODE DRY RUN
// ===============================================================================

// Consider:

//     s = "abbca"
//     ch = 'b'

// Initially:

//     total   = 15
//     length  = 0
//     without = 0


//     Index    s[i]    Operation              Length      Without
//     ------------------------------------------------------------
//       0       a      length++                  1            0

//       1       b      Add 1 * 2 / 2             0            1
//                      Reset length

//       2       b      Add 0 * 1 / 2             0            1
//                      Reset length

//       3       c      length++                  1            1

//       4       a      length++                  2            1


// After the inner loop:

//     length  = 2
//     without = 1

// Process the remaining segment:

//     without += 2 * (2 + 1) / 2

//     without = 1 + 3
//             = 4

// Calculate contribution:

//     contribution = total - without
//                  = 15 - 4
//                  = 11

// Therefore, character 'b' appears in exactly 11 substrings.

// ===============================================================================
// 11. PROOF OF CORRECTNESS
// ===============================================================================

// OBSERVATION 1:

// Every substring contributes exactly one unit of appeal for each
// distinct character present inside it.

// For example:

//     "aabbc"

//     Contribution of 'a' = 1
//     Contribution of 'b' = 1
//     Contribution of 'c' = 1

//     Appeal = 3


// OBSERVATION 2:

// For any character 'ch', every possible substring belongs to
// exactly one of two categories:

//     1. Substrings containing 'ch'.
//     2. Substrings not containing 'ch'.

// These categories are mutually exclusive and collectively exhaustive.

// Therefore:

//     Total = Containing(ch) + Without(ch)

// Rearranging:

//     Containing(ch) = Total - Without(ch)


// OBSERVATION 3:

// Every substring without 'ch' lies entirely inside exactly one
// maximal continuous segment that excludes 'ch'.

// For each such segment of length L:

//     Number of substrings = L * (L + 1) / 2

// Summing this value across all valid segments gives the exact
// number of substrings without 'ch'.


// OBSERVATION 4:

// Summing the number of substrings containing each character counts
// every distinct character of every substring exactly once.

// Therefore:

//     Total Appeal = SUM [ Total - Without(ch) ]

// Hence, the algorithm is correct.

// ===============================================================================
// 12. CONNECTION WITH LINEARITY OF EXPECTATION
// ===============================================================================

// This provides a more formal probability-based explanation of
// our approach.

// Suppose we select a substring uniformly at random.

// Define an indicator random variable X_ch for every character.

//     X_ch = 1, if the substring contains 'ch'.
//     X_ch = 0, otherwise.


// The appeal of the selected substring is:

//     X = X_a + X_b + X_c + ... + X_z


// Using Linearity of Expectation:

//     E[X] = E[X_a] + E[X_b] + ... + E[X_z]


// Since each variable is an indicator variable:

//     E[X_ch] = P(substring contains ch)


// Therefore:

//     Expected Appeal = SUM [ P(contains ch) ]


// We also know:

//                          Total Appeal
//     Expected Appeal = --------------------
//                         Total Substrings


// Rearranging:

//     Total Appeal = Total Substrings * Expected Appeal

//                  = T * SUM [ P(contains ch) ]

//                  = T * SUM [ 1 - Without(ch) / T ]

//                  = SUM [ T - Without(ch) ]


// This gives us exactly the same formula used in our code.


// Example:

//     s = "abbca"

//     Expected Appeal = 9/15 + 11/15 + 8/15

//                     = 28/15

//                     ≈ 1.8667


//     Total Appeal = 15 * (28/15)

//                  = 28


// IMPORTANT:

// The events of different characters appearing in a substring
// do not need to be independent.

// Linearity of expectation works even when the events are dependent.

// ===============================================================================
// 13. TIME COMPLEXITY ANALYSIS
// ===============================================================================

// Let:

//     N = Length of the string.
//     K = Number of possible characters in the alphabet.


// STEP 1:

//     Calculating total substrings.

//     Time Complexity = O(1)


// STEP 2:

//     Outer loop runs for every lowercase English character.

//     Iterations = 26


// STEP 3:

//     Inner loop traverses the complete string for every character.

//     Iterations = N


// STEP 4:

//     All operations inside the inner loop take constant time.

//     Comparison     = O(1)
//     Increment      = O(1)
//     Multiplication = O(1)
//     Addition       = O(1)
//     Reset          = O(1)


// Total Time Complexity:

//     O(1) + O(26 * N)

//     = O(26 * N)

//     = O(N)


// Since the alphabet size is fixed at 26, it is a constant.


// For maximum constraints:

//     N = 100000

//     Character comparisons = 26 * 100000

//                           = 2600000

//                           = 2.6 million


// Generalised Time Complexity:

//     O(K * N)

// For lowercase English letters:

//     O(26 * N) = O(N)

// ===============================================================================
// 14. SPACE COMPLEXITY ANALYSIS
// ===============================================================================

// Variables used:

//     n             -> O(1)
//     total         -> O(1)
//     answer        -> O(1)
//     ch            -> O(1)
//     length        -> O(1)
//     without       -> O(1)
//     i             -> O(1)
//     contribution  -> O(1)


// We do not create:

//     - Frequency arrays
//     - Hash maps
//     - Hash sets
//     - Dynamic programming tables
//     - Additional substrings
//     - Recursion stacks


// The amount of auxiliary memory remains constant regardless
// of the length of the input string.


// Auxiliary Space Complexity = O(1)


// Note:

// The standard LeetCode signature accepts the input string by value.
// The auxiliary space analysis excludes storage for the input itself.
// Passing an existing string by value can separately incur an O(N)
// copy in C++.

// ===============================================================================
// 15. WHY ARE WE USING LONG LONG?
// ===============================================================================

// Maximum possible string length:

//     N = 100000


// Total number of substrings:

//     Total = 100000 * 100001 / 2

//           = 5,000,050,000


// Maximum value of a standard signed 32-bit integer:

//     INT_MAX = 2,147,483,647


// Even the total number of substrings exceeds the capacity of int.

// Additionally, each substring can have an appeal of at most 26.

// An upper bound on the answer is:

//     26 * 5,000,050,000

//     = 130,001,300,000


// Therefore, we must use long long for:

//     - Total number of substrings.
//     - Segment length during multiplication.
//     - Number of substrings without a character.
//     - Individual contributions.
//     - Final answer.


// IMPORTANT C++ MISTAKE TO AVOID:

//     int n = s.size();

//     long long total = n * (n + 1) / 2;

// This can overflow because multiplication occurs using int
// before the result is assigned to long long.


// Correct alternatives:

//     long long n = s.size();

//     long long total = n * (n + 1) / 2;


// OR:

//     int n = s.size();

//     long long total = 1LL * n * (n + 1) / 2;

// ===============================================================================
// 16. EDGE CASES
// ===============================================================================

// CASE 1: Single character

//     Input  = "a"

//     Substrings = {"a"}

//     Output = 1


// CASE 2: All characters are identical

//     Input = "aaaa"

//     Total substrings = 4 * 5 / 2
//                      = 10

//     Every substring has an appeal of 1.

//     Output = 10


// CASE 3: All characters are distinct

//     Input = "abc"

//     Length 1 : 1 + 1 + 1 = 3
//     Length 2 : 2 + 2     = 4
//     Length 3 : 3         = 3

//     Output = 10


// CASE 4: Consecutive duplicate characters

//     Input = "aabb"

//     Contribution of 'a' = 7
//     Contribution of 'b' = 7

//     Output = 14


// CASE 5: Alternating duplicate characters

//     Input = "abab"

//     Contribution of 'a' = 8
//     Contribution of 'b' = 8

//     Output = 16


// CASE 6: Target character is absent

//     Input = "abc"
//     Target character = 'z'

//     Total   = 6
//     Without = 6

//     Contribution = 6 - 6
//                  = 0


// CASE 7: Target character occurs at the beginning

//     Input = "abcd"
//     Target character = 'a'

//     Remaining segment = "bcd"

//     Without = 3 * 4 / 2
//             = 6

//     Contribution = 10 - 6
//                  = 4


// CASE 8: Target character occurs at the end

//     Input = "abcd"
//     Target character = 'd'

//     Remaining segment = "abc"

//     Without = 6

//     Contribution = 10 - 6
//                  = 4

// ===============================================================================
// 17. COMMON MISTAKES TO AVOID
// ===============================================================================

// MISTAKE 1:

//     Using frequency / N as the probability that a substring
//     contains a character.

//     This calculates the probability of selecting that character
//     from a randomly selected position.


// MISTAKE 2:

//     Forgetting to process the remaining segment after the
//     inner loop finishes.

//     Required statement:

//         without += length * (length + 1) / 2;


// MISTAKE 3:

//     Forgetting to reset length after encountering the target
//     character.

//     Required statement:

//         length = 0;


// MISTAKE 4:

//     Declaring length and without outside the outer loop
//     without resetting them for each character.

//     Every character requires an independent calculation.


// MISTAKE 5:

//     Using int for multiplication and large results.

//     Always ensure multiplication happens using long long.


// MISTAKE 6:

//     Calculating probabilities using integer division.

//     Example:

//         9 / 15 = 0 in C++ integer arithmetic.

//     Use the simplified formula:

//         contribution = total - without;


// MISTAKE 7:

//     Joining separate character-free segments together.

//     Substrings must always be contiguous.

// ===============================================================================
// 18. INTERVIEW EXPLANATION
// ===============================================================================

// "I approached this problem using complementary probability and
// individual character contribution.

// Every distinct character contributes exactly one unit to the
// appeal of a substring in which it appears.

// Therefore, I calculate how many substrings contain each individual
// character and sum their contributions.

// Using complementary probability, the number of substrings containing
// a character is equal to the total number of substrings minus the
// number of substrings that exclude that character.

// For every character from 'a' to 'z', I traverse the string and
// identify continuous segments that do not contain that character.

// A segment of length L contributes L * (L + 1) / 2 substrings that
// exclude the character.

// I sum these values, subtract them from the total number of
// substrings and add the resulting contribution to my answer.

// Since there are only 26 lowercase English characters, the overall
// time complexity is O(26 * N), which simplifies to O(N), and the
// auxiliary space complexity is O(1).

// This approach requires no dynamic programming."

// ===============================================================================
// 19. FINAL REVISION CHEAT SHEET
// ===============================================================================

//     Total number of substrings:

//         T = N * (N + 1) / 2


//     Complementary probability:

//         P(A) = 1 - P(A')


//     Probability of character presence:

//         P(contains ch) = 1 - Without(ch) / T


//     Substrings inside a valid segment:

//         Count = L * (L + 1) / 2


//     Total substrings excluding a character:

//         Without(ch) = SUM [ Li * (Li + 1) / 2 ]


//     Contribution of a character:

//         Contribution(ch) = T - Without(ch)


//     Expected appeal:

//         E[Appeal] = SUM [ P(contains ch) ]


//     Final answer:

//         Total Appeal = SUM [ T - Without(ch) ]


//     -----------------------------------------------------------

//     APPROACH          : Complementary Probability
//     COUNTING METHOD   : Complementary Counting
//     MATHEMATICS       : Combinatorics + Linearity of Expectation

//     TIME COMPLEXITY   : O(26 * N) = O(N)
//     AUXILIARY SPACE   : O(1)

//     DYNAMIC PROGRAMMING : NO
//     RECURSION           : NO
//     HASHING             : NO
//     FREQUENCY ARRAY     : NO
//     FLOATING POINT      : NO

// ===============================================================================
// 20. PATTERN RECOGNITION FOR FUTURE DSA PROBLEMS
// ===============================================================================

// Whenever a problem asks you to calculate the total number of
// substrings or subarrays satisfying a particular condition,
// consider asking yourself:

//     1. Can I calculate the total number of possible outcomes?

//     2. Is calculating the complementary event easier?

//     3. Can I divide the input into independent continuous segments?

//     4. Can I calculate the contribution of each individual element?

//     5. Can I derive a mathematical formula instead of explicitly
//        generating every possible substring or subarray?

//     6. Can probability and linearity of expectation help simplify
//        the problem?


// CORE PRINCIPLE TO REMEMBER:

//     Favourable Outcomes = Total Outcomes - Unfavourable Outcomes


// This is the fundamental idea behind the entire solution.

// ===============================================================================
// */