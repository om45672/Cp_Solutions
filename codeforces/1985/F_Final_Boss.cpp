#include<bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e18;
void solve(){
    int h,n; cin>>h>>n;
    vector<int> a(n),c(n);
    for(auto& it: a) cin>>it;
    for(auto& it: c) cin>>it;
    int low =1,high = INF;
    auto chk = [&](int mid){
        __int128_t dmg = 0;
        for(int i=0;i<n;++i){
            int use = (mid-1)/c[i]+1;
            dmg+=(__int128)a[i]*use;
            if(dmg>=h) return true;
        }
        return dmg>=h;
    };
    while(low<=high){
        int mid = (low+high)>>1;
        if(chk(mid)) high = mid-1;
        else low = mid+1;
    }
    cout<<low<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}
