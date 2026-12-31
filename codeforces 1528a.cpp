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

const int N = 200100;
int n;
int a[N][2];
vector<int> g[N];
int dp[N][2];

void dfs(int v, int par) {
    for (int u : g[v]) {
        if (u == par) {
            continue;
        }
        dfs(u, v);
        for (int x = 0; x < 2; x++) {
            int w = 0;
            for (int y = 0; y < 2; y++) {
                w = max(w, dp[u][y] + abs(a[v][x] - a[u][y]));
            }
            dp[v][x] = dp[v][x] + w;
        }
    }
}

void pappu() {
    cin >> n;
    for (int i = 0; i < n; i++) {
        g[i].clear();
        dp[i][0] = 0;
        dp[i][1] = 0;
    }
    for (int i = 0; i < n; i++) {
        cin >> a[i][0] >> a[i][1];
    }
    for (int i = 1; i < n; i++) {
        int v, u;
        cin >> v >> u;
        v--;
        u--;
        g[v].pb(u);
        g[u].pb(v);
    }
    dfs(0, -1);
    cout << max(dp[0][0], dp[0][1]) << endl;
}

signed main() {

fast;
tc;

return 0;

}