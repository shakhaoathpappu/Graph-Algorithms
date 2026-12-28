#include<bits/stdc++.h>
using namespace std;

#define int long long
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
const int inf = 2e18 + 77;
const int MOD = 1e9 + 7;
#define pb push_back
#define ff first
#define ss second
#define endl '\n'
#define sz(x) (int)(x).size()
#define all(x) begin(x), end(x)
#define rall(x) rbegin(x), rend(x)
#define ar(x) array
#define yes cout << "YES\n"
#define no cout << "NO\n"
#ifndef ONLINE_JUDGE
#define debug(x) cerr << #x << " = " << x << endl;
#else
#define debug(x)
#endif
#define tc int t; cin >> t; while(t--) pappu();
#define fast ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

vector<int> d, da, cand;

void dfs(int cur, int len, int state, int sum) {
    if (cur == len) {
        cand.pb(sum);
        return;
    }

    if (state == 0) {
        int bg = -1;
        int sm = -1;

        for (int dig : d) {
            if (dig > da[cur] && bg == -1) {
                bg = dig;
            }
            if (dig < da[cur]) {
                sm = dig;
            }
            if (dig == da[cur]) {
                dfs(cur + 1, len, 0, sum * 10 + dig);
            }
        }

        if (sm != -1) {
            dfs(cur + 1, len, -1, sum * 10 + sm);
        }
        if (bg != -1) {
            dfs(cur + 1, len, 1, sum * 10 + bg);
        }
    } else if (state == -1) {
        dfs(cur + 1, len, -1, sum * 10 + d.back());
    } else {
        dfs(cur + 1, len, 1, sum * 10 + d[0]);
    }
}

void pappu() {
    int a, n;
    cin >> a >> n;

    d.assign(n, 0);
    for (int i = 0; i < n; i++) {
        cin >> d[i];
    }

    if (a == 0) {
        cout << d[0] << endl;
        return;
    }

    da.clear();
    int x = a;
    while (x > 0) {
        da.pb(x % 10);
        x = x / 10;
    }
    reverse(all(da));
    int dc = sz(da);

    cand.clear();
    dfs(0, dc, 0, 0);

    // dc - 1
    if (dc == 1) {
        if (d[0] == 0) {
            cand.pb(0);
        }
    } else {
        int val = 0;
        for (int i = 0; i < dc - 1; i++) {
            val = val * 10 + d.back();
        }
        cand.pb(val);
    }

    // dc + 1
    int first_nonzero = -1;
    for (int dig : d) {
        if (dig != 0) {
            first_nonzero = dig;
            break;
        }
    }

    if (first_nonzero != -1) {
        int val = first_nonzero;
        for (int i = 1; i < dc + 1; i++) {
            val = val * 10 + d[0];
        }
        cand.pb(val);
    }

    int ans = inf;
    for (int v : cand) {
        ans = min(ans, abs(a - v));
    }

    cout << ans << endl;
}

signed main() {

fast;
tc;

return 0;

}