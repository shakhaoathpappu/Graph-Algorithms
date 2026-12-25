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

void pappu() {
    int k;
    cin >> k;

    int h = 0;
    int u = 1;

    for (int i = 1; i <= k; i++) {
        int n;
        cin >> n;

        if (h == 0 && n > 1) {
            vector<int> deg(n + 1, 0);
            vector<int> xr(n + 1, 0);

            for (int j = 1; j < n; j++) {
                int a, b;
                cin >> a >> b;
                deg[a]++;
                deg[b]++;
                xr[a] = xr[a] ^ b;
                xr[b] = xr[b] ^ a;
            }

            for (int v = 1; v <= n; v++) {
                if (deg[v] == 1) {
                    h = i;
                    u = xr[v];
                    break;
                }
            }
        } else {
            for (int j = 1; j < n; j++) {
                int a, b;
                cin >> a >> b;
            }
        }
    }

    if (h == 0) {
        h = 1;
    }

    for (int i = 1; i <= k; i++) {
        if (i != h) {
            cout << h << " " << u << " " << i << " 1" << endl;
        }
    }
}

signed main() {

fast;
tc;

return 0;

}