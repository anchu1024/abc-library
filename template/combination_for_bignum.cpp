#include <bits/stdc++.h>
using namespace std;

// nCrでnがおおきくてrがまあまあな場合O(r)で個別計算するやつ
// 計算量: O(min(r, n-r) + log MOD)
long long modpow(long long a, long long e, long long mod = 998244353) {
    long long res = 1;
    a %= mod;
    while (e > 0) {
        if (e & 1) res = res * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return res;
}

long long nCr_largeN(long long n, long long r, long long mod = 998244353) {
    if (r < 0 || r > n) return 0;
    if (r > n - r) r = n - r;

    long long num = 1;  // 分子: n * (n-1) * ... * (n-r+1)
    long long den = 1;  // 分母: r!
    for (long long i = 0; i < r; i++) {
        num = num * ((n - i) % mod) % mod;
        den = den * (i + 1) % mod;
    }
    return num * modpow(den, mod - 2, mod) % mod;
}
