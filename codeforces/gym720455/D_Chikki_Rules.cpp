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

    if(accumulate(arr.begin(), arr.end(), 0ll) != accumulate(brr.begin(), brr.end(), 0ll)){
        cout << -1 << '\n';
        return;
    }
    int res = 0;
    sort(arr.rbegin(), arr.rend());
    sort(brr.rbegin(), brr.rend());
    int surplus = 0;
    
    fr(i, n){
        surplus += arr[i] - brr[i];
        res += max(0ll, arr[i] - brr[i]);
        if(surplus < 0){
            cout << -1 << '\n';
            return;
        }
    }
    if(surplus == 0) cout << res << '\n';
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