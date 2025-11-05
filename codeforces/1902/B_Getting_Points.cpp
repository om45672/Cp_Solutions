#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n,p,l,t; cin>>n>>p>>l>>t;
    int low =1,high = n;
    auto chk = [&](int mid) {
        int total_tasks = (n + 6) / 7;
        int completed = min(total_tasks, mid * 2);
        int total_points = mid * l + completed * t;
        return total_points >= p;
    };


    while(low<=high){
        int mid = (low+high)>>1;
        if(chk(mid)) high = mid-1;
        else low=mid+1;
    }
    cout<<n-low<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t =1;
    cin>>t;
    while(t--) solve();
    return 0;
}