#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<string> given(n);
    unordered_set<string> proved;
    proved.insert("");
    for(auto& i : given) cin >> i;
    sort(given.begin(), given.end(), [](string& a, string & b){
        return a.size() < b.size();
    });
    int res = 0;
    for(auto& s : given){
        if(s.size() == 1) proved.insert(s);
        string pre = s.substr(0, s.size() - 1);
        string suf = s.substr(1);
        if(proved.find(pre) != proved.end() && proved.find(suf) != proved.end()){
            proved.insert(s);
            res = max(res, (int)s.size());
        }
    }
    cout << res << '\n';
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