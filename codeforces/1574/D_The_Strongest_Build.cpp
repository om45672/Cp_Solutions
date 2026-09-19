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
int n;
vector<vector<int>> a,b;
// Main Function
void solve() {
    cin>>n;
    a.assign(n,{});
    fr(i,n){
        int c; cin>>c;
        a[i].resize(c);
        for(auto& it: a[i]) cin>>it;
    }
    int m; cin>>m;
    b.assign(m,{});
    fr(i,m){
        b[i].resize(n);
        for(auto& it: b[i]) cin>>it;
    } 
    sort(all(b));
    vi ans(n);
    fr(i,n) ans[i] = sz(a[i]);
    priority_queue<pair<int,vi>> pq;
    set<vi> vis;
    auto get_sum = [&](const vi& v){
        int s = 0;
        fr(i,n) s+=a[i][v[i]-1];
        return s;
    };
    pq.push({get_sum(ans),ans});
    vis.insert(ans);
    while(!pq.empty()){
        auto [val,u] = pq.top();
        pq.pop();
        if(!binary_search(all(b),u)){
            for(auto& it: u) cout<<it<<" "; cout<<endl;
            return ;
        }
        fr(i,n){
            if(u[i]>1){
                u[i]--;
                if(!vis.count(u)){
                    vis.insert(u);
                    pq.push({get_sum(u),u});
                }
                u[i]++;
            }
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}