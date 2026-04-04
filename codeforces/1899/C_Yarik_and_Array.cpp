#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
// #define int long long

void solve(){
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n;++i)
        cin >> a[i];
    int curr = a[0], best = a[0];
    for (int i = 1; i < n;++i){
        if((a[i]&1)!=(a[i-1]&1)){
            curr = max(a[i], curr + a[i]);
        } else
            curr = a[i];
        best = max(best, curr);
    }
    cout << best << endl;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while(t--) solve();
    return 0;
}