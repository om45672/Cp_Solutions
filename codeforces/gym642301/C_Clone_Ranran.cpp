#include <bits/stdc++.h>
#include<iostream>
using namespace std;
#define int long long
void solve() {
    int clone,work ,c; cin >>clone>>work>>c;
    int curr = 1;
    int ans =__LONG_LONG_MAX__; int cost =0;
    while(curr <= 2*c){
        ans = min(ans ,((c+curr-1)/(curr))*(work)+cost);
        curr = curr*2;
        cost +=clone;
    }
    cout <<ans<<endl;
}
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T=1;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}