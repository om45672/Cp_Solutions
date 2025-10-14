#include <bits/stdc++.h>
const int mod = 1e9+7;
#define int long long
using namespace std;

void solve() {
    int m,n;
    cin >> m >> n;
    vector<int> arr(n);
    for(int i = 0; i < n; i++) cin >> arr[i];
    int x = 0;
    if((m & 1) == 0){
        cout << 0;
        return;
    }
    for(int &i:arr) x ^= i;
    cout << x%mod;
    return;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}