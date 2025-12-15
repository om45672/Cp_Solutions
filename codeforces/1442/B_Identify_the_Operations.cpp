#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mod 998244353

int mul(int a,int b,int M=mod){
    return ((a%M)*(b%M))%M;
}

void solve(){
    int n,k;cin>>n>>k;
    vector<int> a(n),b(k);
    vector<int> idx(n+1),freq(n,1);
    for(int i=0;i<n;++i){
        cin>>a[i];
        idx[a[i]] =i;
    }
    for(int i=0;i<k;++i){
        cin>>b[i];
    }
    reverse(begin(b),end(b));
    int ans = 1;
    for(int i=0;i<k;++i){
        int curr = idx[b[i]];
        freq[curr]--;
        int left = curr>0?freq[curr-1]:0;
        int right = curr<n-1?freq[curr+1]:0;
        ans = mul(ans,left+right);
    }
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}