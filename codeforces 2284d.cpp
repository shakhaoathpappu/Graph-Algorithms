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

void fir() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    int pos = -1;
    for (int i = 2; i <= n; i++) {
        if (s[i - 2] == '1') {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        cout << n << endl;
        cout << "1 2" << endl;
        cout << "2 3" << endl;
        cout << "3 1" << endl;
        for (int i = 4; i <= n; i++) {
            cout << 1 << " " << i << endl;
        }
    } else {
        cout << n - 1 << endl;
        for (int i = 2; i <= n; i++) {
            if (s[i - 2] == '1') {
                cout << 1 << " " << i << endl;
            } else {
                cout << pos << " " << i << endl;
            }
        }
    }
}

void sec() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].pb(v);
        g[v].pb(u);
    }

    vector<int> col(n + 1, -1);
    queue<int> q;
    col[1] = 0;
    q.push(1);
    int fg = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : g[u]) {
            if (col[v] == -1) {
                col[v] = col[u] ^ 1;
                q.push(v);
            } else if (col[v] != (col[u] ^ 1)) {
                fg = 1;
            }
        }
    }

    if (fg == 1) {
        for (int i = 1; i <= n - 1; i++) {
            cout << 0;
        }
        cout << endl;
    } else {
        for (int i = 2; i <= n; i++) {
            cout << col[i];
        }
        cout << endl;
    }
}

void pappu() {
    string s;
    cin >> s;
    int t;
    cin >> t;
    if (s == "first") {
        while (t--) {
            fir();
        }
    } else {
        while (t--) {
            sec();
        }
    }
}

signed main() {

fast;
pappu();

return 0;

}