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
using vll = vector<ll>;
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << endl; return; } while(0)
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
pii take[32][3][3];
// Main Function
void solve() {
    int x,y; cin>>x>>y;
    vector<vi> dp(3,vi(3,0));
    fr(z,31){
        vector<vi> ndp(3,vi(3,LINF));
        int sx = (x>>z)&1;
        int  sy = (y>>z)&1;
        fr(i,3) fr(j,3){
            for(auto& [p,q]: {pair(0,0),{0,1},{1,0}}){
                int cp = i;
                if(cp==0){
                    if(p<sx) cp=1;
                    else if(p>sx) cp=2;
                }
                int cq = j;
                if(cq==0){
                    if(q<sy) cq=1;
                    else if(q>sy) cq=2;
                }
                int curr = 0;
                if(cp==1) curr+=(sx-p)*(1LL<<z);
                else if(cp==2) curr+=(p-sx)*(1LL<<z);
                if(cq==1) curr+=(sy-q)*(1LL<<z);
                else if(cq==2) curr+=(q-sy)*(1LL<<z);
                int total = curr+dp[cp][cq];
                if(total<ndp[i][j]){
                    ndp[i][j] = total;
                    take[z][i][j] = {p,q};
                }
            }
        }
        dp.swap(ndp);
    }
    int p =0,q=0;
    int currp=0,currq=0;
    per(i,30,0){
        auto [sp,sq] = take[i][currp][currq];
        if(sp) p|=(1LL<<i);
        if(sq) q|=(1LL<<i);
        int sx = (x>>i)&1;
        int sy = (y>>i)&1;
        if(currp==0){
            if(sp<sx) currp=1;
            else if(sp>sx) currp=2;
        }
        if(currq==0){
            if(sq<sy) currq=1;
            else if(sq>sy) currq=2;
        }
    }
    cout<<p<<" "<<q<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}