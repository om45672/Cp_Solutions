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
    int n; cin>>n;
    vector<int> a(n);
    map<int,int> mpp;
    set<int> st;
    fr(i,n){
        cin>>a[i];
        mpp[a[i]]++;
        st.insert(a[i]);
    }
    int mex = 0;
    while(st.count(mex)) mex++;
    if(mex==0) cout<<"NO"<<endl;
    else if(mex==1){
        if(mpp[0]==1) cout<<"YES"<<endl;
        else cout<<"NO"<<endl;
    }
    else{
        cout<<"YES"<<endl;
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while(t--) solve();
    return 0;
}