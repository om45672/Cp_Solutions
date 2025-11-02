#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n; cin >> n;
    vector<int> arr(n, 0);
    for(int i = 0; i < n; i++) cin >> arr[i];
    map<int, int> mp;
    for(int i = 0; i < n; i++) mp[arr[i]] = i;
    sort(arr.rbegin(), arr.rend());
    int res = 1;
    for(int i = 1; i < n; i++){
        if(mp[arr[i]] < mp[arr[i - 1]]) res++;
    }
    cout << res << '\n';
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}