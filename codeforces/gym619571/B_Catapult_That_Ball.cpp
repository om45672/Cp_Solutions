#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e5+5;
vector<int> lg(N,0);
void pre(){
    for(int i=2;i<N;++i) lg[i] = 1+lg[i/2];
}
void solve(){
    int n; cin>>n;
    int q; cin>>q;
    vector<int> a(n);
    for(auto& it: a) cin>>it;
    int k = lg[n]+1;
    vector<vector<int>> sparse(n+1,vector<int>(k));
    for(int i=0;i<n;++i) sparse[i][0] = a[i];
    for(int j=1;(1LL<<j)<=n;++j){
        for(int i=0;i+(1<<j)<=n;++i){
            sparse[i][j] = max(sparse[i][j-1],sparse[i+(1<<(j-1))][j-1]);
        }
    }
    auto query = [&](int l,int r){
        if(l>r) return LLONG_MIN;
        int len = lg[r-l+1];
        return max(sparse[l][len],sparse[r-(1<<len)+1][len]);
    };
    int ans = 0;
    while(q--){
        int l,r; cin>>l>>r; --l,--r;
        int maxi = query(l+1,r-1);
        if(a[l]>=maxi) ans++;
    }
    cout<<ans<<endl;
}
signed main(){
    pre();
    int t; cin>>t; while(t--) solve();
    return 0;
}
