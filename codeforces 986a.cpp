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

const int MAXN = 100100;
int a[MAXN];
int b[MAXN][110];
int q[MAXN];
vector<int> G[MAXN];

void pappu() 
{
    int n, m, k, s;
    cin >> n >> m >> k >> s;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        G[u].pb(v);
        G[v].pb(u);
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= k; j++) {
            b[i][j] = inf;
        }
    }
    for (int i = 1; i <= k; i++) {
        int l = 0;
        int r = 0;
        for (int j = 1; j <= n; j++) {
            if (a[j] == i) {
                q[r] = j;
                r++;
                b[j][i] = 0;
            }
        }
        while (l < r) {
            int u = q[l];
            l++;

            for (int p : G[u]) {
                if (b[p][i] > b[u][i] + 1) {
                    b[p][i] = b[u][i] + 1;
                    q[r] = p;
                    r++;
                }
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        int ans = 0;
        nth_element(b[i] + 1, b[i] + s, b[i] + k + 1);
        for (int j = 1; j <= s; j++) {
            ans = ans + b[i][j];
        }
        cout << ans;
        if (i == n) {
            cout << endl;
        } else {
            cout << " ";
        }
    }
}

signed main() {

fast;
pappu();

return 0;

}