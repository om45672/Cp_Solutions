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
    int n,m,s,t; cin>>n>>m>>s>>t;
    vector<vi> adj1(n),adj2(n);
    fr(i,m){
        int a,b,o; cin>>a>>b>>o;
        --a,--b;
        if(o==1){
            adj1[a].pb(b);
            adj1[b].pb(a);
        } else{
            adj2[a].pb(b);
            adj2[b].pb(a);
        }
    }
    --s,--t;
    priority_queue<array<int,4>,vector<array<int,4>>,greater<>> pq;
    vi dist(n,LINF);
    dist[s] = 0;
    pq.push({0,0,0,s}); // wt, last , last to last
    while(!pq.empty()){
        auto [wt,last,seclast,node] = pq.top(); pq.pop();
        if(node==t) print(wt);
        if(wt>dist[node]) continue;
        if((last==seclast) and (last!=0)){
            if(last==1){
                for(auto& it: adj2[node]){
                    int ndist = 1+dist[node];
                    if(ndist<dist[it]){
                        dist[it] = ndist;
                        pq.push({ndist,2,last,it});
                    }
                }
            } else if(last==2){
                for(auto& it: adj1[node]){
                    int ndist = 1+dist[node];
                    if(ndist<dist[it]){
                        dist[it] = ndist;
                        pq.push({ndist,1,last,it});
                    }
                }
            }
        } else{
            for(auto& it: adj2[node]){
                int ndist = 1+dist[node];
                if(ndist<dist[it]){
                    dist[it] = ndist;
                    pq.push({ndist,2,last,it});
                }
            }
            
            for(auto& it: adj1[node]){
                int ndist = 1+dist[node];
                if(ndist<dist[it]){
                    dist[it] = ndist;
                    pq.push({ndist,1,last,it});
                }
            }
        }
    }
    print(-1);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}