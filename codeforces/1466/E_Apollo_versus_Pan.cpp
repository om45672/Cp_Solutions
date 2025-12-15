#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = (int)1e9+7;
const int MAXB = 60;
void solve(){
    int n; cin>>n;
    vector<int> a(n);
    vector<int> cnt(MAXB,0);
    for(auto& it: a){
        cin>>it;
        for(int b=0;b<MAXB;++b){
            if(it&(1LL<<b)) cnt[b]++;
        }
    }
    int ans =0;
    auto getor  = [&](int k)->int{
        int res = 0;
        for(int b=0;b<MAXB;++b){
            int pw = (1LL<<b)%mod;
            if(k&(1LL<<b)){
                res = (res+n*pw)%mod;
            }
            else res = (res+cnt[b]*pw)%mod;
        }
        return res;
    };
    auto getand = [&](int k)->int{
        int res = 0;
        for(int b=0;b<MAXB;++b){
            if(k&(1LL<<b)){
                res = (res+cnt[b]*((1LL<<b)%mod))%mod;
            }
        }
        return res;
    };
    for(auto& it: a){
        ans = (ans+(getor(it)*getand(it))%mod)%mod;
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