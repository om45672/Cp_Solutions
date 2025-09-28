#include<bits/stdc++.h>
using namespace std;
#define int long long
const int LOG = 20;
void solve(){
    int n; cin>>n;
    vector<vector<int>> sp(LOG,vector<int>(n+1));
    vector<int> lg(n+1,0);
    for(int i=0;i<n;++i){
        int x;
        cin>>x;      
        sp[0][i] = x;
        if(i>1)
        lg[i] = 1+lg[i/2];
    }
    if(n>1)
    lg[n] = 1+lg[n/2];
    int q; cin>>q;
    for(int j=1;(1LL<<j)<=n;++j){
        for(int i=0;i+(1<<j)<=n;++i){
            sp[j][i] = min(sp[j-1][i],sp[j-1][i+(1<<(j-1))]);
        }
    }
    auto query = [&](int l,int r){
        int len = lg[r-l+1];
        cout<<min(sp[len][l],sp[len][r-(1<<len)+1])<<endl;
    };
    while(q--){
        int l,r; cin>>l>>r;
        query(l,r);
    }
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int t; cin>>t; while(t--) solve();
    return 0;
}
