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
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
// Global
// tc: 3k*3k*32*_random()
// with fenwick can get rid of one of the 3*k (kind of LIS dp)
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    vi a(n),b(n),c(n);
    fr(i,n) cin>>a[i];
    fr(i,n) cin>>b[i];
    fr(i,n) cin>>c[i];
    int maxi = -1;
    fr(_,150){
        vi col(n+1);
        rep(i,1,n) col[i] = rng()%m;
        vector<vi> bit(1<<m,vi(n+1,-1));
        auto upd = [&](int mask,int idx,int val){
            for(;idx<=n;idx+=idx&-idx) bit[mask][idx] = max(bit[mask][idx],val);
        };
        auto qry = [&](int mask,int idx){
            int res = -1;
            for(;idx>0;idx-=idx&-idx) res = max(res,bit[mask][idx]);
            return res;
        };
        fr(i,n){
            int curr = col[b[i]];
            vector<pii> arr;
            arr.pb({1<<curr,c[i]});
            fr(mask,1<<m){
                if((mask&(1<<curr))==0){
                    int prev = qry(mask,a[i]);
                    if(prev!=-1) arr.pb({mask|1<<curr,prev+c[i]});
                }
            }
            for(auto& [mask,val]: arr){
                upd(mask,a[i],val);
                if(mask==(1<<m)-1) maxi = max(maxi,val);
            }
        }
    }
    print(maxi);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}