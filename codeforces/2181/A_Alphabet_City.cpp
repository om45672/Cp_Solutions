#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;


void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> tot(26, 0);
    vector<vector<int>> freq(n, vector<int>(26, 0));
    for(int i = 0; i < n; i++){
        string s;
        cin >> s;
        for(char & c: s){
            tot[c - 'A']++;
            freq[i][c - 'A']++;
        }
    }

    for(int i = 0; i < n; i++){
        vector<int> temp = tot;
        for(int& c : temp) c *= m;
        int res = m;
        for(int j = 0; j < 26; j++){
            temp[j] -= freq[i][j] * (m + 1);
            if(temp[j] < 0){
                res = -1;
                break;
            }
            if(tot[j] - freq[i][j] != 0)
            res = min(res, temp[j] / (tot[j] - freq[i][j]));
        }
        cout << res << " ";
    }
    cout << '\n';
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