#include <bits/stdc++.h>
using namespace std;
const int MAXN = 100005;
int lowbit(int x) {
	return x & (-x);
}

int t, n;
long long h[MAXN], r[MAXN];

long long tmp[MAXN], scat[MAXN], scatl;

struct tarr {
	long long v[MAXN];
	void initialize(int n) {
		for (int i = 1; i <= n; i++) v[i] = 0; // 多测+memset=tle
	}
	void add(int i, long long x) {
		for (int j = i; j <= n; j += lowbit(j)) v[j] = max(v[j], x);
	}
	long long query(int r) {
		long long ans = 0;
		for (int i = r; i; i -= lowbit(i)) ans = max(ans, v[i]);
		return ans;
	}
}mn, sp;

long long a, ans;

int main() {
	ios::sync_with_stdio(false), cin.tie(0);
	cin >> t;
	while (t--) {
		cin >> n;
		for (int i = 1; i <= n; i++) cin >> h[i];
		for (int i = 1; i <= n; i++) cin >> r[i];
		for (int i = 1; i <= n; i++) tmp[i] = h[i];
		sort(tmp + 1, tmp + n + 1);
		scatl = 0;
		for (int i = 1; i <= n; i++) 
			if (tmp[i] != tmp[i - 1]) scat[++scatl] = tmp[i];
		for (int i = 1; i <= n; i++) 
			h[i] = lower_bound(scat + 1, scat + scatl + 1, h[i]) - scat;
		mn.initialize(scatl), sp.initialize(scatl);
		ans = 0;
		for (int i = 1; i <= n; i++) {
			a = max(mn.query(h[i]), sp.query(scatl - h[i] + 1) + r[i]);
			mn.add(h[i], a + r[i]), sp.add(scatl - h[i] + 1, a);
			ans = max(ans, a + r[i]); // 需要考虑每个人的帽檐右端
		}
		cout << ans << '\n';
	}

	return 0;
}