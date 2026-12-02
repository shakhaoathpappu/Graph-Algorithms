#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll MOD = 1'000'000'007;

int main()
{
	int t; cin >> t;
	while (t--) {
		int n; cin >> n;

		vector<int> a(n + 1);
		vector<int> bad(n + 2);

		for (int i = 1; i <= n; i++) {
			cin >> a[i];
			if (a[i] != -1) {
				int l = i - a[i] + 1;
				int r = i + a[i] - 1;
				if (l <= r) {
					l = max(l, 1);
					r = min(r, n);
					bad[l]++;
					bad[r + 1]--;
				}
			}
		}
		vector<int> fixed(n + 1, -1);
		for (int i = 1; i <= n; i++) {
			bad[i] += bad[i - 1];
		}
		for (int i = 1; i <= n; i++) {
			if (bad[i]) {
				fixed[i] = 0;
			}
		}
		int dead = 0;
		for (int i = 1; i <= n; i++) {
			if (a[i] == 0) {
				if (bad[i]) {
					dead = 1;
					break;
				}
				fixed[i] = 1;
			}
			else if (a[i] != -1) {
				int tl = i - a[i], tr = i + a[i];

				int ok = (tl >= 1 && fixed[tl] != 0) ||
								 (tr <= n && fixed[tr] != 0);

				if (!ok) {
					dead = 1;
					break;
				}
				if (tl < 1 || fixed[tl] == 0) fixed[tr] = 1;
				if (tr > n || fixed[tr] == 0) fixed[tl] = 1;
			}
		}
		if (dead) {
			cout << 0 << "\n";
			continue;
		}
		vector<pair<int,int>> seg;
		for (int i = 1; i <= n; i++) {
			if (a[i] > 0) {
				int tl = i - a[i], tr = i + a[i];
				if (1 <= tl && tr <= n &&
						(fixed[tl] == -1 || fixed[tr] == -1)) {
					seg.push_back({tl, tr});
					// cout << " got seg " << tl << " " << tr << endl;
				}

			}

		}
		sort(seg.begin(), seg.end());
		for (int i = 1; i < seg.size(); i++) {
			assert(seg[i].first >= seg[i - 1].second);
		}

		ll ans = 1;

		vector<ll> dp = {0, 1};

		for (int i = 0; i <= seg.size(); i++) {
			// new seg?
			if ((i == 0 || i == seg.size() || seg[i].first != seg[i - 1].second)) {
				ans *= (dp[0] + dp[1]);
				ans %= MOD;
				if (i == seg.size()) break;
				auto [L, _] = seg[i];
				dp = {fixed[L] != 1, fixed[L] != 0};
			}

			auto [_, R] = seg[i];
			vector<ll> nd(2);
			if (fixed[R] != 1) nd[0] = dp[1];
			if (fixed[R] != 0) nd[1] = (dp[0] + dp[1]) % MOD;

			dp = nd;
		}
		for (auto [L, R] : seg) {
			fixed[L] = -2;
			fixed[R] = -2;
		}
		for (int i = 1; i <= n; i++) {
			if (fixed[i] == -1) {
				ans *= 2;
				ans %= MOD;
			}
		}
		if (count(a.begin(), a.end(), -1) == n) {
			ans += (MOD - 1);
			ans %= MOD;
		}
		cout << ans << "\n";

	}
}

