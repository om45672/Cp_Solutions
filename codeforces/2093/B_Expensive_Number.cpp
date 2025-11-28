#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    string s;
    cin >> s;
    int j = s.size() - 1;
    int c = 0;
    while(j >= 0 && s[j] == '0'){
        j--;
        c++;
    } 
    for(int i = 0; i < s.size(); i++)if(s[i] != '0') c++;
    cout << c - 1<< '\n';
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