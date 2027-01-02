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

const int MAXN = 300000;
vector<int> children[MAXN];
int treesz[MAXN];
int loc[MAXN];
vector<int> ordering;
int n;

void dfs(int curr) {
    treesz[curr]++;
    loc[curr] = sz(ordering);
    ordering.pb(curr);
    for (int out : children[curr]) {
        dfs(out);
        treesz[curr] += treesz[out];
    }
}

void pappu() {
    int q;
    cin >> n >> q;

    for (int i = 2; i <= n; i++) {
        int pp;
        cin >> pp;
        children[pp].pb(i);
    }

    dfs(1);

    while (q--) {
        int u, k;
        cin >> u >> k;
        if (k > treesz[u]) {
            cout << -1 << endl;
        } else {
            cout << ordering[loc[u] + k - 1] << endl;
        }
    }
}

signed main() {

fast;
pappu();

return 0;

}