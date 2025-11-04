#include<bits/stdc++.h>
using namespace std;
#define int long long
vector<int> a;
bool ask(int r){
    cout<<"? "<<r<<" ";
    int sum = 0;
    for(int i=1;i<=r;++i){
        cout<<i<<" ";
        sum+=a[i-1];
    }
    cout<<endl;
    int x; cin>>x;
    return x-sum;
}

void solve(){
    int n;cin>>n;
    a.resize(n);
    for(auto& it: a) cin>>it;   
    int low = 1,high = n;
    while(low<=high){
        int mid = (low+high)>>1;
        if(ask(mid)) high = mid-1;
        else low = mid+1;
    }
    cout<<"! "<<low<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}