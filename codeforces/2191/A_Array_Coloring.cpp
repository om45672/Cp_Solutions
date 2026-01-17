#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
#define fr(i,n) for(int i=0;i<n;++i)
void solve() {
    map<int,int> mpp;
    int n; cin>>n;
    vector<int> a(n);
    fr(i,n){
        cin>>a[i];
        if(i&1) mpp[a[i]] = 1;
        else mpp[a[i]] = 2;
    }
    sort(begin(a),end(a));
    for(int i=1;i<n;++i){
        if(mpp[a[i]]==mpp[a[i-1]]){
            cout<<"NO"<<endl;
            return ;
        }
    }
    cout<<"YES"<<endl;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while(t--) solve();
    return 0;
}