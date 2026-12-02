#include<bits/stdc++.h>
using namespace std;
#define ll long long

struct node {
    ll to, nxt;
} e[400100];

ll n, m, ans, tot;
ll to[200100], head[200100];
vector<ll> s[200100], g[200100];
ll bel[200100], sz[200100];

void add(ll u, ll v)
{
    tot++;
    e[tot].to = v;
    e[tot].nxt = head[u];
    head[u] = tot;
}

void mg(ll u, ll v)
{
    if(!bel[v]) {
        bel[v] = bel[u];
        return;
    }
    sz[u] = g[bel[u]].size() - 1;
    sz[v] = g[bel[v]].size() - 1;
    if(sz[u] > sz[v]) {
        swap(bel[u], bel[v]);
        swap(sz[u], sz[v]);
    }

    for(ll i = 0; i <= sz[u]; i++) {
        ll x = sz[v] - sz[u] + i;
        ans += s[bel[u]][i] * s[bel[v]][x] * (sz[u] + 1 - i) * 2;
        if(x) {
            ans += s[bel[u]][i] * g[bel[v]][x - 1] * (sz[u] + 1 - i);
        }

        if(i) {
            ans += g[bel[u]][i - 1] * s[bel[v]][x] * (sz[u] + 1 - i);
        }
    }
    for(ll i = 0; i <= sz[u]; i++) {
        ll x = sz[v] - sz[u] + i;
        s[bel[v]][x] += s[bel[u]][i];
        g[bel[v]][x] += g[bel[u]][i];
    }
}

void solve()
{
    cin >> n >> m;
    for(ll i = 1; i <= n; i++) {
        to[i] = i + 1;
    }

    for(ll i = 1; i <= m; i++) {
        ll u, v; cin >> u >> v;
        to[u] = max(to[u], v);
    }
    ans = 0;
    for(ll i = 1; i < n; i++) {
        if(!bel[i]) {
            bel[i] = i;
            s[i].push_back(1);
            g[i].push_back(1);
        }
        else {
            s[bel[i]].push_back(1);
            g[bel[i]].push_back(1);

            ll x = g[bel[i]].size();
            g[bel[i]][x - 1] += g[bel[i]][x - 2];
        }

        mg(i, to[i]);
    }
    cout << ans << endl;
    for(ll i = 1; i <= n; i++) {
        head[i] = bel[i] = sz[i] = 0;
        g[i].clear();
        s[i].clear();
    }

    tot = 0;
}

int main()
{
    ll t; cin >> t;
    while(t--) {
        solve();
    }
}