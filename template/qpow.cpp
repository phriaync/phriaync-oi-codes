#include <bits/stdc++.h>
using namespace std;
inline long long qpow(long long a, long long b, long long p) {
    long long ans = 1, base = a;
    while (b > 0) {
        if (b & 1) ans = ans * base % p;
        base = base * base % p;
        b >>= 1;
    }
    return ans;
}

long long a, b, p;

int main() {
    ios::sync_with_stdio(false), cin.tie(0);
    cin >> a >> b >> p;
    cout << a << '^' << b << " mod " << p << '=' << qpow(a, b, p);

    return 0;
}