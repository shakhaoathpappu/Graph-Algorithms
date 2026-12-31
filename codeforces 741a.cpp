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

const int N = 111;
int a[N];
int visit[N];

void pappu() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        a[i]--;
    }
    int ans = 1;
    for (int i = 0; i < n; i++) {
        fill(visit, visit + n, 0);
        int x = i;
        int cnt = 0;
        while (visit[x] == 0) {
            cnt++;
            visit[x] = 1;
            x = a[x];
        }
        if (cnt % 2 == 0) {
            cnt = cnt / 2;
        }
        if (cnt == 0) {
            cnt = 1;
        }
        if (x != i) {
            ans = -1;
        } else if (ans != -1 && ans % cnt != 0) {
            ans = ans * cnt / __gcd(ans, cnt);
        }
    }
    cout << ans << endl;
}

signed main() {

fast;
pappu();

return 0;

}