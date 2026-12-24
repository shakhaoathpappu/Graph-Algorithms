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
    int n;
    cin >> n;

    vector<int> a(n + 9, 0);
    vector<int> b(n + 9, 0);

    for (int i = 1; i <= n; i++) {
        a[i] = a[i] ^ a[i - 1];
        b[i] = b[i] + b[i - 1];

        char c;
        cin >> c;
        if (c == 'S') {
            a[i] = a[i] ^ 1;
        } else {
            int x;
            cin >> x;
            if (a[i] == 1) {
                b[i] = b[i] - x;
            } else {
                b[i] = b[i] + x;
            }
        }
    }

    int ans = 0;
    map<pair<int, int>, int> mp;

    for (int i = 1; i <= n; i++) {
        mp[{a[i - 1], b[i - 1]}]++;
        if (mp.count({a[i], b[i]})) {
            ans = ans + mp[{a[i], b[i]}];
        }
    }

    cout << ans << endl;
}

signed main() {

fast;
tc;

return 0;

}