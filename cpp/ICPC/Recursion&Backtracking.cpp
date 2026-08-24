#include <bits/stdc++.h>
using namespace std;
#define all(x) x.begin(), x.end()
/*
when function call function then these functions be stored in memory in stack

*/
void fun2()
{
    fun1();
}
void fun1()
{
}
void Recall()
{
    fun2();
}
/*
when start from recall --> fun2 --> fun1 this is the forward flow and
when func1 is ended so its poped from stack then stack becomes (recall --> func2)
and then and then then stack will be empty
*/
///////////////////////////////////////
/*What Is Recursion
--> Recursion is a concept that make function recall aother function or its self but not for infinity
there is a base case and it is the end for the recursion
*/
//////////////////////////////////////
/*Factorial*/
/*
Factorial(x) = x * (x - 1) * (x - 2) * ... * 1
Recursive Form:
Factorial(x) = x * Factorial(x - 1)

Base Case:
Factorial(1) = 1
*/

long long Factorial(int x)
{
    if (x == 1)
    {
        return 1;
    }
    return x * Factorial(x - 1);
}

/*
Example : Factorial(5)
--------------------------------
Calls (Stack Going Down):

Factorial(5)
= 5 * Factorial(4)

Factorial(4)
= 4 * Factorial(3)

Factorial(3)
= 3 * Factorial(2)

Factorial(2)
= 2 * Factorial(1)

Factorial(1)
= 1        // Base Case reached

--------------------------------
Returns (Stack Going Up):

Factorial(1) returns 1

Factorial(2)
= 2 * 1
= 2

Factorial(3)
= 3 * 2
= 6

Factorial(4)
= 4 * 6
= 24

Factorial(5)
= 5 * 24
= 120

--------------------------------
Final Answer:
Factorial(5) = 120
*/
/**
 Be Carful For StackOVerFlow
 StackOverFlow When There infinity Calss Or Many Many Calls
 */
//////////////////////
/*
There Other Notes
*/
/*
Example: Summetion using Recursion

----------------------------------
State:
sum(n)
This represents the current problem:
"Compute the Summetion  From 1 --> n "

----------------------------------
Transition:
sum(n) -> sum(n - 1)
We reduce the problem to a smaller subproblem.

----------------------------------
Base Case:
sum(1) = 1
This is the smallest problem we already know the answer to.
*/

long long sum(int n)
{

    // Base Case
    if (n == 1)
        return 1;

    // Transition:
    // current state: sumt(n)
    // moves to:      fact(n - 1)
    return n + sum(n - 1);
}

/*
Example Execution:

State: fact(4)

Transitions:
sum(4) -> sum(3)
sum(3) -> sum(2)
sum(2) -> sum(1)

Base Case:
sum(1) = 1

Return (stack unwinding):
sum(2) = 2 * 1
sum(3) = 3 * 2
sum(4) = 4 * 6
*/
/*
Another Example For The Recursion -->
Palindrom String is String As When You Read From Left --> Right  == Right --> Left
But Another Note The 2 Terms From Left And Right Must Be equal And the String Between 2 Terms Must Be Another Balindrom
*/
bool Palindrom_Recu(string s, int i, int j)
{
    if (i > j)
    {
        return true;
    }

    return s[i] == s[j] && Palindrom_Recu(s, i + 1, j - 1);
}
/*
Example: Power using Recursion (Fast Power)

Compute:
power(base, n) = base^n

----------------------------------
State:
power(base, n)
Represents the problem:
"Compute base raised to the power n"

----------------------------------
Transition:
If n is even:
power(base, n) = power(base, n/2) * power(base, n/2)

If n is odd:
power(base, n) = base * power(base, n/2) * power(base, n/2)

----------------------------------
Base Case:
power(base, 0) = 1
*/

long long power(long long base, int n)
{

    // Base Case
    if (n == 0)
        return 1;

    // Transition: divide the problem
    long long half = power(base, n / 2);

    // If n is even
    if (n % 2 == 0)
        return half * half;

    // If n is odd
    return base * half * half;
}

/*
Example Execution: power(5, 7)

State: power(5, 7)
7 is odd
= 5 * power(5, 3) * power(5, 3)

State: power(5, 3)
3 is odd
= 5 * power(5, 1) * power(5, 1)

State: power(5, 1)
1 is odd
= 5 * power(5, 0) * power(5, 0)

Base Case:
power(5, 0) = 1

Return:
power(5, 1) = 5
power(5, 3) = 5 * 5 * 5 = 125
power(5, 7) = 5 * 125 * 125
*/
vector<int> Scale_Triangle(int n)
{
    /*
    ===============================
    Base Case
    ===============================
    Smallest problems we already know the answer to
    */

    // Row 1 of Pascal Triangle
    if (n == 1)
        return {1};

    // Row 2 of Pascal Triangle
    if (n == 2)
        return {1, 1};

    /*
    ===============================
    Transition
    ===============================
    To build row n, we first get row (n - 1)
    */

    // prev represents the (n - 1)th row
    vector<int> prev = Scale_Triangle(n - 1);

    /*
    ===============================
    State
    ===============================
    Build the current row (row n)
    */

    // cur will store the nth row
    vector<int> cur(n);

    // First and last elements are always 1
    cur[0] = 1;
    cur[n - 1] = 1;

    // Fill the middle elements using Pascal's rule
    // cur[i] = prev[i - 1] + prev[i]
    for (int i = 1; i < n - 1; i++)
        cur[i] = prev[i - 1] + prev[i];

    // Return the completed row n
    return cur;
}
/*
Problem:
Partition the array into two groups such that
the absolute difference between their sums is minimized.

Idea:
Use recursion.
Each element must go to exactly one of the two groups.
*/

void rec(int i, int n, const vector<int>& v, int g1, int g2, int &ans)
{
    /*
    ===============================
    Base Case
    ===============================
    All elements have been assigned to one of the two groups.
    */
    if (i == n)
    {
        // Compute the difference between the two group sums
        ans = min(ans, abs(g1 - g2));
        return;
    }

    /*
    ===============================
    Transition (Choices)
    ===============================
    For the current element v[i], we have exactly two choices:
    1) Put it in group 1
    2) Put it in group 2
    */

    // Choice 1: put v[i] in group 1
    rec(i + 1, n, v, g1 + v[i], g2, ans);

    // Choice 2: put v[i] in group 2
    rec(i + 1, n, v, g1, g2 + v[i], ans);
}
// Generate All SubSets
void rec(int i,
         vector<vector<int>> &all_subsets,
         vector<int> &cur,
         vector<int> &v)
{
    int n = v.size();

    // Base Case:
    // all elements have been considered,
    // so "cur" is now one complete subset
    if (i == n)
    {
        all_subsets.push_back(cur);
        return;
    }

    // Choice 1: do NOT take v[i]
    rec(i + 1, all_subsets, cur, v);

    // Choice 2: take v[i]
    cur.push_back(v[i]);
    rec(i + 1, all_subsets, cur, v);
    cur.pop_back();   // backtracking
}
/*
====================================================
N-Queens Problem (Backtracking Explanation)
====================================================

Problem:
---------
Given an N x N chessboard, place N queens such that:
- No two queens attack each other.

In chess, a queen can attack:
- Same row
- Same column
- Same diagonal

Our goal is to find all valid placements (or one valid placement).

----------------------------------------------------
Key Observations:
----------------------------------------------------
1) Each row must contain exactly one queen.
   → So we place queens row by row.

2) We never place two queens in the same row.
   → This automatically avoids row conflicts.

3) We must check:
   - Column conflict
   - Diagonal conflict

----------------------------------------------------
State (What does recursion represent?):
----------------------------------------------------
rec(row)

Means:
- We are trying to place a queen in "row"
- All rows from 0 to row - 1 already have valid queens

----------------------------------------------------
Base Case:
----------------------------------------------------
If row == N:
- We have successfully placed N queens
- The current board configuration is a valid solution
- Save it and return

----------------------------------------------------
Choices (Transition):
----------------------------------------------------
For the current row, try every column:

For each column col from 0 to N - 1:
- Check if placing a queen at (row, col) is safe
    - No queen in the same column
    - No queen in the main diagonal
    - No queen in the secondary diagonal

If safe:
- Place the queen
- Recurse to the next row
- Remove the queen (backtracking)

----------------------------------------------------
Why Backtracking?
----------------------------------------------------
- We try a position
- If it leads to a conflict later → we undo it
- Then try the next possible position

This avoids checking invalid boards early.

----------------------------------------------------
Time Complexity:
----------------------------------------------------
Worst case is exponential:
O(N!)

But pruning invalid positions early makes it much faster in practice.

----------------------------------------------------
Summary:
----------------------------------------------------
- One queen per row
- Try all columns
- Check validity
- Recurse
- Undo (backtrack)

This is a classic example of:
Backtracking = Try → Recurse → Undo
====================================================
*/
class Solution
{
public:
    vector<string> chess;
    vector<vector<string>> chess_ace;
    bool isSafe(int row, int col, int n)
    {
        // same column (only rows above)
        for (int i = 0; i < row; i++)
            if (chess[i][col] == 'Q')
                return false;

        // top-left diagonal
        for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--)
            if (chess[i][j] == 'Q')
                return false;

        // top-right diagonal
        for (int i = row - 1, j = col + 1; i >= 0 && j < n; i--, j++)
            if (chess[i][j] == 'Q')
                return false;

        return true;
    }

    // test
    void rec(int row, int n)
    {
        // Base Case: all queens placed
        if (row == n)
        {
            chess_ace.push_back(chess);
            return;
        }

        // Try placing queen in every column of this row
        for (int col = 0; col < n; col++)
        {
            if (isSafe(row, col, n))
            {
                chess[row][col] = 'Q'; // place queen

                rec(row + 1, n); // move to next row

                chess[row][col] = '.'; // backtrack (remove queen)
            }
        }
    }

    vector<vector<string>> solveNQueens(int n)
    {
        chess.clear();
        chess.resize(n, string(n, '.'));
        chess_ace.clear();

        // start placing queens from row 0
        rec(0, n);

        return chess_ace;
    }
};

// Generate All Substrings
void rec(int i , string &s , string word , vector<string> &subs){
    if(i == s.length()){
        subs.push_back(word);
        return;
    }
    // Take it
    word.push_back(s[i]);
    rec(i + 1 , s , word , subs);
    word.pop_back();

    // Dont Take it
    rec(i + 1 , s , word , subs);
}