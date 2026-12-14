#include <bits/stdc++.h>
using namespace std;
// nCkでnもkも小さい(10^7以下)の場合に事前計算でテーブルを作って各クエリをO(1)にするもの
// 初期化: O(N)
// 取得: O(1)

// Comb c(int max_n, int mod);で初期化
// c.nCr(int n, int r)
// c.nPr(int n, int r)
// c.nHr(int n, int r)
struct Comb {
    int max_n;
    long long mod;
    vector<long long> fact, inv_fact;

    Comb(int n, long long mod = 998244353)
        : max_n(n), mod(mod), fact(n + 1), inv_fact(n + 1) {
        fact[0] = 1;
        for (int i = 1; i <= max_n; i++) {
            fact[i] = fact[i - 1] * i % mod;
        }
        inv_fact[max_n] = modpow(fact[max_n], mod - 2);
        for (int i = max_n; i >= 1; i--) {
            inv_fact[i - 1] = inv_fact[i] * i % mod;
        }
    }

    long long modpow(long long a, long long e) const {
        long long res = 1;
        while (e > 0) {
            if (e & 1) res = res * a % mod;
            a = a * a % mod;
            e >>= 1;
        }
        return res;
    }

    // nCk
    long long nCr(int n, int r) const {
        if (r < 0 || r > n || n > max_n) return 0;
        return fact[n] * inv_fact[r] % mod * inv_fact[n - r] % mod;
    }

    // nPk (順列)
    long long nPr(int n, int r) const {
        if (r < 0 || r > n || n > max_n) return 0;
        return fact[n] * inv_fact[n - r] % mod;
    }

    // nHr (重複組合せ: n+r-1 C r)
    long long nHr(int n, int r) const {
        if (n == 0 && r == 0) return 1;
        if (n <= 0 || r < 0) return 0;
        return nCr(n + r - 1, r);
    }
};
