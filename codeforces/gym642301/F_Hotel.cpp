#include <bits/stdc++.h>
#include<iostream>
using namespace std;
#define int long long
void solve() {
    int n; cin >>n;
    int s,d; cin >>s>>d;
    int temp =0;
    for(int i=0;i<n;i++){
        string str; cin >>str;
        if(str[0]==str[1] &&str[1]==str[2]){
           int ans = __LONG_LONG_MAX__;
           ans = min(ans,3*s);
           ans = min(ans,s+d);
           ans = min(ans,2*d);
           temp += ans;
        }else if(str[0] != str[1] && str[1] != str[2] && str[2] != str[0]){
          temp += min(3*s,3*d);
        }else{
            int ans = min(s,d);
            ans += min(d,2*s);
            temp += ans;
        }
    }
    cout <<temp<<endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T=1;
    while (T--) {
        solve();
    }
    return 0;
}