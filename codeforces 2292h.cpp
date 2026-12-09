#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int,int>;

int get(vector<pii>& v, int x) {
    auto it = upper_bound(v.begin(), v.end(), pii(x, INT_MAX));

    if (it == v.begin()) return 0;
    return prev(it)->second;
}

int qry(vector<pii>& v, int l, int r) {
    if (l > r) return 0;
    return get(v, r) - get(v, l - 1);
}

void build(vector<pii>& v) {
    sort(v.begin(), v.end());

    int s = 0;
    for (auto &p : v) {
        s += p.second;
        p.second = s;
    }
}

int main() 
{
    int t; cin >> t;
    while (t--) {
        int n, m; cin >> n >> m;
        vector<vector<pii>> g(n);
        vector<pii> ed(n - 1);
        for(int i = 0; i < n - 1; i++) {
            int u, v; cin >> u >> v;
            --u; --v;
            ed[i] = {u, v};
            g[u].push_back({v, i});
            g[v].push_back({u, i});
        }
        vector<vector<int>> oc(n - 1);
        vector<int> pre(m + 1), nxt(m + 1);
        for(int i = 1; i <= m; i++) {
            int e; cin >> e;
            --e;
            oc[e].push_back(i);
        }
        for(auto &v : oc) {
            for(int j = 0; j < (int)v.size(); j++) {
                if (j) pre[v[j]] = v[j - 1];
                if (j + 1 < (int)v.size())
                    nxt[v[j]] = v[j + 1];
            }
        }
        vector<int> par(n, -1), ord;
        ord.reserve(n);
        ord.push_back(0);
        par[0] = 0;
        for(int z = 0; z < (int)ord.size(); z++) {
            int u = ord[z];
            for (auto [v, e] : g[u]) {
                if (v == par[u]) continue;
                par[v] = u;
                ord.push_back(v);
            }
        }
        vector<vector<pii>> d1(n), d2(n);
        vector<vector<pii>> f1(n), f2(n);
        vector<int> cf(m + 1), cr(m + 1);
        // cout << " ";
        for(int z = n - 1; z >= 0; z--) {
            int u = ord[z];
            d1[u].push_back({0, 1});
            d2[u].push_back({0, 1});
            for(auto [v, e] : g[u]) {
                if(par[v] != u) continue;
                for(int i : oc[e]) {
                    cf[i] = qry(d1[v], pre[i], i - 1);
                    if(cf[i])
                        d1[u].push_back({i, cf[i]});
                }
                for(int j = (int)oc[e].size() - 1; j >= 0; j--) {
                    int i = oc[e][j];
                    int ri = m + 1 - i;
                    int lo = nxt[i] ? m + 1 - nxt[i] : 0;
                    cr[i] = qry(d2[v], lo, ri - 1);
                    if(cr[i])
                        d2[u].push_back({ri, cr[i]});
                }
            }
            build(d1[u]);
            build(d2[u]);
        }
        f1[0] = d1[0];
        f2[0] = d2[0];

        for (int u : ord) {
            for (auto [v, e] : g[u]) {
                if (par[v] != u) continue;
                vector<pii> x, y;
                x.reserve(d1[v].size() + oc[e].size());
                y.reserve(d2[v].size() + oc[e].size());

                int lst = 0;
                for (auto [tm, s] : d1[v]) {
                    int c = s - lst;
                    if (c) x.push_back({tm, c});
                    lst = s;
                }
                lst = 0;
                for(auto [tm, s] : d2[v]) {
                    int c = s - lst;
                    if (c) y.push_back({tm, c});
                    lst = s;
                }
                for (int i : oc[e]) {
                    int c = qry(f1[u], pre[i], i - 1);
                    if (pre[i]) c -= cf[pre[i]];
                    if (c) x.push_back({i, c});
                }
                for (int i : oc[e]) {
                    int ri = m + 1 - i;
                    int lo = nxt[i] ? m + 1 - nxt[i] : 0;
                    int c = qry(f2[u], lo, ri - 1);
                    if (nxt[i])
                        c -= cr[nxt[i]];

                    if (c) y.push_back({ri, c});
                }
                build(x);
                build(y);
                f1[v] = move(x);
                f2[v] = move(y);
            }
        }
        vector<ll> ans(m + 1);
        for (int e = 0; e < n - 1; e++) {
            int a = ed[e].first;
            int b = ed[e].second;
            int u, v;
            if (par[a] == b) {
                u = b;
                v = a;
            } else {
                u = a;
                v = b;
            }
            for (int i : oc[e]) {
                int p = pre[i];
                int q = nxt[i];

                int lo = q ? m + 1 - q : 0;
                int hi = m - i;

                ll A = qry(f1[u], p, i - 1)
                     - (p ? cf[p] : 0);

                ll B = qry(d2[v], lo, hi);

                ll C = qry(d1[v], p, i - 1);

                ll D = qry(f2[u], lo, hi)
                     - (q ? cr[q] : 0);

                ans[i] = A * B + C * D;
            }
        }
        for (int i = 1; i <= m; i++) {
            cout << ans[i] << (i == m ? '\n' : ' ');
        }
    }
}
