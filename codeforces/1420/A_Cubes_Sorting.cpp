#include<bits/stdc++.h>
using namespace std;
#define int long long
#define yes cout<<"YES\n"
#define no cout<<"NO\n"
void solve(){
    int n; cin>>n;
    vector<int> a(n);
    for(auto& it: a) cin>>it;
    for(int i=0;i<n-1;++i){
        if(a[i]<=a[i+1]){
            yes; return ;
        }
    }
    no;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}