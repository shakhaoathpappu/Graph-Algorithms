#include<bits/stdc++.h>
using namespace std;

#define int long long
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
const int inf = 2e18 + 77;
const int MOD = 998244353;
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

vector<vector<int>> g;
vector<int> a, sum, par;
vector<int> dsu_par, dsu_rank, dsu_minpos;

int get_par(int v) {
    if (v == dsu_par[v]) {
        return v;
    }
    return dsu_par[v] = get_par(dsu_par[v]);
}

void unite(int u, int v) {
    u = get_par(u);
    v = get_par(v);
    if (u != v) {
        if (dsu_rank[u] > dsu_rank[v]) {
            swap(u, v);
        } else if (dsu_rank[u] == dsu_rank[v]) {
            dsu_rank[v]++;
        }
        dsu_par[u] = v;
    }
}

void dfs(int v, int pa) {
    par[v] = pa;
    sum[v] = a[v];
    for (int to : g[v]) {
        if (to == pa) {
            continue;
        }
        dfs(to, v);
        sum[v] = (sum[v] + sum[to]) % MOD;
    }
}

void pappu() {
    int n;
    cin >> n;

    g.assign(n, vector<int>());
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        g[u].pb(v);
        g[v].pb(u);
    }

    a.assign(n, 0);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    vector<int> p(n);
    for (int i = 0; i < n; i++) {
        cin >> p[i];
        p[i]--;
    }

    sum.assign(n, 0);
    par.assign(n, 0);
    dfs(0, -1);

    dsu_par.assign(n, 0);
    dsu_rank.assign(n, 0);
    dsu_minpos.assign(n, 0);
    for (int i = 0; i < n; i++) {
        dsu_par[i] = i;
        dsu_minpos[i] = i;
    }

    vector<int> used(n, 0);
    vector<int> par2(n, 0);
    vector<int> w(n, 0);
    par2[p[0]] = -1;

    for (int i = n - 1; i >= 0; i--) {
        used[p[i]] = 1;

        for (int to : g[p[i]]) {
            if (used[to] == 0) {
                continue;
            }
            int x = dsu_minpos[get_par(to)];
            par2[x] = p[i];

            if (par[to] == p[i]) {
                w[x] = ((sum[0] - sum[to]) % MOD + MOD) % MOD;
            } else {
                w[x] = sum[p[i]];
            }

            unite(to, p[i]);
            dsu_minpos[get_par(to)] = p[i];
        }
    }

    vector<int> ans(n, 0);
    ans[p[0]] = sum[0];
    for (int i = 1; i < n; i++) {
        ans[p[i]] = (ans[par2[p[i]]] + w[p[i]]) % MOD;
    }

    for (int i = 0; i < n; i++) {
        cout << ans[i];
        if (i + 1 == n) {
            cout << endl;
        } else {
            cout << " ";
        }
    }
}

signed main() {

fast;
tc;

return 0;

}