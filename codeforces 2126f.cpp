#include <bits/stdc++.h>
using namespace std;

const int N = 200005, S = 2000;
typedef pair <int, int> pii;
typedef long long ll;
#define fi first
#define se second

int n, q, u, v, c, a[N], deg[N];
vector <pii> T[N], fat[N];
vector <ll> buc[N];

void clear() {
    for (int i = 1; i <= n; i++) {
        T[i].clear(), fat[i].clear(), deg[i] = 0;
        buc[i].clear();
    }
}
void solve() {
    cin >> n >> q;
    clear();
    ll ans = 0;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        cin >> u >> v >> c;
        if (a[u] != a[v]) ans += c;
        T[u].push_back({v, c}), T[v].push_back({u, c}), deg[u]++, deg[v]++;
    }
    for (int i = 1; i <= n; i++) {
        if (deg[i] > S) {
            buc[i].resize(n + 1, 0);
            for (auto [v, c] : T[i]) fat[v].push_back({i, c}), buc[i][a[v]] += c;
        }
    }
    while (q--) {
        cin >> u >> v;
        if (deg[u] > S) {
            ans = ans - buc[u][v] + buc[u][a[u]];
        } else {
            for (auto [V, c] : T[u]) {
                if (a[V] == a[u]) ans += c;
                if (a[V] == v) ans -= c;
            }
        }
        for (auto [V, c] : fat[u]) {
            buc[V][a[u]] -= c;
            buc[V][v] += c;
        }
        a[u] = v;
        cout << ans << endl;
    }
}
int main() { int T; cin >> T; while (T--) solve(); }