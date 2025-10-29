#include<bits/stdc++.h>
using namespace std;
#define int long long

int dp[160];

int f(string& num,int idx= 0,int dist = 0,bool tight = 1){
    if(dist>3) return 0;
    if(idx==(int)num.size()) return 1;
    int &ans = dp[idx*8+dist*2+tight];
    if(ans!=-1) return ans;
    ans = 0;
    int lim = tight?(num[idx]-'0'):9;
    for(int i=0;i<=lim;++i){
        bool newtight = tight and (i==lim);
        ans = (ans+f(num,idx+1,dist+(i!=0),newtight));
    }
    return ans;
}

void solve(){
    memset(dp,-1,sizeof(dp));
    int l,r; cin>>l>>r;
    --l;
    string rr = to_string(r);
    int ansr = f(rr);
    memset(dp,-1,sizeof(dp));
    string ll = to_string(l);
    cout<<ansr-f(ll)<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}