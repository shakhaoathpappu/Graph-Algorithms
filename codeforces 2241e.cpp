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

const int MX = 1e6 + 7;
bool quad[MX];
bool precomputed = false;

int n, resp;
vector<vector<int>> adj;
vector<int> vec;

int dfs(int node, int p) {
    int s1 = 0;
    int s2 = 0;

    for (int a : adj[node]) {
        if (a == p) {
            continue;
        }
        int x = dfs(a, node);
        if (vec[node] == 1) {
            resp = resp + x * s2;
        }
        s2 = s2 + s1 * x;
        s1 = s1 + x;
    }

    if (vec[node] == 1) {
        resp = resp + s2;
        resp = resp + (s1 + s2) * (n - s1 - 1);
    }

    return s1 + 1;
}

void pappu() {
    if (!precomputed) {
        for (int i = 0; i <= 1000; i++) {
            quad[i * i] = true;
        }
        precomputed = true;
    }

    cin >> n;
    adj.assign(n, vector<int>());
    vec.assign(n, 0);

    for (int i = 0; i < n; i++) {
        cin >> vec[i];
        if (quad[vec[i]]) {
            vec[i] = 1;
        } else {
            vec[i] = 0;
        }
    }

    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    resp = 0;
    dfs(0, 0);

    cout << resp << endl;
}

signed main() {

fast;
tc;

return 0;

}