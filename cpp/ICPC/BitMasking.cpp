#include <bits/stdc++.h>
using namespace std;
vector<long long> Represntation(long long n, int base = 2)
{

    vector<long long> ans;
    while (n > 0)
    {
        ans.push_back(n % base);
        n /= base;
    }
    reverse(ans.begin(), ans.end());
    return ans;
}
bool CheckEven(int n)
{
    return (n & 1) == 0;
    // as eny number
    /*
    n = a1 * 2^ k + a2 * 2^k-1 + .... + an * 2^0

    from a1 ---> a(n-1) --> all are even numbers as they are multiplied by 2
    so who will decide even or odd is an only
    if an = 0 --> even
    if an = 1 --> odd
    2^0 = 1
    so we can check an by doing and operation with 1
    1 --> 000.....0001
    n & 1 --> will give an only
    */
}
void BitWiseOperations()
{
    /*
    & --> and operation
    | --> or operation
    ^ --> xor operation
    ~ --> not operation / complement
    << --> left shift add zeros in right ex : (3 (11) << 2 = 12 (1100))
    or left shif t multiply by power of two
    3 << 2 --> 3 * 2^2 = 12
    >> --> right shift remove bits from right ex : (12 (1100) >> 2 = 3 (11))
    or right shift divide by power of two


    int --> 2^0 --> 2^31
    long long --> 2^0 --> 2^63
    */
    /*
    1 << 60 --> 2^60
    but be carful as 1 is int by default so it can cause overflow
     so use 1LL << 60
     bitwise operations are faster than arithmetic operations and
     always take less prioerity than arithmetic operations
     n & 2 == 0 --> check first then make bitwise and
     n & 0 --> make bitwise after chesk
     (n & 2 ) == 0 --> correct way
    */
}
bool Check_1_or_0_for_position(long long n, long long pos)
{
    /**
     *
     * Called -->   Check if a bit is set
     */
    /*
    Left Shift --> <<
    Right Shift --> >>

    n << k --> n * 2^k
    n >> k --> n / 2^k
    1010[1]1000 we need to ckeck 4th bit from right
    n = 101011000
    mask = 000010000 (1 << 4) --> left shift 1 by (4) positions
    n & mask --> 000010000 --> not equal to 0 --> 4th
    */
    /*
    there is another way to check
    to swap the bit at i position to the first position we can right shift by i positions
    then we can check the first bit only by anding with 1
    */
    bool way_right = (n >> pos) & 1;
    bool way_left = (n & (1LL << pos)) != 0;
    return way_left;
}
void Change_Bit_in_position_to_opositr(long long n, long long pos)
{
    /**
     * n = 1011[0]011
     * note 0 ^ 1 --> 1
     * note 1 ^ 1 --> 0
     * bit ^ 1 ---> oposite bit
     * bit ^ 0   ---> bit (0 ^ 0 --> 0 && 1 ^ 0 --> 1)
     * 1011[0]011 --> 1011[1]011
     *  = 1011[0]011 ^ 0000[1]000 --> 1011[1]011
     * n ^ (1ll << position)
     */
    long long togglebit = n ^ (1LL << pos);
}
bool CheckPowerOfTwo(long long n)
{
    /**
     * n = 2^k
     * n in binary --> 1000....000 (k zeros)
     * n - 1 --> 0111....111 (k ones)
     * n & (n-1) --> 0000....000
     * as Power of 0 ---> 1 --> (1) in binary
     * Power of 1 ---> 2 --> (10) in binary
     * Power of 2 ---> 4 --> (100) in binary
     * Power of 3 ---> 8 --> (1000) in binary
     * notice that we always make shift by 1 to get next power of two
     * and there is only bit 1 in the binary representation of power of two
     *
     * we can do this using Binary Representation function also
     * or built in function __builtin_popcountll(n) == 1
     *
     * there is another way also
     * n & (n - 1) == 0
     * as always like 8 --> 1000
     *     * 7 --> 0111
     *   * n & (n - 1) --> 0000 that is there is only 1
     */
    return __builtin_popcountll(n) == 1; // count of set bits is 1
}
int Count_ones(long long n)
{
    return __builtin_popcountll(n);
}
long long CalcModlusOfPowerOfTwo(long long n, long long k)
{
    /*
    n = 101101101
    we need to calc n % 2^4
    we n = (a1 * 2^8 + a2 * 2^7 + a3 * 2^6 + a4 * 2^5 + a5 * 2^4 + others)
    n - (others) % 2 ^ 4 == 0 always
    so the remiander is always others
    others = a6 * 2^3 + a7 * 2^2 + a8 * 2^1 + a9 * 2^0
    as a % b and a < b --> a is the remiander
    so the result is the number of ones in last k positions
    which can be obtained by anding with (2^k - 1)
    101101101 & (000001111) = 000001101 (last 4 bits)
     */
    long long mod = n & ((1LL << k) - 1);

    return mod;
}
long long XOR_All_Numbers_From_1_to_N(long long n)
{
    /*
    We want to calculate:
        1 XOR 2 XOR 3 XOR ... XOR n

    Important observation:
    XOR has a very special pattern when applied
    on consecutive numbers starting from 1.

    Let's write the XOR results manually:

    n = 1  -> 1
    n = 2  -> 1 ^ 2 = 3
    n = 3  -> 1 ^ 2 ^ 3 = 0
    n = 4  -> 1 ^ 2 ^ 3 ^ 4 = 4

    n = 5  -> result = 1
    n = 6  -> result = 7
    n = 7  -> result = 0
    n = 8  -> result = 8

    From the pattern above, we notice something VERY IMPORTANT:

    The result depends only on (n % 4)

    Because XOR results repeat every 4 numbers.

    ---------------------------------------------
    If n % 4 == 0  -> result = n
    If n % 4 == 1  -> result = 1
    If n % 4 == 2  -> result = n + 1
    If n % 4 == 3  -> result = 0
    ---------------------------------------------

    Why does this happen?
    Because XOR cancels equal numbers:
        x ^ x = 0
    and:
        x ^ 0 = x

    So numbers form repeating XOR blocks of size 4.
    */

    long long result;

    if (n % 4 == 0)
    {
        // Example: n = 4, 8, 12 ...
        result = n;
    }
    else if (n % 4 == 1)
    {
        // Example: n = 1, 5, 9 ...
        result = 1;
    }
    else if (n % 4 == 2)
    {
        // Example: n = 2, 6, 10 ...
        result = n + 1;
    }
    else
    {
        // Example: n = 3, 7, 11 ...
        result = 0;
    }

    return result;
}
int Prefix_XOR(vector<long long> &v, int l, int r)
{
    /*
    This function returns the XOR of elements
    from index l to index r (inclusive)
    using the Prefix XOR technique.

    ------------------------------------------
    What is Prefix XOR?
    ------------------------------------------
    Prefix XOR at index i means:
        pfx_xor[i] = v[0] ^ v[1] ^ v[2] ^ ... ^ v[i]

    So pfx_xor stores cumulative XOR values.

    Example:
    v = [5, 3, 7, 2]

    Prefix XOR array will be:
    index:     0   1   2   3
    v:         5   3   7   2
    pfx_xor:   5   6   1   3

    Explanation:
    pfx_xor[0] = 5
    pfx_xor[1] = 5 ^ 3 = 6
    pfx_xor[2] = 6 ^ 7 = 1
    pfx_xor[3] = 1 ^ 2 = 3

    ------------------------------------------
    Why does Prefix XOR work for range queries?
    ------------------------------------------
    Because XOR has two important properties:

    1) x ^ x = 0        (number cancels itself)
    2) x ^ 0 = x        (zero does nothing)

    ------------------------------------------
    How to get XOR from l to r?
    ------------------------------------------

    Case 1: l == 0
        XOR(0 → r) = pfx_xor[r]

    Case 2: l > 0
        XOR(l → r) = pfx_xor[r] ^ pfx_xor[l - 1]

    Why?
    Because:
        pfx_xor[r] = v[0] ^ v[1] ^ ... ^ v[l-1] ^ v[l] ^ ... ^ v[r]
        pfx_xor[l-1] = v[0] ^ v[1] ^ ... ^ v[l-1]

    XOR them together:
        Everything before l cancels out
        Only v[l] ^ ... ^ v[r] remains

    ------------------------------------------
    Example:
    ------------------------------------------
    v = [5, 3, 7, 2]

    Query: l = 1 , r = 3
    Expected result:
        3 ^ 7 ^ 2 = 6

    Using prefix:
        pfx_xor[3] = 3
        pfx_xor[0] = 5
        3 ^ 5 = 6   ✅

    ------------------------------------------
    Time Complexity:
        O(n) to build prefix
        O(1) per query

    Space Complexity:
        O(n) for prefix array
    */

    int n = v.size();

    // Prefix XOR array
    vector<int> pfx_xor(n, 1);

    // Build prefix XOR
    for (int i = 0; i < v.size(); i++)
    {
        if (i == 0)
        {
            // First element is the same as the array's first value
            pfx_xor[i] = v[0];
        }
        else
        {
            // XOR current value with previous prefix XOR
            pfx_xor[i] = pfx_xor[i - 1] ^ v[i];
        }
    }

    // If l is not zero, remove the XOR of elements before l
    if (l != 0)
        return pfx_xor[r] ^ pfx_xor[l - 1];
    else
        // If l == 0, just return prefix at r
        return pfx_xor[r];
}
long long CalcPrefixOR_AND_BitWise(vector<int> &v, int l, int r)
{
    int n = v.size();

    // v_bits[bit][i]:
    // how many times 'bit' appears as 1 from index 0 to i
    vector<vector<int>> v_bits(31, vector<int>(n));

    // Build prefix sums for every bit
    for (int i = 0; i < n; i++)
    {
        for (int bit = 0; bit <= 30; bit++)
        {
            // Extract the current bit (0 or 1)
            int curr = ((v[i] >> bit) & 1);

            // Prefix sum construction
            if (i == 0)
                v_bits[bit][i] = curr;
            else
                v_bits[bit][i] = v_bits[bit][i - 1] + curr;
        }
    }

    long long sum_or = 0;  // final OR value
    long long sum_and = 0; // final AND value

    // Length of the range [l, r]
    int len = r - l + 1;

    // Evaluate OR and AND bit by bit
    for (int bit = 0; bit <= 30; bit++)
    {
        /*
        Count number of ones in this bit
        inside the range [l, r]
        */
        int ones;
        if (l > 0)
            ones = v_bits[bit][r] - v_bits[bit][l - 1];
        else
            ones = v_bits[bit][r];

        /*
        OR condition:
        If there is at least one '1' in the range,
        this bit contributes to OR result.
        */
        if (ones >= 1)
            sum_or |= (1LL << bit);

        /*
        AND condition:
        If all numbers in the range have this bit as '1',
        then ones == length of the range.
        */
        if (ones == len)
            sum_and |= (1LL << bit);
    }

    /*
    Currently the function returns OR result.
    You can return sum_and instead if needed,
    or return both depending on the problem.
    */
    return sum_or;
    /*
    ===================== VISUAL EXAMPLE =====================

    v = [4, 20, 3, 9, 1, 9, 7]
    indices: 0   1   2   3   4   5   6

    Binary representation (only bits 0 → 4 shown):

                4   20   3   9   1   9   7
              --------------------------------
    bit 2^0 :   0    0    1   1   1   1   1
    bit 2^1 :   0    0    1   0   0   1   1
    bit 2^2 :   1    0    0   0   0   0   1
    bit 2^3 :   0    1    0   1   0   1   0
    bit 2^4 :   0    1    0   0   0   0   0

    Suppose query range is:
        l = 2 , r = 5
        elements = [3, 9, 1, 9]

    -----------------------------------------------------------
    Now we check each bit inside range [l, r]:

    bit 2^0 :  1  1  1  1   → ones = 4
        OR  : ones >= 1        → bit = 1
        AND : ones == length   → bit = 1

    bit 2^1 :  1  0  0  1   → ones = 2
        OR  : ones >= 1        → bit = 1
        AND : ones == length   → bit = 0

    bit 2^2 :  0  0  0  0   → ones = 0
        OR  : ones >= 1        → bit = 0
        AND : ones == length   → bit = 0

    bit 2^3 :  0  1  0  1   → ones = 2
        OR  : ones >= 1        → bit = 1
        AND : ones == length   → bit = 0

    bit 2^4 :  0  0  0  0   → ones = 0
        OR  : ones >= 1        → bit = 0
        AND : ones == length   → bit = 0

    -----------------------------------------------------------
    Final results for range [2, 5]:

        OR  = 1 1 0 1 1 (binary) = 27
        AND = 0 0 0 0 1 (binary) = 1

    ==========================================================
    */
}
void Explain_Prefix_AND_DECREASING_OR_INCREASING_Behavior()
{
    /*
    =========================================================
    WHY PREFIX AND IS ALWAYS DECREASING
    WHY PREFIX OR  IS ALWAYS INCREASING
    =========================================================

    ---------------------------------------------------------
    First: What is Prefix AND?
    ---------------------------------------------------------
    prefix_and[i] = v[0] & v[1] & ... & v[i]

    Every new element is AND-ed with the previous result.

    Important property of AND:
        1 & 1 = 1
        1 & 0 = 0
        0 & 0 = 0

    Once a bit becomes 0, it can NEVER return to 1.

    ---------------------------------------------------------
    Why Prefix AND is decreasing?
    ---------------------------------------------------------
    When you add a new element:
        prefix_and[i] = prefix_and[i-1] & v[i]

    - If v[i] has a 0 in any bit:
        that bit becomes 0 forever.
    - No operation in AND can turn 0 into 1.

    So:
        prefix_and[i] <= prefix_and[i-1]

    That means:
        Prefix AND is monotonic non-increasing.

    ---------------------------------------------------------
    Example:
    ---------------------------------------------------------
    v = [15, 13, 11, 12, 1]

    Binary:
    15 = 1111
    13 = 1101
    11 = 1011
    12 = 1100
     1 = 0001

    Prefix AND:
    15                     = 1111
    15 & 13 = 13            = 1101
    13 & 11 = 9             = 1001
     9 & 12 = 8             = 1000
     8 &  1 = 0             = 0000

    Notice:
    - Bits only disappear
    - No bit ever comes back

    =========================================================
    WHY PREFIX OR IS ALWAYS INCREASING
    =========================================================

    ---------------------------------------------------------
    What is Prefix OR?
    ---------------------------------------------------------
    prefix_or[i] = v[0] | v[1] | ... | v[i]

    Every new element is OR-ed with the previous result.

    Important property of OR:
        0 | 0 = 0
        0 | 1 = 1
        1 | 1 = 1

    Once a bit becomes 1, it can NEVER return to 0.

    ---------------------------------------------------------
    Why Prefix OR is increasing?
    ---------------------------------------------------------
    When you add a new element:
        prefix_or[i] = prefix_or[i-1] | v[i]

    - If v[i] has a 1 in any bit:
        that bit becomes 1 forever.
    - No operation in OR can turn 1 into 0.

    So:
        prefix_or[i] >= prefix_or[i-1]

    That means:
        Prefix OR is monotonic non-decreasing.

    ---------------------------------------------------------
    Example:
    ---------------------------------------------------------
    v = [1, 2, 4, 1]

    Binary:
    1 = 0001
    2 = 0010
    4 = 0100
    1 = 0001

    Prefix OR:
    1                     = 0001
    1 | 2 = 3             = 0011
    3 | 4 = 7             = 0111
    7 | 1 = 7             = 0111

    Notice:
    - Bits only appear
    - No bit ever disappears

    =========================================================
    FINAL SUMMARY (VERY IMPORTANT)
    =========================================================

    AND:
        - removes bits
        - never adds bits
        - prefix AND is decreasing

    OR:
        - adds bits
        - never removes bits
        - prefix OR is increasing

    XOR:
        - can add and remove bits
        - NOT monotonic
    */
}
void CompleteSearchByBitMasking(vector<char> &v)
{
    /*
     Complete Search Means to generate all subsets of array
     and generate them can done by backtracking but we will do it with bitmasking
     if we have n elemnts ---> there is n ^ 2 probabilites to choose
     so in this array [10 , 20 , 30 , 25] there is 4 elemnts --> 16 probability from 0 --> 15
     0000 --> no choosen
     0001 --> [25]
     0010 --> [30]
     0011 --> [30 , 25]
     0100 --> [20]
     0101 --> [20 , 25]
     0110 --> [20  , 30]
     0111 --> [20 , 30 , 25]
     1000 --> [10]
     1001 --> [10 , 25]
     1010 --> [10 , 30] yes
     1011 --> [10 , 30 , 25]
     1100 --> [10 , 20]
     1101 --> [10 , 20 , 25]
     1110 --> [10 , 30 , 20]
     1111 --> [10 , 20 , 30 , 25]
     *
     but n > 20 --> will make TTL
     as we generate all probabilites
     */

    int n = v.size();
    for (int mask = 0; mask < (1 << n); mask++)
    {
        cout << "Bits :-" << endl;
        for (int i = 0; i < n; i++)
        {
            int number_of_bit = n - i - 1;
            if (mask & (1 << number_of_bit))
            {
                cout << 1 << "[" << v[i] << "]" << " ";
            }
            else
            {
                cout << 0 << " ";
            }
        }
        cout << endl;
    }
}
void BitSetRepresentation()
{
    bitset<10> b = 5;
    // represnt number 5 in 10bits
    cout << b << endl;
    // number of ones
    cout << b.count();
    // reset to zeros
    b.reset();
    // reset to zero
    b.set();
    // bitset like array so bit of index i we can do it like this
    cout << "Bit in position 7" << b[7] << endl;
    // we can change any bit
    b[0] = 1;
    // convert to decimal
    cout << b.to_ullong();
}
