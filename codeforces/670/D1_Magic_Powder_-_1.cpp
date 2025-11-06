#include<bits/stdc++.h>
using namespace std;
#define int long long
const int INF  = 1e10;
void solve(){
    int n,k; cin>>n>>k;
    vector<int> a(n),b(n);
    for(auto& it: a) cin>>it;
    for(auto& it: b) cin>>it;
    int low = 0,high  = INF;
    auto chk = [&](int mid)->bool{
        int powder = 0;
        for(int i=0;i<n;++i){
            int need = a[i]*mid;
            powder+=max(0LL,need-b[i]);
            if(powder>k) return 0;
        }
        return powder<=k;
    };
    while(low<=high){
        int mid = (low+high)>>1;
        if(chk(mid)) low =mid+1;
        else high = mid-1;
    }
    cout<<high<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}