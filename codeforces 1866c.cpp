#include <bits/stdc++.h>
using namespace std;
using i64 = int64_t;
constexpr i64 mod = 998244353;
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n;
  cin >> n;
  vector<vector<pair<int, int>>> g(n + 1);
  vector<vector<int>> h(n + 1);
  queue<int> q;
  vector<int> d(n + 1);
  for (int i = 1; i <= n; i += 1) {
    cin >> d[i];
    for (int j = 0; j < d[i]; j += 1) {
      int v, w;
      cin >> v >> w;
      g[i].emplace_back(v, w);
      h[v].push_back(i);
    }
    if (d[i] == 0) { q.push(i); }
  }
  vector<i64> c0(n + 1), c1(n + 1), c10(n + 1);
  auto add = [&](i64 &x, i64 y) {
    if ((x += y) >= mod) { x -= mod; }
  };
  while (not q.empty()) {
    int u = q.front();
    q.pop();
    for (int v : h[u]) {
      if (not(d[v] -= 1)) { q.push(v); }
    }
    for (auto [v, w] : g[u]) {
      add(c10[u], w == 1 ? c0[v] : c1[u]);
      add(c10[u], c1[u] * c0[v] % mod);
      add(c10[u], c10[v]);

      add(c0[u], c0[v]);
      add(c0[u], w == 0);

      add(c1[u], c1[v]);
      add(c1[u], w == 1);
    }
  }
  cout << c10[1];
}