#include <bits/stdc++.h>

#define f first
#define s second
#define pb push_back
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;
typedef pair<long long, long long> pll;

const int N = 300500, inf = 1e9, mod = 1e9 + 7;
const ll INF = 1e18;

int sum(int a, int b)
{
    // a += b;
    if (a + b > 5)
        return 2;
    return a + b;

    if (a >= mod)
        a -= mod;
    return a;
}

int sub(int a, int b)
{
    a -= b;
    if (a < 0)
        a += mod;
    return a;
}

int mult(int a, int b)
{
    return 1ll * a * b % mod;
}

int bp(int a, int b)
{
    int res = 1;
    while (b)
    {
        if (b & 1)
            res = mult(res, a);
        a = mult(a, a);
        b >>= 1;
    }
    return res;
}

int inv(int x)
{
    return bp(x, mod - 2);
}

int n;
string s, t;
int dp[4];
int nxt[4];
void solve()
{
    cin >> n >> s >> t;
    for (int j = 0; j < 4; j++)
        dp[j] = nxt[j] = 0;
    dp[0] = 1;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < 4; j++)
            nxt[j] = 0;

        for (int j = 0; j < 4; j++)
        {
            int top = (j >> 0) & 1;
            int bot = (j >> 1) & 1;
            if (s[i] == '#' && top == 1)
                continue;
            if (t[i] == '#' && bot == 1)
                continue;
            top |= (s[i] == '#');
            bot |= (t[i] == '#');
            // only top
            if (top == 0 && bot == 1)
            {
                nxt[1] = sum(nxt[1], dp[j]);
            }
            // only bot
            if (top == 1 && bot == 0)
            {
                nxt[2] = sum(nxt[2], dp[j]);
            }
            // both vertical
            if (top == 0 && bot == 0)
            {
                nxt[0] = sum(nxt[0], dp[j]);
            }
            // bot horizontal
            if (top == 0 && bot == 0)
            {
                nxt[3] = sum(nxt[3], dp[j]);
            }
            // nothing
            if (top == 1 && bot == 1)
            {
                nxt[0] = sum(nxt[0], dp[j]);
            }
        }
        for (int j = 0; j < 4; j++)
            dp[j] = nxt[j];
        // for (int j = 0; j < 4; j++)
        //     cerr << dp[j] << " ";
        // cerr << endl;
    }

    if (nxt[0] == 0)
    {
        cout << "None\n";
        return;
    }
    if (nxt[0] == 1)
    {
        cout << "Unique\n";
        return;
    }
    if (nxt[0] > 1)
    {
        cout << "Multiple\n";
        return;
    }
}

int main()
{
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    for (int i = 1; i <= t; i++)
    {
        // cout << "Case #" << i << endl;
        solve();
    }
}