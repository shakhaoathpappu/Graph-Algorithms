#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using pii=pair<int,int>;

#define all(a) a.begin(),a.end()
#define pb push_back
#define sz(a) ((int)a.size())

void ahcorz(){
    int n,k; string s,t; cin >> n >> k >> s >> t;
    if(s==t){
        cout << "YES\n";
        return;
    }
    string s1=s,t1=t;
    sort(all(s1)),sort(all(t1));
    if(s1!=t1||k>=n){
        cout << "NO\n";
        return;
    }
    int l=n-1-k,r=k;
    if(l>=r){
        cout << "YES\n";
        return;
    }
    for(int i=l+1; i<r; ++i) if(s[i]!=t[i]){
        cout << "NO\n";
        return;
    }
    cout << "YES\n";
}

signed main(){
    ios_base::sync_with_stdio(0),cin.tie(0);
    int t; cin >> t; while(t--) ahcorz();
}