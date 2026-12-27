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

void pappu()
{
    int n;
    cin >> n;
    vector<int> nl(n);
    for (int i = 0; i < n; i++) {
        vector<int> ml(n);
        for (int j = 0; j < n; j++) {
            cin >> ml[j];
        }
        nl[i] = 0;
        for (int j = n - 1; j >= 0; j--) {
            if (ml[j] != 1) {
                break;
            }
            nl[i]++;
        }
    }
    sort(all(nl));
    int a = 0;
    for (int i : nl) {
        if (i >= a) {
            a++;
        }
    }
    cout << a << endl;
}

signed main() {

fast;
tc;

return 0;

}