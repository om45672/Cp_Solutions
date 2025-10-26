#include<bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e18;

void solve(){
    string s; cin>>s;
    int n = s.size();
    vector<vector<int>> curr(27,vector<int>(2,INF));
    vector<vector<int>> next(27,vector<int>(2,INF));
    for(int prev = 0;prev<=26;++prev) next[prev][0] = 0;
    for(int i = n-1;i>=0;--i){
        int ch = s[i]-'a'+1;
        for(int prev=0;prev<=26;++prev){
            for(int parity = 0;parity<=1;++parity){
                int &ans = curr[prev][parity];
                ans  = INF;
                ans =min(ans,1+next[prev][parity]);
                if(prev==0){
                    ans = min(ans,next[ch][1]);
                }
                else if(ch==prev){
                    ans = min(ans,next[ch][parity^1]);
                }
                else{
                    if(parity==0) ans = min(ans,next[ch][1]);
                }
            }
        }
        next.swap(curr);
    }
    cout<<next[0][0]<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}