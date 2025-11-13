#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200'004
int bit[N];

void add(int idx,int val){for(;idx<N;idx+=idx&-idx) bit[idx]+=val;}
int get(int idx){int ret = 0; for(;idx>0;idx-=idx&-idx)ret+=bit[idx]; return ret;}

void solve(){
    int n; cin>>n;
    vector<pair<int,int>> arr(n);
    for(auto& [a,b]: arr) cin>>a>>b;
    sort(begin(arr),end(arr));
    vector<int> b(n);
    for(int i=0;i<n;++i) b[i] = arr[i].second;
    auto temp = b;
    sort(begin(temp),end(temp));
    temp.erase(unique(temp.begin(),temp.end()),temp.end());
    for(int i=0;i<=n+3;++i) bit[i] = 0;
    for(int i=0;i<n;++i) b[i] = lower_bound(begin(temp),end(temp),b[i])-begin(temp)+1;
    int ans =0;
    for(int i=0;i<n;++i){
        ans+=get(n)-get(b[i]);
        add(b[i],1);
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