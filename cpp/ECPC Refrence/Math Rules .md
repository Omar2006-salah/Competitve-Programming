# Summation Rules Reference for ECPC / Competitive Programming

This document provides a concise reference for summation formulas alongside their corresponding $O(1)$ C++ functions.

---

### 1. Sum of First $n$ Natural Numbers

$$\sum_{i=1}^{n} i = \frac{n(n + 1)}{2}$$

```cpp
ll sum_first_n(ll n) {
    return n * (n + 1) / 2;
}
```

---

### 2. Sum of First $n$ Squares

$$\sum_{i=1}^{n} i^2 = \frac{n(n + 1)(2n + 1)}{6}$$

```cpp
ll sum_squares(ll n) {
    return n * (n + 1) * (2 * n + 1) / 6;
}
```

---

### 3. Sum of First $n$ Cubes

$$\sum_{i=1}^{n} i^3 = \left(\frac{n(n + 1)}{2}\right)^2$$

```cpp
ll sum_cubes(ll n) {
    ll sum_n = n * (n + 1) / 2;
    return sum_n * sum_n;
}
```

---

### 4. Sum of First $n$ Odd Numbers

$$\sum_{i=1}^{n} (2i - 1) = n^2$$

```cpp
ll sum_odds(ll n) {
    return n * n;
}
```

---

### 5. Sum of First $n$ Even Numbers

$$\sum_{i=1}^{n} 2i = n(n + 1)$$

```cpp
ll sum_evens(ll n) {
    return n * (n + 1);
}
```

---

### 6. Sum of Geometric Series

$$\sum_{i=0}^{n-1} a r^i = a \frac{1 - r^n}{1 - r} \quad (r \neq 1)$$

```cpp
double sum_geometric(double a, double r, int n) {
    if (r == 1.0) return a * n;
    return a * (1.0 - pow(r, n)) / (1.0 - r);
}
```
# Advanced Summation Rules Reference for ECPC / Competitive Programming

This document provides a concise reference for the second set of summation formulas alongside their corresponding C++ functions.

---

### 1. Sum of Arithmetic Series

$$\sum_{i=0}^{n-1} (a + id) = \frac{n}{2} \Big(2a + (n - 1)d\Big)$$

```cpp
ll sum_arithmetic(ll a, ll d, ll n) {
    return n * (2 * a + (n - 1) * d) / 2;
}
```

---

### 2. Sum of Powers of 2

$$\sum_{i=0}^{n} 2^i = 2^{n+1} - 1$$

```cpp
ll sum_powers_of_two(int n) {
    return (1LL << (n + 1)) - 1;
}
```

---

### 3. Sum of First $n$ Fibonacci Numbers

$$\sum_{i=1}^{n} F_i = F_{n+2} - 1$$

```cpp
// Assuming fibonacci(k) returns the k-th Fibonacci number F_k
ll sum_fibonacci(int n) {
    return fibonacci(n + 2) - 1;
}
```
### Total Sum of Lengths of All Subsegments (All Ranges)

$$\text{Total Sum of Lengths} = \sum_{k=1}^{n} k(n - k + 1) = \sum_{1 \le i \le j \le n} (j - i + 1) = \frac{n(n + 1)(n + 2)}{6}$$

```cpp
ll sum_subsegment_lengths(ll n) {
    return n * (n + 1) * (n + 2) / 6;
}
```
### 2. Quadratic Equation

$$ax^2 + bx + c = 0$$

To solve this equation for $x$, you can use the quadratic formula:

$$x = \frac{-b \pm \sqrt{b^2 - 4ac}}{2a}$$

```cpp
ll quadratic(ll a, ll b, ll c) {
    return (ll) ceil((-b + sqrt(b * b - 4 * a * c)) / (2 * a));
}
```