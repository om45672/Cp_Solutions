#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n; cin>>n;
    vector<int> a(n);
    for(auto& it: a) cin>>it;
    int ans = 0;
    int covered = -1;
    vector<array<int,3>> s;
    for(int i=0;i<n;++i){
        for(auto& t: s){
            t[2] = __gcd(t[2],a[i]);
        }
        s.push_back({i,i,a[i]});
        int cnt =0 ;
        for(int j=0;j<(int)s.size();++j){
            if(cnt>0 and s[j][2]==s[cnt-1][2]){
                s[cnt-1][1] =s[j][1];
            }
            else s[cnt++] = s[j];
        }
        s.resize(cnt);
        for(auto& t: s){
            int at = i-t[2]+1;
            if(t[0]<=at and at<=t[1]){
                if(at>covered){
                    ans++;
                    covered=i;
                }
            }
        }
        cout<<ans<<" \n"[i==n-1];
    }
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}