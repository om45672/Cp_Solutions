#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<vector<int>> arr(n, vector<int>(n, 0))   ;
    int a = 1;
    fr(i, n){
        fr(j, n) arr[i][j] = a++;
    }
    int hi = 0;
    fr(i, n){
        fr(j, n){
            int s = arr[i][j];
            if(i != 0) s += arr[i - 1][j];
            if(j != 0) s += arr[i][j - 1];
            if(i != n - 1) s += arr[i + 1][j];
            if(j != n - 1) s += arr[i][j + 1];
            // arr[i][j] = a++;
            hi = max(hi, s);
        } 
        
    }
    cout << hi << '\n';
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