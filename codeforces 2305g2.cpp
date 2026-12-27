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

const int MAXN = (2 << 17) + 5;
int A[MAXN], deg[MAXN], ans[MAXN];
bool del[MAXN];
vector<int> G[MAXN];

void dfs(int u, int p, int cur) {
    if (del[u]) {
        cur++;
    }
    ans[u] = cur;
    for (int v : G[u]) {
        if (v != p) {
            dfs(v, u, cur);
        }
    }
}

void pappu() {
    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> A[i];
        G[i].clear();
        del[i] = false;
    }

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        G[u].pb(v);
        G[v].pb(u);
    }

    vector<int> Q;
    for (int i = 0; i < n; i++) {
        deg[i] = sz(G[i]);
        if (sz(G[i]) == 1) {
            Q.pb(i);
        }
    }

    for (int i = 0; i < sz(Q); i++) {
        int u = Q[i];
        int w = -1;
        for (int v : G[u]) {
            if (!del[v]) {
                w = v;
            }
        }
        if (w == -1 || A[w] <= A[u]) {
            continue;
        }
        del[u] = true;
        deg[w]--;
        if (deg[w] == 1) {
            Q.pb(w);
        }
    }

    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (!del[i]) {
            cnt++;
        }
    }

    int root = 0;
    while (del[root]) {
        root++;
    }

    dfs(root, -1, cnt);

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