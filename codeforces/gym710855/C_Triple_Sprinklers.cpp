#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
#define vf views::filter
const int MOD = 1e9 + 7;
const int mod = 998244353;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << '\n'; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global

// Main Function
void solve() {
    int k; cin>>k;
    vector<array<int,3>> arr(k);
    int mini = LINF,maxi = -LINF;
    fr(i,k){
        cin>>arr[i][0]>>arr[i][1]>>arr[i][2];
        auto [x,y,r] = arr[i];
        mini = min(mini,x-r);
        maxi = max(maxi,x+r);
    }
    int ans = 0;
    rep(x,mini,maxi){
        vector<pii> intervals;
        for(auto& [spx,spy,spr]: arr){
            int dx = max(abs(x-spx),abs(x+1-spx));
            if(dx<=spr){
                int rm = spr*spr-dx*dx;
                int maxy = sqrt(rm);
                while((maxy+1)*(maxy+1)<=rm) maxy++;
                while(maxy*maxy>rm) maxy--;
                int l = spy-maxy;
                int r = spy+maxy-1;
                if(l<=r) intervals.pb({l,r});
            }
        }
        if(intervals.empty()) continue;
        sort(all(intervals));
        auto [currl,currr] = intervals[0];
        for(int i=1;i<sz(intervals);++i){
            auto [l,r] = intervals[i];
            if(l<=currr+1) currr = max(currr,r);
            else{
                ans+=(currr-currl+1);
                currl = l;
                currr = r;
            }
        }
        ans+=(currr-currl+1);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}