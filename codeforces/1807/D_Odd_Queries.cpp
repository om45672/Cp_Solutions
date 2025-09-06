#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n,q; cin>>n>>q;
    vector<int> a(n);
    for(auto& it: a) cin>>it;
    vector<int> psa(n);
    partial_sum(begin(a),end(a),begin(psa));
    while(q--){
        int l,r,k; cin>>l>>r>>k; --l,--r;
        int sumleft = l-1>=0?psa[l-1]:0;
        int sumright = psa.back()-psa[r];
        int ksum = (1LL*k*(r-l+1));
        if((sumleft+sumright+ksum)%2==1){
            cout<<"YES"<<endl;
        }
        else cout<<"NO"<<endl;
    }
}

signed main(){
    int t; cin>>t;
    while(t--) solve();
    return 0;
}