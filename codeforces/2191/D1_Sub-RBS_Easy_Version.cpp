#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
#define fr(i,n) for(int i=0;i<n;++i)
#define per(i,n,b) for(int i=n;i>=b;--i)
void solve() {
    int n; cin>>n;
    string s; cin>>s;
    vector<int> suff(n+1,0);
    per(i,n-1,0) suff[i] = suff[i+1]+(s[i]=='(');
    bool found = 0;
    fr(i,n-1){
        if(s[i]==')' and s[i+1]=='('){
            if(i+2<n and suff[i+2]>0){
                found = 1;
                break;
            }
        }
    }
    if(found) cout<<n-2<<endl;
    else cout<<-1<<endl;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while(t--) solve();
    return 0;
}