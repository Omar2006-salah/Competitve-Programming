#include <bits/stdc++.h>
using namespace std;
#define uint64 unsigned long long
#define int64 long long
struct BigInteger
{
    static const long long BASE = 1000000000LL; // 10^9

    vector<long long> digits;
    BigInteger()
    {
        digits.clear();
        digits.push_back(0);
    }

    BigInteger(long long number)
    {
        digits.clear();

        if (number == 0)
        {
            digits.push_back(0);
            return;
        }

        while (number)
        {
            digits.push_back(number % BASE);
            number /= BASE;
        }
    }
    BigInteger operator+(const BigInteger &b) const
    {
        BigInteger res;
        res.digits.resize(max(digits.size(), b.digits.size()));

        long long carry = 0;

        for (int i = 0; i < (int)res.digits.size(); i++)
        {

            if (i < (int)digits.size())
                carry += digits[i];

            if (i < (int)b.digits.size())
                carry += b.digits[i];

            res.digits[i] = carry % BASE;
            carry /= BASE;
        }

        while (carry)
        {
            res.digits.push_back(carry % BASE);
            carry /= BASE;
        }

        return res;
    }

    BigInteger operator*(const BigInteger &b) const
    {

        BigInteger res;

        res.digits = vector<long long>(
            digits.size() + b.digits.size(),
            0);

        for (int i = 0; i < (int)digits.size(); i++)
        {

            long long carry = 0;

            for (int j = 0; j < (int)b.digits.size(); j++)
            {

                long long cur =
                    res.digits[i + j] +
                    digits[i] * b.digits[j] +
                    carry;

                res.digits[i + j] = cur % BASE;
                carry = cur / BASE;
            }

            int pos = i + b.digits.size();

            while (carry)
            {

                long long cur =
                    res.digits[pos] + carry;

                res.digits[pos] = cur % BASE;
                carry = cur / BASE;

                pos++;
            }
        }

        while (
            res.digits.size() > 1 &&
            res.digits.back() == 0)
        {
            res.digits.pop_back();
        }

        return res;
    }

    void print() const
    {

        cout << digits.back();

        for (int i = (int)digits.size() - 2; i >= 0; i--)
        {

            cout << setw(9)
                 << setfill('0')
                 << digits[i];
        }
    }

    static BigInteger power(BigInteger b, long long k)
    {

        BigInteger res(1);

        while (k)
        {

            if (k & 1)
                res = res * b;

            b = b * b;

            k >>= 1;
        }

        return res;
    }
    bool operator==(const BigInteger &b) const
    {
        return digits == b.digits;
    }

    bool operator<(const BigInteger &b) const
    {

       
        if (digits.size() != b.digits.size())
            return digits.size() < b.digits.size();


        for (int i = (int)digits.size() - 1; i >= 0; i--)
        {
            if (digits[i] != b.digits[i])
                return digits[i] < b.digits[i];
        }

        return false; 
    }

    bool operator>(const BigInteger &b) const
    {
        return b < *this;
    }
};