
class Solution {
public:
    long long lcm(long long a, long long b) {

        // LCM calculate karte waqt long long use karna hai,
        // because a, b, c can be as large as 10^9.
        // LCM(a,b) can exceed the range of int.

        // Formula:
        // LCM(a,b) = (a * b) / GCD(a,b)
        // Multiplication overflow avoid karne ke liye
        // pehle a ko GCD se divide kar rahe hain.

        return (a / gcd(a, b)) * b;
    }

    long long gcd(long long a, long long b) {

        // Euclidean Algorithm use karke GCD find karenge.

        // Base case:
        // Agar b = 0 hai, toh a hi GCD hoga.

        if (b == 0) {
            return a;
        }

        // Euclidean Algorithm:
        // GCD(a,b) = GCD(b, a % b)
        // Recursively smaller values ke saath GCD calculate karenge.

        return gcd(b, a % b);
    }

    int nthUglyNumber(int n, int a, int b, int c) {

        // INTUITION:
        //
        // Ugly number woh hai jo a, b ya c se divisible ho.
        //
        // Humein nth ugly number find karna hai.
        //
        // Brute force mein ek-ek number check karne ki zarurat nahi hai.
        // Instead, hum Binary Search on Answer use karenge.
        //
        // Is question mein 3 concepts combine hue hain:
        // 1. Binary Search on Answer
        // 2. LCM and GCD
        // 3. Inclusion-Exclusion Principle


        // STEP 1: Calculate LCM

        // Common multiples ko identify karne ke liye
        // humein pairs ka LCM calculate karna padega.

        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);

        // Teeno numbers ka LCM calculate karenge.
        // Iski help se teeno se divisible numbers count karenge.

        long long abc = lcm(ab, c);


        // STEP 2: Initialize Binary Search Range

        // Result guaranteed hai [1, 2 * 10^9] ke range mein.
        // Isliye isi range mein binary search perform karenge.

        long long low = 1;
        long long high = 2e9;


        // STEP 3: Binary Search on Answer

        // Humein saare ugly numbers generate nahi karne hain.
        // Sirf ye check karna hai ki kisi number x tak
        // at least n ugly numbers present hain ya nahi.
        //
        // Agar count >= n hai:
        // Toh x answer ho sakta hai ya answer x se chhota ho sakta hai.
        // Isliye left half mein search karenge.
        //
        // Agar count < n hai:
        // Toh humein aur bade numbers check karne honge.
        // Isliye right half mein search karenge.

        while (low < high) {

            long long mid = low + (high - low) / 2;


            // STEP 4: Count Ugly Numbers From 1 to mid

            // Ugly number woh hai jo a, b ya c mein se
            // kisi ek se divisible ho.

            // a se divisible numbers = mid / a
            // b se divisible numbers = mid / b
            // c se divisible numbers = mid / c

            // Initially teeno counts add karenge.

            // count = (mid/a) + (mid/b) + (mid/c)


            // PROBLEM:
            // Kuch numbers multiple conditions satisfy karte hain.
            //
            // Example:
            // Agar a = 2 aur b = 3 hai,
            // toh 6 dono se divisible hai.
            //
            // Isliye 6 do baar count ho jayega.
            // Humein duplicate counting avoid karni hai.


            // STEP 5: Inclusion-Exclusion Principle

            // Pairwise common multiples ko subtract karenge:
            //
            // mid / lcm(a,b)
            // mid / lcm(b,c)
            // mid / lcm(a,c)
            //
            // Lekin jo numbers teeno se divisible hain,
            // unhe subtract karte waqt extra subtract kar diya.
            //
            // Isliye teeno ka common multiple ek baar add karenge:
            //
            // mid / lcm(a,b,c)

            // Final formula:
            //
            // count = (mid/a) + (mid/b) + (mid/c)
            //         - (mid/ab) - (mid/bc) - (mid/ac)
            //         + (mid/abc)

            // This is called Inclusion-Exclusion Principle.

            long long count =
                (mid / a) + (mid / b) + (mid / c)
                - (mid / ab) - (mid / bc) - (mid / ac)
                + (mid / abc);


            // STEP 6: Update Binary Search Range

            // Agar mid tak at least n ugly numbers hain,
            // toh mid ek possible answer hai.
            //
            // Lekin humein smallest possible number chahiye.
            // Isliye answer ko discard nahi karenge.
            // High = mid rakhenge aur left side search karenge.

            if (count >= n) {
                high = mid;
            }

            // Agar mid tak n ugly numbers nahi mile,
            // toh answer definitely mid se bada hoga.
            // Isliye low ko mid + 1 kar denge.

            else {
                low = mid + 1;
            }
        }


        // STEP 7: Return Answer

        // Loop tab terminate hoga jab low == high ho jayega.
        // Is point par humein smallest number mil chuka hai
        // jiske tak at least n ugly numbers present hain.
        //
        // Therefore, low hi nth ugly number hai.

        return low;


        // TIME COMPLEXITY:
        //
        // Binary Search:
        // O(log(2 * 10^9))
        //
        // GCD using Euclidean Algorithm:
        // O(log M), where M = max(a,b,c)
        //
        // LCM calculate karne ke liye GCD ka use hota hai.
        // Har binary search iteration mein count calculate karne ke liye
        // constant number of arithmetic operations perform hote hain.
        //
        // Overall:
        // O(log R + log M)
        //
        // R = Binary Search Range
        // M = Maximum input value


        // SPACE COMPLEXITY:
        //
        // O(log M) auxiliary space due to recursive GCD calls.
        // Binary Search and baaki calculations ke liye
        // sirf constant number of variables use ho rahe hain.
    }
};
