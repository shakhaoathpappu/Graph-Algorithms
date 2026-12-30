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

const int MAXN = 222222;
int n, m;
int a[MAXN], s[MAXN], vis[MAXN];
vector<int> v[MAXN];

void init() {
    for (int i = 0; i <= n + 5; i++) {
        v[i].clear();
        vis[i] = 0;
        s[i] = inf;
    }
}

void pappu() {
    cin >> n >> m;
    init();

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    for (int i = 1; i <= m; i++) {
        int x, y;
        cin >> x >> y;
        v[x].pb(y);
        v[y].pb(x);
    }

    int mx = 0;
    for (int i = 1; i <= n; i++) {
        mx = max(mx, a[i]);
    }

    priority_queue<pair<int, int>> q;
    for (int i = 1; i <= n; i++) {
        if (a[i] == mx) {
            s[i] = 0;
            q.push({0, i});
        }
    }

    while (!q.empty()) {
        int x = q.top().ss;
        q.pop();

        if (vis[x] == 1) {
            continue;
        }
        vis[x] = 1;

        for (int i = 0; i < sz(v[x]); i++) {
            int to = v[x][i];
            int tmp = max(mx - a[to], s[x] + 1);
            if (s[to] > tmp) {
                s[to] = tmp;
                q.push({-s[to], to});
            }
        }
    }

    int ans = 0;
    for (int i = 1; i <= n; i++) {
        ans = max(ans, s[i]);
    }

    cout << ans << endl;
}

signed main() {

fast;
tc;

return 0;

}