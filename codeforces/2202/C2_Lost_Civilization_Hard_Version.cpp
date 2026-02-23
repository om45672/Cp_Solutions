#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n; cin>>n;
    vector<int>  a(n);
    for(int i=0;i<n;++i) cin>>a[i];
    int ans = 0;
    vector<int> PSE(n,-1);
    stack<int> st;
    for(int i=0;i<n;++i){
        while(!st.empty() and (a[st.top()]>=a[i])) st.pop();
        if(!st.empty()) PSE[i] = st.top();
        st.push(i);
    }
    int last = 0;
    for(int i=0;i<n;++i){
        if(i and (a[i]>(a[i-1]+1))) last=i;
        int add = 0;
        if(last>PSE[i]){
            add = 0;
        }
        else add = PSE[i]+1;
        ans+=1LL*(i-add+1)*(n-i);
    }
    cout<<ans<<endl;
}

signed main(){
    int t; cin>>t;
    while(t--) solve();
    return 0;
}