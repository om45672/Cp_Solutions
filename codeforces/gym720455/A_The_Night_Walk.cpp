#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int n,l,d; cin >>n>>l>>d;
    int ans =0;
    vector<int>pos(n);
    for(int i=0;i<n;i++) cin >>pos[i];
    sort(pos.begin(),pos.end());
    int t = d/l;
    ans += n*t;
   int extra =0;
   int left = d%l;
   if(t%2==0) {
    for(int i=0;i<n;i++) if(pos[i] <=left) ans++;
   }else for(int i=0;i<n;i++) if( l -pos[i] <=left) ans++;
   cout <<ans<<endl;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}