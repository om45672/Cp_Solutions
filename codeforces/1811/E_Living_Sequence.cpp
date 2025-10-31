#include<bits/stdc++.h>
using namespace std;
#define int long long

int dp[80];

int f(string &num, int idx = 0, bool tight = 1, bool four = 0) {
    if (idx == num.size()) return four;
    int &ans = dp[(4*idx)+(2*tight)+four];
    if (ans != -1) return ans;
    ans = 0;
    int lim = tight ? num[idx] - '0' : 9;
    for (int d = 0; d <= lim; ++d) {
        bool newTight = tight && (d == lim);
        bool newFour = four || (d == 4);
        ans += f(num, idx + 1, newTight, newFour);
    }
    return ans;
}  

void solve(){
    int k; cin>>k;
    int high = 1e14,low = 1;
    while(low<=high){
        int mid = (low+high)>>1;
        memset(dp,-1,sizeof(dp));
        string s = to_string(mid);
        int idx = mid-f(s);
        if(idx>=k) high = mid-1;
        else low = mid+1;
    }
    cout<<low<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}