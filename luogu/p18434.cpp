#include <bits/stdc++.h>
using namespace std;
const int MAXN = 200005;
const long long MOD = 218105633;

int n;
long long a[MAXN];

long long p2c[MAXN];

int m, x, y;
long long b[MAXN], c[MAXN], pc[MAXN], ans, tans;

int main() {
 	ios::sync_with_stdio(false), cin.tie(0);
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	p2c[0] = 1;
	for (int i = 1; i <= n; i++) p2c[i] = (p2c[i - 1] << 1) % MOD;
	sort(a + 1, a + n + 1);
	for (int i = 1; i <= n; i++) {
		if (a[i] != a[i - 1]) b[++m] = a[i], c[m] = 1;
		else c[m]++;
	}
	if (m == 1) cout << p2c[c[1]] - 2 << '\n';
	else {
		for (int i = 1; i <= m; i++) pc[i] = pc[i - 1] + c[i];
		ans = (p2c[c[1]] - 2) * (p2c[c[m]] - 2) % MOD * p2c[n - c[1] - c[m]] % MOD;
		x = 2, y = m - 1;
		while (x <= y) {
			while (x <= y && b[m] * b[1] > b[x] * b[y]) x++;
			if (b[m] * b[1] == b[x] * b[y]) {
				if (x < y) tans = (tans + (p2c[c[x]] - 1) * (p2c[c[y]] - 1) % MOD * p2c[pc[y - 1] - pc[x]]) % MOD;
				else if (x == y) tans = (tans + p2c[c[x]] - 2) % MOD;
				else break;
			}
			y--;
		}
		if (x == y + 1 && b[m] * b[1] == b[x] * b[y]) tans = (tans + 1) % MOD;
		cout << (ans + tans * 2) % MOD << '\n';
	}

	return 0;
}