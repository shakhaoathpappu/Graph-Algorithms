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

const int MAXN = 505;
int n, m;
vector<int> adj[MAXN + 5];
int vst[2][MAXN + 5][MAXN + 5];
int pre[2][MAXN + 5][MAXN + 5];

void pappu() {
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    memset(vst, -1, sizeof(vst));
    memset(pre, -1, sizeof(pre));
    queue<pair<int, pair<int, int>>> q;
    vst[0][1][n] = 0;
    q.push({0, {1, n}});
    while (!q.empty()) {
        auto a = q.front();
        q.pop();
        int s = a.ff;
        int vbob = a.ss.ff;
        int valex = a.ss.ss;
        if (vbob == n && valex == 1) {
            break;
        }

        if (s % 2 == 0) {
            for (int i = 0; i < sz(adj[vbob]); i++) {
                int vnext = adj[vbob][i];
                if (vst[(s + 1) % 2][vnext][valex] == -1) {
                    vst[(s + 1) % 2][vnext][valex] = s + 1;
                    pre[(s + 1) % 2][vnext][valex] = vbob;
                    q.push({s + 1, {vnext, valex}});
                }
            }
        } else {
            for (int i = 0; i < sz(adj[valex]); i++) {
                int vnext = adj[valex][i];
                if (vnext != vbob && vst[(s + 1) % 2][vbob][vnext] == -1) {
                    vst[(s + 1) % 2][vbob][vnext] = s + 1;
                    pre[(s + 1) % 2][vbob][vnext] = valex;
                    q.push({s + 1, {vbob, vnext}});
                }
            }
        }
    }
    if (vst[0][n][1] == -1) cout << -1 << endl;
    else {
        int moves = vst[0][n][1];
        cout << moves / 2 << endl;
        vector<int> tbob, talex;
        int vbob = n;
        int valex = 1;
        tbob.pb(vbob);
        talex.pb(valex);
        while (moves > 0) {
            int vpre = pre[moves % 2][vbob][valex];
            if (moves % 2 == 0) {
                valex = vpre;
                talex.pb(valex);
            } else {
                vbob = vpre;
                tbob.pb(vbob);
            }
            moves--;
        }
        for (int i = sz(tbob) - 1; i >= 0; i--) {
            cout << tbob[i];
            if (i > 0) {
                cout << " ";
            }
        }
        cout << endl;
        for (int i = sz(talex) - 1; i >= 0; i--) {
            cout << talex[i];
            if (i > 0) {
                cout << " ";
            }
        }
        cout << endl;
    }
}

signed main() {

fast;
pappu();

return 0;

}