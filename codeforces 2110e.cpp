#include<bits/stdc++.h>
using namespace std;
#define ll long long
using pii = pair<int, int>;
const int N = 2000005;

int n, d[N], h[N], num, o, s[N], flg[N];

struct E {
    int x, t;
} e[N];

void add(int u, int v)
{
    e[++num] = {h[u], v};
    h[u] = num;
}

void Add(int u, int v)
{
    add(u, v);
    add(v, u);
    d[u]++;
    d[v]++;
}

void dfs(int u)
{
    for(int &i = h[u]; i; i = e[i].x) {
        if(!flg[i >> 1]) {
            flg[i >> 1] = 1;
            dfs(e[i].t);
        }
    }

    if(u <= 2 * n && u % 2 == 0) {
        s[++o] = u / 2;
    }
}

void solve()
{
    cin >> n;
    num = 1;
    o = 0;

    for(int i = 1; i <= 4 * n; i++) {
        h[i] = 0;
        d[i] = 0;
        flg[i] = 0;
    }
    map<pii, int> mp;
    int tot = 2 * n;
    for(int i = 1; i <= n; i++) {
        int v, p;
        cin >> v >> p;

        if(!mp[{0, v}]) mp[{0, v}] = ++tot;
        if(!mp[{1, p}]) mp[{1, p}] = ++tot;

        Add(mp[{0, v}], 2 * i - 1);
        Add(mp[{1, p}], 2 * i);
        Add(2 * i - 1, 2 * i);
    }
    vector<int> vec;
    for(int i = 1; i <= tot; i++) {
        if(d[i] % 2 != 0) vec.push_back(i);
    }

    if(vec.size() >= 3) {
        cout << "NO" << endl;
        return;
    }
    if(vec.size() == 0) vec.push_back(tot);
    dfs(vec[0]);
    if(o != n) {
        cout << "NO" << endl;
        return;
    }
    cout << "YES" << endl;
    for(int i = 1; i <= o; i++) {
        cout << s[i] << " ";
    }
    cout << endl;
}

int main()
{
    int t; cin >> t;
    while(t--) {
        solve();
    }
}