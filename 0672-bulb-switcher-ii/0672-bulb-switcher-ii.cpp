class Solution {
public:
    int flipLights(int n, int presses) {

        /*
        IMPORTANT OBSERVATIONS:

        1. Pressing the same button twice cancels its effect
           and restores the previous configuration.

        2. The order of pressing buttons does not matter.
           Pressing B1 followed by B2 produces the same
           result as pressing B2 followed by B1.

        3. Button 1 is equivalent to pressing Button 2 and
           Button 3 together because flipping all even and
           odd bulbs is equivalent to flipping all bulbs.

        4. Therefore, we have only three independent operations.
           Each operation can have an even or odd press count.
           Hence, the maximum number of possible configurations
           is 2^3 = 8, regardless of the number of bulbs.

        5. We must perform exactly the given number of presses.
        */


        // CASE 1: No button presses are allowed.
        if (presses == 0) {

            // Initially, all bulbs are ON.
            // Since no button is pressed, the initial
            // configuration remains unchanged.
            // Therefore, only one configuration is possible,
            // regardless of the number of bulbs.

            return 1;
        }


        // CASE 2: Exactly one button press is allowed.
        if (presses == 1) {

            // CASE 2.1: There are either one or two bulbs.
            if (n <= 2) {

                /*
                When n = 1:
                Initial configuration = 1

                B1 -> 0
                B2 -> 1
                B3 -> 0
                B4 -> 0

                Unique configurations = {0, 1}
                Total = 2

                When n = 2:
                Initial configuration = 11

                B1 -> 00
                B2 -> 10
                B3 -> 01
                B4 -> 01

                Unique configurations = {00, 10, 01}
                Total = 3

                Some buttons produce identical configurations
                because there are too few bulbs to distinguish
                their effects.

                Since n = 1 gives 2 configurations and
                n = 2 gives 3 configurations, both cases
                can be represented using n + 1.
                */

                return n + 1;
            }

            // CASE 2.2: There are three or more bulbs.
            else {

                /*
                When n = 3:
                Initial configuration = 111

                B1 -> 000
                B2 -> 101
                B3 -> 010
                B4 -> 011

                All four buttons produce different configurations.

                Since there are only four buttons and exactly
                one press is allowed, we can obtain at most
                four unique configurations.

                Adding more bulbs cannot make these four
                configurations identical because their first
                three bulbs are already different.
                */

                return 4;
            }
        }


        // At this point, presses must be greater than or
        // equal to 2 because the previous conditions have
        // already handled 0 and 1 press.


        // CASE 3: One or two bulbs with at least two presses.
        if (n <= 2) {

            /*
            When n = 1:
            A single bulb can have only two possible states.

            Possible configurations = {0, 1}

            Both configurations are achievable.
            Button 2 has no effect because there is no
            even-numbered bulb, so it can also be used
            to complete any additional required presses.

            Total = 2

            When n = 2:
            Two bulbs can have a maximum of 2^2 = 4 states.

            Initial configuration = 11

            B1 + B1 -> 11
            B1 + B2 -> 01
            B1 + B3 -> 10
            B2 + B3 -> 00

            Possible configurations = {00, 01, 10, 11}

            All four possible configurations are achievable
            using exactly two presses.

            Any additional press of Button 1 simply rearranges
            these four configurations, so all four remain
            achievable for any number of presses greater than 2.

            Since n = 1 gives 2 configurations and
            n = 2 gives 4 configurations, both cases
            can be represented using 2 * n.
            */

            return 2 * n;
        }


        // At this point, we know that:
        // n >= 3 and presses >= 2.


        // CASE 4: Three or more bulbs with exactly two presses.
        if (presses == 2) {

            /*
            There are four buttons and exactly two presses.

            Total possible sequences = 4 * 4 = 16.

            However, some sequences produce identical
            configurations.

            POSSIBILITY 1: Pressing the same button twice.

            B1 + B1
            B2 + B2
            B3 + B3
            B4 + B4

            Pressing the same button twice cancels its effect.
            All four sequences restore the initial configuration.

            Unique configurations = 1


            POSSIBILITY 2: Pressing two different buttons.

            Since the order of pressing buttons does not matter,
            B1 + B2 is equivalent to B2 + B1.

            Therefore, we need to choose two different
            buttons from four available buttons.

            Number of combinations = 4C2 = 6.

            For n = 3, starting from 111:

            B1 + B2 -> 010
            B1 + B3 -> 101
            B1 + B4 -> 100
            B2 + B3 -> 000
            B2 + B4 -> 001
            B3 + B4 -> 110

            All six combinations produce distinct configurations
            and are different from the initial configuration.

            These configurations remain distinct for n > 3
            because their first three bulbs are already different.

            Total unique configurations = 1 + 6 = 7.
            */

            return 7;
        }


        // CASE 5: Three or more bulbs with three or more presses.

        /*
        At this point, all previous conditions have failed.

        Therefore:
        n >= 3 and presses >= 3.

        We know that Button 1 is equivalent to pressing
        Button 2 and Button 3 together.

        B1 = B2 XOR B3

        Hence, only three independent operations exist:
        B2, B3 and B4.

        Each independent operation has two effective possibilities:

        1. Pressed an even number of times -> No change.
        2. Pressed an odd number of times  -> Flipped.

        Maximum possible configurations = 2 * 2 * 2 = 8.

        For n = 3, all eight configurations can be achieved
        using exactly three presses.

        Initial configuration = 111

        B1 + B1 + B1 -> 000
        B1 + B3 + B4 -> 001
        B1 + B1 + B3 -> 010
        B1 + B1 + B4 -> 011
        B2 + B3 + B4 -> 100
        B1 + B1 + B2 -> 101
        B1 + B2 + B4 -> 110
        B1 + B2 + B3 -> 111

        All eight configurations are distinct.

        Adding more bulbs cannot increase the answer because
        there are still only three independent operations.

        Performing additional presses cannot reduce the number
        of reachable configurations because pressing Button 1
        on every reachable configuration simply rearranges
        the same eight configurations.

        Therefore, for any n >= 3 and presses >= 3,
        exactly eight unique configurations are possible.
        */

        return 8;

        /*
        TIME COMPLEXITY: O(1)
        Only a fixed number of conditions are evaluated,
        regardless of the values of n and presses.

        SPACE COMPLEXITY: O(1)
        No additional data structures or simulation are required.

        CONCEPTS USED:
        - Mathematical observations
        - Pattern recognition
        - Combinatorics
        - XOR properties
        - Parity (odd and even)
        - Commutativity
        - Cancellation of repeated operations
        */
    }
};