#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> arr(n), brr(n);
    for(int& i : arr) cin >> i;   
    for(int& i : brr) cin >> i;
    int surplus = 0;
    int res = 0;
    fr(i, n){
        if(__LONG_LONG_MAX__ - surplus > brr[i] - arr[i])
        surplus -= brr[i] - arr[i];
        else{
            cout << -1 << '\n';
            return;   
        }
        if(__LONG_LONG_MAX__ - res > surplus)
        res += surplus;
        else{
            cout << -1 << '\n';
            return;
        }

        if(surplus < 0){
            cout << -1 << '\n';
            return;
        }
        if((__LONG_LONG_MAX__ >> 1) > surplus)
        surplus <<= 1LL;
        else{
            cout << -1 << '\n';
            return;
        }
    }  
    if(surplus == 0) 
    cout << res << '\n';
    else cout << -1 << '\n';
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