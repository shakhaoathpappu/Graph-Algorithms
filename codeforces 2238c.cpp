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

const int MAXN = 200005;
int p[MAXN], m1[MAXN], m2[MAXN];

void pappu() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        m1[i] = 1;
        m2[i] = 1;
    }
    for (int i = 1; i < n; i++) {
        cin >> p[i];
        p[i]--;
    }
    int ans = 0;
    for (int i = n - 1; i >= 0; i--) {
        ans = ans + m2[i];
        if (i == 0) {
            continue;
        }
        if (m1[i] + 1 > m1[p[i]]) {
            m2[p[i]] = m1[p[i]];
            m1[p[i]] = m1[i] + 1;
        } else if (m1[i] + 1 > m2[p[i]]) {
            m2[p[i]] = m1[i] + 1;
        }
    }
    cout << ans << endl;
}

signed main() {

fast;
tc;

return 0;

}