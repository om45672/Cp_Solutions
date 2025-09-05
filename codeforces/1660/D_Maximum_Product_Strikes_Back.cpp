#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long
using vi = vector<int>;
using pii = pair<int,int>;

void solve() {
    int n; cin >> n;
    vi a(n); for(auto &x: a) cin >> x;

    int l = 0;
    int t = 0, mt = 0, minus = 0;
    int maxi = -1;
    pii ans = {0, n}; // default remove all

    auto check = [&](int L, int R, int t, int mt, int minus) {
        if (L > R) return;
        if (minus % 2 == 0) {
            if (t+mt > maxi) {
                maxi = t+mt;
                ans = {L, n-R-1};
            }
        } else {
            int tt=t, tmt=mt;
            int posL=L;
            for(; posL<=R; posL++) {
                if(a[posL]==2) tt--;
                if(a[posL]==-2) tmt--;
                if(a[posL]<0) { posL++; break; }
            }
            if (tt+tmt > maxi) {
                maxi = tt+tmt;
                ans = {posL, n-R-1};
            }
            tt=t; tmt=mt;
            int posR=R;
            for(; posR>=L; posR--) {
                if(a[posR]==2) tt--;
                if(a[posR]==-2) tmt--;
                if(a[posR]<0) { posR--; break; }
            }
            if (tt+tmt > maxi) {
                maxi = tt+tmt;
                ans = {L, n-posR-1};
            }
        }
    };

    for (int i=0;i<=n;i++) {
        if (i==n || a[i]==0) {
            check(l, i-1, t, mt, minus);
            l=i+1;
            t=mt=minus=0;
        } else {
            if (a[i]==2) t++;
            else if (a[i]==-2) mt++, minus++;
            else if (a[i]==-1) minus++;
        }
    }

    cout << ans.first << " " << ans.second <<endl;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int T; cin >> T;
    while(T--) solve();
}
