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

// Global
int n;
vi a, b;
vector<vi> adj;
// Main Function
void solve() {
    cin >> n;
    a.resize(n+1);
    b.resize(n+1);
    rep(i,1,n) cin >> a[i];
    rep(i,1,n) cin >> b[i];
    adj.assign(n + 1,{});
    vi indeg(n + 1, 0);
    rep(i,1,n){
        if(b[i]!=-1){
            adj[i].pb(b[i]);
            ++indeg[b[i]];
        }
    }
    queue<int> q;
    rep(i, 1, n) if (!indeg[i]) q.push(i);
    vi pos, neg;
    int total = 0;
    while(!q.empty()){
        auto node = q.front();
        q.pop();
        total += a[node];
        if(a[node]>0){
            pos.pb(node);
            if(b[node]!=-1){
                a[b[node]] += a[node];
            }
        } else
            neg.pb(node);
        if(b[node]!=-1){
            if(!--indeg[b[node]])
                q.push(b[node]);
        }
    }
    cout << total << "\n";
    for(auto& it: pos)
        cout << it << " ";
    reverse(all(neg));
    for(auto& it: neg)
        cout << it <<" ";
    cout << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}