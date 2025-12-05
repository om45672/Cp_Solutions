#include<bits/stdc++.h>
using namespace std;
#define int long long
long long calc(long long n) {
    __int128 x;
    long long c5 = 0, c6 = 0, c7 = 0;

    if (n >= 5) {
        x = (__int128)n * (n-1) * (n-2) * (n-3) * (n-4);
        c5 = (long long)(x / 120);
    }

    if (n >= 6) {
        x = (__int128)n * (n-1) * (n-2) * (n-3) * (n-4) * (n-5);
        c6 = (long long)(x / 720);
    }

    if (n >= 7) {
        x = (__int128)n * (n-1) * (n-2) * (n-3) * (n-4) * (n-5) * (n-6);
        c7 = (long long)(x / 5040);
    }

    return c5 + c6 + c7;
}

void solve(){
    int n; cin>>n;
    cout<<calc(n)<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}