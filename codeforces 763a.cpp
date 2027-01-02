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

const int N = 500005;
int c[N], b[N], x[N], y[N];

void pappu() 
{
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        cin >> x[i] >> y[i];
    }
    for (int i = 1; i <= n; i++) {
        cin >> c[i];
    }
    int s = 0;
    for (int i = 1; i < n; i++) {
        if (c[x[i]] != c[y[i]]) {
            s++;
            b[x[i]]++;
            b[y[i]]++;
        }
    }
    for (int i = 1; i <= n; i++) {
        if (b[i] == s) {
            yes;
            cout << i << endl;
            return;
        }
    }
    no;
}

signed main() {

fast;
pappu();

return 0;

}
