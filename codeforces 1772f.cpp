#include<bits/stdc++.h>
using namespace std;

using i64 = long long;

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);

#ifdef LOCAL
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    auto solve = [&]() {
        int n, m, k; cin >> n >> m >> k;
        vector a(k + 1, vector<string>(n));
        for (int i = 0; i < k + 1; i++) {
            for (int j = 0; j < n; j++) {
                cin >> a[i][j];
            }
        }
        vector<int> cnt(k + 1);
        for (int i = 0; i < k + 1; i++) {
            for (int x = 1; x < n - 1; x++) {
                for (int y = 1; y < m - 1; y++) {
                    bool ok = true;
                    for (auto [dx, dy] : {pair(1, 0), {0, 1}, {-1, 0}, {0, -1}}) {
                        ok &= a[i][x][y] != a[i][x + dx][y + dy];
                    }
                    cnt[i] += ok;
                }
            }
        }
        vector<int> ord(k + 1);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](auto i, auto j) {
            return cnt[i] > cnt[j];
        });
        cout << ord[0] + 1 << '\n';
        vector<vector<int>> ans;
        for (int i = 0; i < k; i++) {
            for (int x = 0; x < n; x++) {
                for (int y = 0; y < m; y++) {
                    if (a[ord[i]][x][y] != a[ord[i + 1]][x][y]) {
                        ans.push_back({1, x + 1, y + 1});
                    }
                }
            }
            ans.push_back({2, ord[i + 1] + 1});
        }
        cout << ans.size() << '\n';
        for (auto v : ans) {
            for (int i = 0; i < int(v.size()); i++) {
                cout << v[i] << " \n"[i == int(v.size()) - 1];
            }
        }
    };
    
    solve();
    return 0;
}
