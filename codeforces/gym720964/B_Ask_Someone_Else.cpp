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
    int n,k; cin>>n>>k;
    vi a(n); 
    vector<vi> adj(n);
    fr(i,n){
        cin>>a[i]; --a[i];
        adj[a[i]].pb(i);
    }
    vi comps,vis(n,0);
    int ans = 0;
    queue<int> q;
    q.push(0); vis[0] = 1;
    while(!q.empty()){
        auto node =q.front(); q.pop();
        ans++;
        for(auto& it: adj[node]){
            if(!vis[it]){
                vis[it] = 1;
                q.push(it);
            }
        }
    }
    fr(i,n){
        if(!vis[i]){
            int curr = 0;
            q.push(i); vis[i] = 1;
            while(!q.empty()){
                auto node = q.front(); q.pop();
                curr++;
                if(!vis[a[node]]){
                    vis[a[node]] = 1;
                    q.push(a[node]);
                }
                for(auto& it: adj[node]){
                    if(!vis[it]){
                        vis[it] = 1;
                        q.push(it);
                    }
                }
            }
            comps.pb(curr);
        }
    }
    sort(rall(comps)); comps.resize(k);
    print(ans+accumulate(all(comps),0LL));
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}