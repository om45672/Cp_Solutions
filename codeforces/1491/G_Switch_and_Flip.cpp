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
    int n; cin>>n;
    vi c(n);
    fr(i,n){
        cin>>c[i];
        --c[i];
    }
    vi a,vis(n);
    fr(i,n){
        if(vis[i]) continue;
        int j = i;
        while(!vis[j]){
            vis[j] = 1;
            j = c[j];
        }
        a.pb(i);
    }
    vector<pii> ans;
    auto s = [&](int i,int j){
        swap(c[i],c[j]);
        ans.pb({i,j});
    };
    auto f = [&](int u,int v){
        s(u,v);
        while(1){
            if(c[u]!=v) s(u,c[u]);
            else if(c[v]!=u) s(v,c[v]);
            else{
                s(u,v);
                break;
            }
        }
    };
    for(int i=0;i+1<sz(a);i+=2) f(a[i],a[i+1]);
    int u = a.back();
    if(c[u]!=u){
        if(sz(a)==1){
            int v = c[u];
            s(u,v);
            s(c[u],v);
            while(1){
                if(c[u]!=v){
                    s(u,c[u]);
                } else if(c[v]!=u){
                    s(v,c[v]);
                } else{
                    s(u,v);
                    break;
                }
            }
        } else{
            int i =0;
            while(c[i]!=i) i++;
            f(u,i);
        }
    }
    cout<<sz(ans)<<endl;
    for(auto& [x,y]: ans) cout<<x+1<<" "<<y+1<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}