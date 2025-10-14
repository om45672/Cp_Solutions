#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    // Your code here
    int n;
    cin>>n;
    vector<pair<int,int>> vec(n);
    for(int i = 0; i<n; i++) cin>>vec[i].first>>vec[i].second;
    map<int,int> x,y;
    for(int i = 0; i<n; ++i){
        x[vec[i].first]++;
        y[vec[i].second]++;
    }
    int ans = 0;
    for(int i = 0; i<n; i++){
        int xp = vec[i].first, yp = vec[i].second;
        int a = x[xp], b= y[yp];
        if(--a && --b){
            ans += a*1ll*b;
        }
    }
    cout<<ans<<endl;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}