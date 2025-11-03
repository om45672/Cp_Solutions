#include<bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e18;
int m,n;
vector<int> a,b;

void solve(){
    cin>>n>>m;
    a.resize(n);
    b.resize(m);
    for(auto& it: a) cin>>it;
    for(auto& it: b) cin>>it;
    vector<int> back(m),forw(m);
    int j = n-1;
    for(int i=m-1;i>=0;--i){
        while(j>=0 and a[j]<b[i])j--;
        back[i] = j--;
    }
    j = 0;
    for(int i=0;i<m;++i){
        while(j<n and a[j]<b[i]) j++;
        forw[i] = j++;
    }
    if(forw.back()<n){
        cout<<0<<endl;
        return ;
    }
    int ans = INF;
    for(int i=0;i<m;++i){
        int prev = i==0?-1:forw[i-1];
        int nxt = i+1==m?n:back[i+1];
        if(nxt>prev) ans = min(ans,b[i]);
    }
    cout<<(ans==INF?-1:ans)<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}