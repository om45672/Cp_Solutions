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
const int N = 3e5 + 10;
int n, a[N], b[N];
queue<int> q;
set<int> s;
int dis[N], pre[N], dep[N];
void out(int u){
    if(u==n)
        return;
    out(pre[u]);
    cout << dep[u] << " ";
}
// Main Function
void solve() {
    cin >> n;
    rep(i, 1, n) cin >> a[i];
    rep(i, 1, n) cin >> b[i];
    fr(i, n) s.insert(i);
    q.push(n), dis[n] = 1;
    while(!q.empty()){
        auto u = q.front();
        q.pop();
        auto l = s.lower_bound(u - a[u]), r = s.upper_bound(u);
        for (auto it = l; it != r;it++)
            if(!dis[*it+b[*it]])
                dis[*it+b[*it]]=dis[u]+1,
				pre[*it+b[*it]]=u,
				dep[*it+b[*it]]=*it,
				q.push(*it+b[*it]);
        s.erase(l, r);
    }
    if(!dis[0])
        print(-1);
    else {
        cout << dis[0] - 1 << '\n';
        out(0);
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}