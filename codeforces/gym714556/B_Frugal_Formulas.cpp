#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> arr(n, 0);
    int res = 0;
    bool nonOne = false;
    for(int i = 0; i < n; i++){
        cin >> arr[i];
        if(arr[i] != 1){
            nonOne = true;
            res += arr[i];
        }
    } 
    if(res == 0) cout << 1 << '\n';
    else cout << res << '\n';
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