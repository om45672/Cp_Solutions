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
vector<vi> adj,Radj;
vi vis,order,comp;
int n;

void dfs1(int node){
    vis[node] = 1;
    for(auto& nei: adj[node]) if(!vis[nei]) dfs1(nei);
    order.pb(node);
}

void dfs2(int node,int id){
    comp[node] = id;
    for(auto& nei: Radj[node]) if(comp[nei]==-1) dfs2(nei,id);
}

// Main Function
void solve() {
    cin>>n;
    vis.assign(n,0);
    comp.assign(n,-1);
    adj.assign(n,{});
    Radj.assign(n,{});
    order.clear();
    fr(i,n){
        int x; cin>>x; --x;
        adj[i].pb(x);
        Radj[x].pb(i);
    }
    fr(i,n) if(!vis[i]) dfs1(i);
    reverse(all(order));
    int cnt = 0;
    for(auto node: order) if(comp[node]==-1) dfs2(node,cnt++);

    vi size(cnt,0);
    fr(i,n) size[comp[i]]++;
    vi in_cyc(n,0);
    fr(i,n){
        if(size[comp[i]]>1) in_cyc[i] = 1;
        else {
            for(auto& j: adj[i]){
                if(j==i){
                    in_cyc[i] = 1;
                    break;
                }
            }
        }
    }
    queue<int> q;
    vi dist(n,-1);
    fr(i,n){
        if(in_cyc[i]){
            dist[i] = 0;
            q.push(i);
        }
    }
    int ans = 0;
    auto get_sz = [&](this auto&& dfs,int node)->int{
        int curr = 1;
        for(auto& nei: Radj[node]){
            if(!in_cyc[nei]) curr+=dfs(nei);
        }
        return curr;
    };
    fr(i,n){
        if(in_cyc[i]){
            for(auto& nei: Radj[i]){
                if(!in_cyc[nei]) ans = max(ans,get_sz(nei));
            }
        }
    }
    print(2+ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}