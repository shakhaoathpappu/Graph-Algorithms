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

void pappu() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        cin >> x >> y;
        g[x].pb(y);
        g[y].pb(x);
    }
    vector<int> par(n + 1, 0);
    vector<int> dep(n + 1, 0);
    vector<int> dead(n + 1, 0);
    vector<int> order;

    order.pb(n);
    for (int i = 0; i < sz(order); i++) {
        int u = order[i];
        for (int w : g[u]) {
            if (w == par[u]) {
                continue;
            }
            par[w] = u;
            dep[w] = dep[u] + 1;
            order.pb(w);
        }
    }
    for (int i = 0; i < sz(order); i++) {
        int u = order[i];
        if (u == 1) {
            dead[u] = 1;
        } else if (par[u] != 0 && dead[par[u]] == 1) {
            dead[u] = 1;
        } else {
            dead[u] = 0;
        }
    }
    int ans = dep[1];
    for (int i = 0; i < m; i++) {
        int v;
        cin >> v;
        if (dead[v] == 0) {
            ans = max(ans, dep[v] + 1);
        }
    }
    cout << ans << endl;
}

signed main() {

fast;
tc;

return 0;

}