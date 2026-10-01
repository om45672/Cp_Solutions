#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int n,q; cin >>n>> q;
    fr(i, q){
        int a, b;
        cin >> a >> b;
        if(a==b){
            cout <<0<<endl;
            continue;
        }if((a&b)==0) {
            cout <<a+b<<endl;
            continue;
        }
        int ans = __LONG_LONG_MAX__;
        // case 1 
        int t = 1;
        while((t&a) != 0 || (t&b)!=0) t = t*2;
        if(t <=n) ans = a +b +t*2;
        int fr = 1;
        while((fr&a) != 0) fr = fr*2;
        if(fr > n){
            cout <<"-1"<<endl;
            continue;
        }
         int sec =1;
         while((sec&b)!=0) sec = sec*2;
         if(sec > n){
            cout <<"-1"<<endl;
            continue;
         } ans = min(ans,a + 2*fr + 2*sec +b);
         cout << ans<<endl;
    }
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t=1;

    while (t--) {
        solve();
    }
    return 0;
}