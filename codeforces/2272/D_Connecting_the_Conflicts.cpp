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
    vi N(k+1),P(k+1);
    rep(i,1,k){
        int n; cin>>n;
        N[i] = n;
        vi deg(n+1,0),xr(n+1,0);
        fr(j,n-1){
            int u,v; cin>>u>>v;
            deg[u]++,deg[v]++;
            xr[u]^=v;
            xr[v]^=u;
        }
        if(n==1) P[i] = 1;
        else {
            rep(j,1,n){
                if(deg[j]==1){
                    P[i] = xr[j];
                    break;
                }
            }
        }
    }
    int base = 1;
    rep(i,1,k) if(N[i]>=2){
        base = i;
        break;
    }
    rep(i,1,k){
        if(i==base) continue;
        cout<<base<<" "<<P[base]<<" "<<i<<" "<<P[i]<<'\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}