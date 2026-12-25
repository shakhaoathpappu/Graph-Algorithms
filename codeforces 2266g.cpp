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

const int MAXN = 200005;
int n;
int a[MAXN], b[MAXN], g[MAXN];
vector<int> mp[MAXN];

int my_gcd(int x, int y) {
    if (y == 0) {
        return x;
    }
    return my_gcd(y, x % y);
}

void dfs(int nw, int fa) {
    g[nw] = b[nw];
    int s = 0;

    for (int v : mp[nw]) {
        if (v == fa) {
            continue;
        }
        dfs(v, nw);
        s = (s + a[v]) % b[nw];
        g[nw] = my_gcd(g[nw], g[v]);
    }

    g[nw] = my_gcd(g[nw], s);
    g[nw] = g[nw] % b[nw];
}

void pappu()
{
    cin >> n;
    for (int i = 1; i <= n; i++) {
        mp[i].clear();
    }
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for (int i = 1; i <= n; i++) {
        cin >> b[i];
    }
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        mp[u].pb(v);
        mp[v].pb(u);
    }
    dfs(1, 1);
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (g[i] == 0) {
            ans = ans + a[i];
        } else {
            ans = ans + a[i] + ((b[i] - 1 - a[i]) / g[i]) * g[i];
        }
    }
    cout << ans << endl;
}

signed main() {

fast;
tc;

return 0;

}