#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,a,b) for(int i=a;i<=b;++i)

void solve(){
    int a,b,c,d; cin>>a>>b>>c>>d;
    int ans = 0;

    rep(y, b, c){
        int lowx = max(a, c - y + 1);
        int upx  = b;
        if(lowx > upx) continue;
        int split = d - y + 1;
        int l1 = lowx;
        int r1 = min(upx, split);
        if(l1 <= r1){
            int cntx = r1 - l1 + 1;
            int first = (l1 + y - c);
            int last  = (r1 + y - c);
            ans += cntx * (first + last) / 2;
        }
        int l2 = max(lowx, split + 1);
        int r2 = upx;
        if(l2 <= r2){
            ans += (r2 - l2 + 1) * (d - c + 1);
        }
    }
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    solve();
}
