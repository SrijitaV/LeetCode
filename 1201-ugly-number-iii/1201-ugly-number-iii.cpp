class Solution {
public:
    long long lcm(long long a, long long b) {
        // LCM calculate karte waqt long long use karna hai, because a, b, c can
        // be as large as 10^9

        return (a / gcd(a, b)) * b;
    }

    long long gcd(long long a, long long b) {
        if (b == 0) {
            return a;
        }
        return gcd(b, a % b);
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        // inutition

        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);

        long long abc = lcm(ab, c);

        long long low = 1;
        long long high = 2e9;

        // Ugly number woh hai jo a, b ya c se divisible ho.

        // there is no need to find out all the ugly numbers
        // only need to find until nth number

        // Kya x tak at least n ugly numbers hain?
        // Agar haan, toh answer x ya x se chhota hoga.
        // Agar nahi, toh answer x se bada hoga.
        while (low < high) {

            long long mid = low + (high - low) / 2;

            // a se divisible numbers = x/a
            // b se divisible numbers = x/b
            // c se divisible numbers = x/c

            // Initially hum add karenge:
            // count = \frac{x}{a} + \frac{x}{b} + \frac{x}{c}

            // Jo numbers multiple conditions satisfy karte hain, woh multiple
            // times count ho jaate hain.

            // Isliye humein common multiples subtract karne padenge.
            // count = \frac{x}{a} + \frac{x}{b} + \frac{x}{c} -
            // \frac{x}{lcm(a,b)} - \frac{x}{lcm(b,c)} - \frac{x}{lcm(a,c)}

            // Lekin jo numbers teeno se divisible hain, unhe humne zyada
            // subtract kar diya. Isliye unhe ek baar add karenge.
            // + \frac{x}{lcm(a,b,c)}

            // This is called Inclusion-Exclusion Principle.

            long long count = (mid / a) + (mid / b) + (mid / c) - (mid / ab) -
                              (mid / bc) - (mid / ac) + (mid / abc);

            // Jab count >= n ho jaaye, hum left side search karenge.
            if (count >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }
        return low;
    }
};