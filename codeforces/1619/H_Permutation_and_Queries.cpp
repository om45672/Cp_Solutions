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
    int n,q; cin>>n>>q;
    vi a(n+1),rev(n+1),jmp(n+1);
    int b = sqrt(n)+1;
    rep(i,1,n) cin>>a[i];
    rep(i,1,n) rev[a[i]] = i;
    rep(i,1,n){
        int curr = i;
        fr(_,b) curr = a[curr];
        jmp[i] = curr;
    }
    fr(_,q){
        int t; cin>>t;
        if(t&1){
            int x,y; cin>>x>>y;
            swap(a[x],a[y]);
            rev[a[x]] = x;
            rev[a[y]] = y;
            int curr = x;
            fr(i,b) curr = a[curr];
            jmp[x] = curr;
            curr = x;
            fr(i,b){
                jmp[rev[curr]] = rev[jmp[curr]];
                curr = rev[curr];
            }
            curr = y;
            fr(i,b) curr = a[curr];
            jmp[y] = curr;
            curr = y;
            fr(i,b){
                jmp[rev[curr]] = rev[jmp[curr]];
                curr = rev[curr];
            }
        } else {
            int i,k; cin>>i>>k;
            while(k>=b){
                i = jmp[i];
                k-=b;
            }
            while(k--) i=a[i];
            cout<<i<<'\n';
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}