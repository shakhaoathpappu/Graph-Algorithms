#include<bits/stdc++.h>
using namespace std;

int main()
{
    int t; cin >> t;
    while(t--) {
        int n; cin >> n;
        vector<int> deg(n + 1, 0);
        for(int i = 1; i < n; i++) {
            int a, b; cin >> a >> b;
            deg[a]++;
            deg[b]++;
        }
        string s; cin >> s;
        s = " " + s;
        int x = 0, y = 0;
        int c[2] = {0, 0};

        for(int i = 2; i <= n; i++) {
            if(deg[i] == 1) {
                if(s[i] == '?') x++;
                else c[s[i] - '0']++;
            }
            else if(s[i] == '?') y++;
        }
        if(s[1] == '?') {
            int add = (c[0] == c[1] && y % 2);
            cout << max(c[0], c[1]) + (x + add)/2 << endl;
        }
        else cout << (x + 1) / 2 + c[1 - (s[1] - '0')] << endl;
    }
}