#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for(int& i : arr) cin >> i;
    
    map<int, int> mp;
    for(int& i : arr) mp[i]++;

    int res = 0;
    for(auto& [k, v] : mp){
        res += v >> 1;
        v %= 2;
        if(v != 0){
            if(mp[k - 1] != 0){
                res++;
                mp[k]--;
            }
            if(mp[k + 1] != 0){
                res++;
                mp[k]--;
                mp[k + 1]--;
            }
        }
    }
    cout << res << '\n';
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