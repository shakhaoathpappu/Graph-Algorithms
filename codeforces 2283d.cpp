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

const int B = 20;
vector<vector<int>> g;
vector<vector<int>> pa;
vector<int> dep;

void dfs(int u, int p) {
    pa[u][0] = p;
    for (int i = 1; i < B; i++) {
        if (pa[u][i - 1] == -1) {
            break;
        }
        pa[u][i] = pa[pa[u][i - 1]][i - 1];
    }

    for (int v : g[u]) {
        if (v != p) {
            dep[v] = dep[u] + 1;
            dfs(v, u);
        }
    }
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) {
        swap(u, v);
    }

    int diff = dep[u] - dep[v];
    for (int i = B - 1; i >= 0; i--) {
        if ((diff >> i) & 1) {
            u = pa[u][i];
        }
    }

    if (u == v) {
        return u;
    }

    for (int i = B - 1; i >= 0; i--) {
        if (pa[u][i] != pa[v][i]) {
            u = pa[u][i];
            v = pa[v][i];
        }
    }

    return pa[u][0];
}

void pappu() {
    int n;
    cin >> n;
    g.assign(n, vector<int>());
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    if (n % 2 == 0) {
        cout << n + 1 << endl;
        return;
    }
    pa.assign(n, vector<int>(B, -1));
    dep.assign(n, 0);
    dfs(n / 2, -1);
    for (int i = 0; i < n / 2; i++) {
        if (lca(i, n - i - 1) == n / 2) {
            cout << n + 1 << endl;
            return;
        }
    }
    pa.assign(n, vector<int>(B, -1));
    dep.assign(n, 0);
    dfs(n - 1, -1);
    for (int i = 0; i < n - 1; i++) {
        if (lca(i, n - i - 2) == n - 1) {
            cout << n << endl;
            return;
        }
    }
    cout << n + 2 << endl;
}

signed main() {

fast;
tc;

return 0;

}