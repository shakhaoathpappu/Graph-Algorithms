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

int n, d, xu;
vector<vector<int>> g;

void dfs(int u, int fa, int dep, vector<int>& cnt) {
    if (dep > xu) {
        return;
    }
    cnt[dep]++;
    for (int i = 0; i < sz(g[u]); i++) {
        int v = g[u][i];
        if (v != fa) {
            dfs(v, u, dep + 1, cnt);
        }
    }
}

bool cmp(const vector<pair<int, int>>& a, const vector<pair<int, int>>& b) {
    return sz(a) < sz(b);
}

void add(vector<int>& one, vector<int>& ol, int pos, int val) {
    if (one[pos] == 0) {
        ol.pb(pos);
    }
    one[pos] = one[pos] + val;
}

int cntc(int root) {
    vector<vector<pair<int, int>>> bra;
    for (int i = 0; i < sz(g[root]); i++) {
        int v = g[root][i];
        vector<int> cnt(xu + 1, 0);
        dfs(v, root, 1, cnt);
        vector<pair<int, int>> now;
        for (int j = 1; j <= xu; j++) {
            if (cnt[j] > 0) {
                now.pb({j, cnt[j]});
            }
        }
        if (!now.empty()) {
            bra.pb(now);
        }
    }

    int ans = 0;
    vector<int> op(xu + 1, 0);
    for (int i = 0; i < sz(bra); i++) {
        for (int j = 0; j < sz(bra[i]); j++) {
            int dep = bra[i][j].ff;
            int num = bra[i][j].ss;
            ans = ans + num * op[xu - dep];
        }
        for (int j = 0; j < sz(bra[i]); j++) {
            int dep = bra[i][j].ff;
            int num = bra[i][j].ss;
            op[dep] = op[dep] + num;
        }
    }

    sort(all(bra), cmp);
    vector<int> one(xu + 1, 0);
    vector<int> two(xu + 1, 0);
    vector<int> ol;

    for (int i = 0; i < sz(bra); i++) {
        for (int j = 0; j < sz(bra[i]); j++) {
            int dep = bra[i][j].ff;
            int num = bra[i][j].ss;
            ans = ans + num * two[xu - dep];
        }

        if (i + 1 == sz(bra)) {
            break;
        }

        for (int j = 0; j < sz(bra[i]); j++) {
            int dep = bra[i][j].ff;
            int num = bra[i][j].ss;

            for (int k = 0; k < sz(ol); k++) {
                int od = ol[k];
                if (od + dep <= xu) {
                    two[od + dep] = two[od + dep] + num * one[od];
                }
            }
        }

        for (int j = 0; j < sz(bra[i]); j++) {
            int dep = bra[i][j].ff;
            int num = bra[i][j].ss;
            add(one, ol, dep, num);
        }
    }

    return ans;
}

void pappu() {
    cin >> n >> d;
    xu = d - 1;

    g.assign(n + 1, vector<int>());

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].pb(v);
        g[v].pb(u);
    }

    int ans = 0;
    for (int i = 1; i <= n; i++) {
        ans = ans + cntc(i);
    }

    cout << ans << endl;
}

signed main() {

fast;
tc;

return 0;

}