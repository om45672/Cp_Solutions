#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n; cin>>n;
    int mn = LLONG_MAX,mx = LLONG_MIN;
    vector<int> a(n);
    for(auto& it: a){
        cin>>it;
        mn = min(mn,it);
        mx = max(mx,it);
    }
    int x; cin>>x;
    if(x>=mn and x<=mx) cout<<"YES\n";
    else cout<<"NO\n";
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}