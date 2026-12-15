/*
    LeetCode 1992 - Find All Groups of Farmland

    Approach: Matrix Traversal + In-Place Visited Marking

    1. Poori matrix ko row-wise traverse karenge.

    2. Agar current cell ki value 0 hai toh skip karenge.

    3. Agar current cell ki value 1 hai toh iska matlab humein
       ek naya farmland group mila hai aur current cell (i, j)
       uska top-left corner hoga.

    4. Kyunki question mein guaranteed hai ki har farmland group
       rectangular shape ka hoga, isliye humein sirf uska
       bottom-right corner find karna hai.

    5. Rightmost column find karne ke liye row fix rakhenge
       aur right side move karenge jab tak 1 mil raha hai.

    6. Bottommost row find karne ke liye column fix rakhenge
       aur neeche move karenge jab tak 1 mil raha hai.

    7. Dono while loops terminate hone ke baad hum actual
       boundary se ek step aage pahunch chuke honge.
       Isliye c1-- aur r1-- karenge.

    8. Top-left aur bottom-right corner ke coordinates
       {i, j, r1, c1} result mein store karenge.

    9. Current farmland group ke saare 1s ko 0 mark kar denge
       taaki same farmland group dobara process na ho.

    10. Finally result return kar denge.
*/

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {

        int m = land.size();    // m = Total number of rows
        int n = land[0].size(); // n = Total number of columns

        // Saare farmland groups ke coordinates store karne ke liye
        vector<vector<int>> result;

        // Poori matrix ko row-wise traverse karenge
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                // Agar 0 mila toh skip karenge kyunki ya toh
                // ye forest hai ya already visited farmland hai
                if (land[i][j] == 0) {
                    continue;
                }

                // Yahan tak aaye matlab humein 1 mila hai.
                // Kyunki hum row-wise traverse kar rahe hain aur
                // previously visited farmland ko 0 mark kar rahe hain,
                // isliye (i, j) current group ka top-left corner hoga.

                // Ab humein bottom-right corner (r1, c1) find karna hai.

                // STEP 1: Rightmost column find karna

                // Initially maan lete hain ki current column j
                // hi rightmost column hai
                int c1 = j;

                // i fix hai matlab row same rahegi.
                // c1++ matlab column change ho raha hai,
                // yaani hum right side move kar rahe hain.
                //
                // c1 < n          -> Matrix ki boundary ke andar hain
                // land[i][c1] == 1 -> Abhi bhi farmland ka part hain
                //
                // Jab tak dono conditions true hain,
                // tab tak right side move karte rahenge.
                while (c1 < n && land[i][c1] == 1) {
                    c1++;
                }

                // STEP 2: Bottommost row find karna

                // Initially maan lete hain ki current row i
                // hi bottommost row hai
                int r1 = i;

                // j fix hai matlab column same rahega.
                // r1++ matlab row change ho rahi hai,
                // yaani hum neeche move kar rahe hain.
                //
                // r1 < m          -> Matrix ki boundary ke andar hain
                // land[r1][j] == 1 -> Abhi bhi farmland ka part hain
                //
                // Jab tak dono conditions true hain,
                // tab tak neeche move karte rahenge.
                while (r1 < m && land[r1][j] == 1) {
                    r1++;
                }

                // STEP 3: Actual bottom-right corner find karna

                // c1 wala while loop 2 reasons se terminate ho sakta hai:
                //
                // 1. c1 == n, matlab matrix ki boundary cross ho gayi.
                // 2. land[i][c1] == 0, matlab farmland khatam ho gaya.
                //
                // Dono cases mein c1 actual rightmost column se
                // ek step aage badh chuka hai.
                // Isliye ek step peeche aayenge.
                c1--;

                // Similarly, r1 wala while loop bhi tab terminate hoga
                // jab ya toh r1 == m ho jaaye ya land[r1][j] == 0 mile.
                //
                // r1 bhi actual bottommost row se ek step aage
                // badh chuka hai, isliye ek step peeche aayenge.
                r1--;

                // NOTE: Directly c1-- aur r1-- karna safe hai kyunki
                // land[i][j] == 1 hai, toh dono while loops at least
                // ek baar execute honge, even for a single-cell farmland.
                // Isliye separately 0 check karne ki zarurat nahi hai.

                // STEP 4: Coordinates result mein store karna

                // i  -> Topmost row
                // j  -> Leftmost column
                // r1 -> Bottommost row
                // c1 -> Rightmost column
                //
                // (i, j)   -> Top-left corner
                // (r1, c1) -> Bottom-right corner

                result.push_back({i, j, r1, c1});

                // STEP 5: Current farmland group ko visited mark karna

                // k = i se r1 tak, yaani top row se bottom row tak
                // l = j se c1 tak, yaani left column se right column tak
                //
                // <= isliye use kar rahe hain kyunki bottommost row
                // aur rightmost column ko bhi include karna hai.

                for (int k = i; k <= r1; k++) {
                    for (int l = j; l <= c1; l++) {

                        // Current farmland group ke saare 1s ko
                        // 0 mark kar denge taaki future traversal
                        // mein same group dobara process na ho.
                        land[k][l] = 0; // Visited
                    }
                }
            }
        }

        return result;
    }
};

/*
    TIME COMPLEXITY (TC): O(m * n)

    Where,
    m = Total number of rows
    n = Total number of columns

    1. Outer two for loops poori matrix ko traverse karte hain.
       TC = O(m * n)

    2. Dono while loops current farmland group ki width aur
       height find karte hain.

    3. Inner two for loops current farmland group ke saare
       cells ko visited mark karte hain.

    Ab question ye hai ki itne saare nested loops hone ke
    baad bhi TC O(m * n) kaise hai?

    Kyunki ek baar kisi farmland group ko process karne ke
    baad hum uske saare 1s ko 0 mark kar dete hain.

    Isliye same farmland group ke liye while loops aur
    visited marking wale loops dobara execute nahi honge.

    Har cell ko maximum constant number of times access
    kiya ja raha hai.

    Overall TC = O(m * n) + O(m * n) + O(m * n)
               = O(3 * m * n)
               = O(m * n)


    SPACE COMPLEXITY (SC): O(1) Auxiliary Space

    Humne koi extra visited matrix, array, queue ya
    recursion stack use nahi kiya hai.

    Original input matrix mein hi 1s ko 0 mark karke
    visited cells track kar rahe hain.

    Sirf kuch variables use kiye hain jaise
    m, n, i, j, r1, c1, k aur l.

    Isliye Auxiliary Space Complexity = O(1)

    Output Space = O(K)

    Where,
    K = Total number of farmland groups

    Har farmland group ke liye 4 coordinates store kar rahe hain.

    Output Space = O(4 * K) = O(K)

    Worst-case Output Space = O(m * n)


    FINAL COMPLEXITY:

    Time Complexity      : O(m * n)
    Auxiliary Space      : O(1)
    Output Space         : O(K)
    Total Space (worst)  : O(m * n)
*/